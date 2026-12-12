#include "core/CryptoEngine.hpp"
#include "core/Config.hpp"

#include <windows.h>
#include <bcrypt.h>
#include <wincrypt.h>

#include <algorithm>
#include <cctype>
#include <cstring>
#include <stdexcept>

using namespace std;

namespace nexus
{

    namespace
    {

        constexpr size_t GCM_NONCE_LEN = 12;
        constexpr size_t GCM_TAG_LEN = 16;
        constexpr size_t AES_KEY_LEN = 32;

        int hexNibble(char ch)
        {
            if (ch >= '0' && ch <= '9')
                return ch - '0';
            if (ch >= 'a' && ch <= 'f')
                return ch - 'a' + 10;
            if (ch >= 'A' && ch <= 'F')
                return ch - 'A' + 10;
            throw runtime_error("Invalid hex character");
        }

        string cleanRecoveryKey(const string &key)
        {
            string out;
            for (char ch : key)
            {
                if (ch == '-' || ch == ' ')
                    continue;
                out.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
            }
            return out;
        }

        vector<uint8_t> derivePbkdf2(const string &secret, const vector<uint8_t> &salt, size_t outLen)
        {
            BCRYPT_ALG_HANDLE alg = nullptr;
            NTSTATUS status = BCryptOpenAlgorithmProvider(
                &alg,
                BCRYPT_SHA256_ALGORITHM,
                nullptr,
                BCRYPT_ALG_HANDLE_HMAC_FLAG);
            if (!BCRYPT_SUCCESS(status))
            {
                throw runtime_error("BCryptOpenAlgorithmProvider(SHA256 HMAC) failed");
            }

            vector<uint8_t> derived(outLen);
            vector<uint8_t> secretBytes(secret.begin(), secret.end());
            vector<uint8_t> saltCopy = salt;
            uint8_t dummy = 0;

            status = BCryptDeriveKeyPBKDF2(
                alg,
                secretBytes.empty() ? &dummy : secretBytes.data(),
                static_cast<ULONG>(secretBytes.size()),
                saltCopy.empty() ? &dummy : saltCopy.data(),
                static_cast<ULONG>(saltCopy.size()),
                PBKDF2_ITERATIONS,
                derived.data(),
                static_cast<ULONG>(derived.size()),
                0);

            BCryptCloseAlgorithmProvider(alg, 0);
            if (!BCRYPT_SUCCESS(status))
            {
                throw runtime_error("BCryptDeriveKeyPBKDF2 failed");
            }
            return derived;
        }

    }

    vector<uint8_t> CryptoEngine::randomBytes(size_t count)
    {
        vector<uint8_t> out(count);
        if (count == 0)
            return out;
        NTSTATUS status = BCryptGenRandom(
            nullptr,
            out.data(),
            static_cast<ULONG>(out.size()),
            BCRYPT_USE_SYSTEM_PREFERRED_RNG);
        if (!BCRYPT_SUCCESS(status))
        {
            throw runtime_error("BCryptGenRandom failed");
        }
        return out;
    }

    string CryptoEngine::toHex(const vector<uint8_t> &data)
    {
        static constexpr char HEX[] = "0123456789abcdef";
        string out;
        out.reserve(data.size() * 2);
        for (uint8_t v : data)
        {
            out.push_back(HEX[(v >> 4) & 0x0F]);
            out.push_back(HEX[v & 0x0F]);
        }
        return out;
    }

    vector<uint8_t> CryptoEngine::fromHex(const string &hex)
    {
        if (hex.size() % 2 != 0)
        {
            throw runtime_error("Hex string length must be even");
        }
        vector<uint8_t> out;
        out.reserve(hex.size() / 2);
        for (size_t i = 0; i < hex.size(); i += 2)
        {
            int hi = hexNibble(hex[i]);
            int lo = hexNibble(hex[i + 1]);
            out.push_back(static_cast<uint8_t>((hi << 4) | lo));
        }
        return out;
    }

    string CryptoEngine::sha256Hex(const string &input)
    {
        BCRYPT_ALG_HANDLE alg = nullptr;
        BCRYPT_HASH_HANDLE hash = nullptr;

        if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0)))
        {
            throw runtime_error("BCryptOpenAlgorithmProvider(SHA256) failed");
        }

        DWORD hashLen = 0;
        DWORD cbData = 0;
        if (!BCRYPT_SUCCESS(BCryptGetProperty(alg, BCRYPT_HASH_LENGTH, reinterpret_cast<PUCHAR>(&hashLen), sizeof(hashLen), &cbData, 0)))
        {
            BCryptCloseAlgorithmProvider(alg, 0);
            throw runtime_error("BCryptGetProperty(BCRYPT_HASH_LENGTH) failed");
        }

        if (!BCRYPT_SUCCESS(BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0)))
        {
            BCryptCloseAlgorithmProvider(alg, 0);
            throw runtime_error("BCryptCreateHash failed");
        }

        vector<uint8_t> digest(hashLen);
        vector<uint8_t> bytes(input.begin(), input.end());
        NTSTATUS s1 = BCryptHashData(hash, bytes.empty() ? nullptr : bytes.data(), static_cast<ULONG>(bytes.size()), 0);
        NTSTATUS s2 = BCryptFinishHash(hash, digest.data(), static_cast<ULONG>(digest.size()), 0);

        BCryptDestroyHash(hash);
        BCryptCloseAlgorithmProvider(alg, 0);

        if (!BCRYPT_SUCCESS(s1) || !BCRYPT_SUCCESS(s2))
        {
            throw runtime_error("SHA-256 hashing failed");
        }
        return toHex(digest);
    }

    string CryptoEngine::deriveLookupHash(const string &normalizedValue, const string &purpose)
    {
        if (normalizedValue.empty())
            return "";
        return sha256Hex("nexus:" + purpose + ":" + normalizedValue);
    }

    string CryptoEngine::hashSecret(const string &secret, const string &saltHex)
    {
        vector<uint8_t> salt = fromHex(saltHex);
        return toHex(derivePbkdf2(secret, salt, 32));
    }

    bool CryptoEngine::verifySecret(const string &secret, const string &saltHex, const string &expectedHashHex)
    {
        if (expectedHashHex.empty())
            return false;
        string actual = hashSecret(secret, saltHex);
        return constantTimeEquals(actual, expectedHashHex);
    }

    string CryptoEngine::generateRecoveryKey()
    {
        static constexpr char ALPHABET[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
        vector<uint8_t> rnd = randomBytes(24);
        string formatted;
        for (size_t i = 0; i < 24; ++i)
        {
            if (i > 0 && i % 4 == 0)
                formatted.push_back('-');
            formatted.push_back(ALPHABET[rnd[i] % (sizeof(ALPHABET) - 1)]);
        }
        return formatted;
    }

    vector<uint8_t> CryptoEngine::deriveRecoveryKek(const string &recoveryKey)
    {
        static const vector<uint8_t> fixedSalt = {'N', 'X', '-', 'R', 'E', 'C', 'O', 'V', 'E', 'R', 'Y', '-', 'V', '1'};
        return derivePbkdf2(cleanRecoveryKey(recoveryKey), fixedSalt, AES_KEY_LEN);
    }

    // Packet layout: [12-byte nonce][16-byte tag][ciphertext]
    vector<uint8_t> CryptoEngine::encryptAesGcm(const vector<uint8_t> &key, const vector<uint8_t> &plaintext)
    {
        if (key.size() != AES_KEY_LEN)
        {
            throw runtime_error("AES-256-GCM requires a 32-byte key");
        }

        BCRYPT_ALG_HANDLE alg = nullptr;
        BCRYPT_KEY_HANDLE keyHandle = nullptr;

        if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&alg, BCRYPT_AES_ALGORITHM, nullptr, 0)))
        {
            throw runtime_error("BCryptOpenAlgorithmProvider(AES) failed");
        }

        if (!BCRYPT_SUCCESS(BCryptSetProperty(
                alg,
                BCRYPT_CHAINING_MODE,
                reinterpret_cast<PUCHAR>(const_cast<wchar_t *>(BCRYPT_CHAIN_MODE_GCM)),
                static_cast<ULONG>((wcslen(BCRYPT_CHAIN_MODE_GCM) + 1) * sizeof(wchar_t)),
                0)))
        {
            BCryptCloseAlgorithmProvider(alg, 0);
            throw runtime_error("BCryptSetProperty(GCM) failed");
        }

        if (!BCRYPT_SUCCESS(BCryptGenerateSymmetricKey(
                alg,
                &keyHandle,
                nullptr,
                0,
                const_cast<PUCHAR>(key.data()),
                static_cast<ULONG>(key.size()),
                0)))
        {
            BCryptCloseAlgorithmProvider(alg, 0);
            throw runtime_error("BCryptGenerateSymmetricKey failed");
        }

        vector<uint8_t> nonce = randomBytes(GCM_NONCE_LEN);
        vector<uint8_t> tag(GCM_TAG_LEN);
        vector<uint8_t> input = plaintext;
        vector<uint8_t> ciphertext(input.size());

        BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO authInfo;
        BCRYPT_INIT_AUTH_MODE_INFO(authInfo);
        authInfo.pbNonce = nonce.data();
        authInfo.cbNonce = static_cast<ULONG>(nonce.size());
        authInfo.pbTag = tag.data();
        authInfo.cbTag = static_cast<ULONG>(tag.size());

        uint8_t dummy = 0;
        ULONG written = 0;
        NTSTATUS status = BCryptEncrypt(
            keyHandle,
            input.empty() ? &dummy : input.data(),
            static_cast<ULONG>(input.size()),
            &authInfo,
            nullptr,
            0,
            ciphertext.empty() ? &dummy : ciphertext.data(),
            static_cast<ULONG>(ciphertext.size()),
            &written,
            0);

        BCryptDestroyKey(keyHandle);
        BCryptCloseAlgorithmProvider(alg, 0);

        if (!BCRYPT_SUCCESS(status))
        {
            throw runtime_error("BCryptEncrypt(GCM) failed");
        }

        vector<uint8_t> packet;
        packet.reserve(GCM_NONCE_LEN + GCM_TAG_LEN + written);
        packet.insert(packet.end(), nonce.begin(), nonce.end());
        packet.insert(packet.end(), tag.begin(), tag.end());
        packet.insert(packet.end(), ciphertext.begin(), ciphertext.begin() + written);
        return packet;
    }

    vector<uint8_t> CryptoEngine::decryptAesGcm(const vector<uint8_t> &key, const vector<uint8_t> &packet)
    {
        if (key.size() != AES_KEY_LEN || packet.size() < GCM_NONCE_LEN + GCM_TAG_LEN)
        {
            throw runtime_error("Invalid AES-256-GCM key or packet");
        }

        BCRYPT_ALG_HANDLE alg = nullptr;
        BCRYPT_KEY_HANDLE keyHandle = nullptr;

        if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&alg, BCRYPT_AES_ALGORITHM, nullptr, 0)))
        {
            throw runtime_error("BCryptOpenAlgorithmProvider(AES) failed");
        }

        if (!BCRYPT_SUCCESS(BCryptSetProperty(
                alg,
                BCRYPT_CHAINING_MODE,
                reinterpret_cast<PUCHAR>(const_cast<wchar_t *>(BCRYPT_CHAIN_MODE_GCM)),
                static_cast<ULONG>((wcslen(BCRYPT_CHAIN_MODE_GCM) + 1) * sizeof(wchar_t)),
                0)))
        {
            BCryptCloseAlgorithmProvider(alg, 0);
            throw runtime_error("BCryptSetProperty(GCM) failed");
        }

        if (!BCRYPT_SUCCESS(BCryptGenerateSymmetricKey(
                alg,
                &keyHandle,
                nullptr,
                0,
                const_cast<PUCHAR>(key.data()),
                static_cast<ULONG>(key.size()),
                0)))
        {
            BCryptCloseAlgorithmProvider(alg, 0);
            throw runtime_error("BCryptGenerateSymmetricKey failed");
        }

        vector<uint8_t> nonce(packet.begin(), packet.begin() + GCM_NONCE_LEN);
        vector<uint8_t> tag(packet.begin() + GCM_NONCE_LEN, packet.begin() + GCM_NONCE_LEN + GCM_TAG_LEN);
        vector<uint8_t> ciphertext(packet.begin() + GCM_NONCE_LEN + GCM_TAG_LEN, packet.end());
        vector<uint8_t> plaintext(ciphertext.size());

        BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO authInfo;
        BCRYPT_INIT_AUTH_MODE_INFO(authInfo);
        authInfo.pbNonce = nonce.data();
        authInfo.cbNonce = static_cast<ULONG>(nonce.size());
        authInfo.pbTag = tag.data();
        authInfo.cbTag = static_cast<ULONG>(tag.size());

        uint8_t dummy = 0;
        ULONG written = 0;
        NTSTATUS status = BCryptDecrypt(
            keyHandle,
            ciphertext.empty() ? &dummy : ciphertext.data(),
            static_cast<ULONG>(ciphertext.size()),
            &authInfo,
            nullptr,
            0,
            plaintext.empty() ? &dummy : plaintext.data(),
            static_cast<ULONG>(plaintext.size()),
            &written,
            0);

        BCryptDestroyKey(keyHandle);
        BCryptCloseAlgorithmProvider(alg, 0);

        if (!BCRYPT_SUCCESS(status))
        {
            throw runtime_error("AES-256-GCM authentication or decryption failed");
        }

        plaintext.resize(written);
        return plaintext;
    }

    vector<uint8_t> CryptoEngine::encryptString(const vector<uint8_t> &key, const string &plaintext)
    {
        vector<uint8_t> bytes(plaintext.begin(), plaintext.end());
        return encryptAesGcm(key, bytes);
    }

    string CryptoEngine::decryptString(const vector<uint8_t> &key, const vector<uint8_t> &packet)
    {
        if (packet.empty())
            return "";
        vector<uint8_t> bytes = decryptAesGcm(key, packet);
        return string(bytes.begin(), bytes.end());
    }

    vector<uint8_t> CryptoEngine::dpapiProtect(const vector<uint8_t> &plaintext)
    {
        DATA_BLOB inBlob;
        inBlob.cbData = static_cast<DWORD>(plaintext.size());
        inBlob.pbData = plaintext.empty() ? nullptr : const_cast<BYTE *>(plaintext.data());

        DATA_BLOB outBlob{};
        if (!CryptProtectData(
                &inBlob,
                nullptr,
                nullptr,
                nullptr,
                nullptr,
                CRYPTPROTECT_LOCAL_MACHINE | CRYPTPROTECT_UI_FORBIDDEN,
                &outBlob))
        {
            throw runtime_error("CryptProtectData failed");
        }

        vector<uint8_t> out(outBlob.pbData, outBlob.pbData + outBlob.cbData);
        LocalFree(outBlob.pbData);
        return out;
    }

    vector<uint8_t> CryptoEngine::dpapiUnprotect(const vector<uint8_t> &blob)
    {
        DATA_BLOB inBlob;
        inBlob.cbData = static_cast<DWORD>(blob.size());
        inBlob.pbData = blob.empty() ? nullptr : const_cast<BYTE *>(blob.data());

        DATA_BLOB outBlob{};
        if (!CryptUnprotectData(&inBlob, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &outBlob))
        {
            throw runtime_error("CryptUnprotectData failed");
        }

        vector<uint8_t> out(outBlob.pbData, outBlob.pbData + outBlob.cbData);
        LocalFree(outBlob.pbData);
        return out;
    }

    string CryptoEngine::normalizeEmail(const string &raw)
    {
        size_t start = 0;
        while (start < raw.size() && isspace(static_cast<unsigned char>(raw[start])))
            ++start;
        size_t end = raw.size();
        while (end > start && isspace(static_cast<unsigned char>(raw[end - 1])))
            --end;

        string out = raw.substr(start, end - start);
        transform(out.begin(), out.end(), out.begin(), [](unsigned char c)
                  { return static_cast<char>(tolower(c)); });
        return out;
    }

    string CryptoEngine::normalizePhone(const string &raw)
    {
        string digits;
        for (char ch : raw)
        {
            if (ch >= '0' && ch <= '9')
                digits.push_back(ch);
        }
        if (digits.rfind("00", 0) == 0 && digits.size() > 2)
        {
            digits.erase(0, 2);
        }
        return digits;
    }

    bool CryptoEngine::constantTimeEquals(const string &a, const string &b)
    {
        if (a.size() != b.size())
            return false;
        uint8_t diff = 0;
        for (size_t i = 0; i < a.size(); ++i)
        {
            diff |= static_cast<uint8_t>(a[i] ^ b[i]);
        }
        return diff == 0;
    }

}