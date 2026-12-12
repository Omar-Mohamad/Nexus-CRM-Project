#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace nexus
{

    class CryptoEngine
    {
    public:
        static std::vector<std::uint8_t> randomBytes(std::size_t count);
        static std::string toHex(const std::vector<std::uint8_t> &data);
        static std::vector<std::uint8_t> fromHex(const std::string &hex);

        static std::string sha256Hex(const std::string &input);
        static std::string deriveLookupHash(const std::string &normalizedValue, const std::string &purpose);

        static std::string hashSecret(const std::string &secret, const std::string &saltHex);
        static bool verifySecret(const std::string &secret, const std::string &saltHex, const std::string &expectedHashHex);

        static std::string generateRecoveryKey();
        static std::vector<std::uint8_t> deriveRecoveryKek(const std::string &recoveryKey);

        static std::vector<std::uint8_t> encryptAesGcm(const std::vector<std::uint8_t> &key, const std::vector<std::uint8_t> &plaintext);
        static std::vector<std::uint8_t> decryptAesGcm(const std::vector<std::uint8_t> &key, const std::vector<std::uint8_t> &packet);

        static std::vector<std::uint8_t> encryptString(const std::vector<std::uint8_t> &key, const std::string &plaintext);
        static std::string decryptString(const std::vector<std::uint8_t> &key, const std::vector<std::uint8_t> &packet);

        static std::vector<std::uint8_t> dpapiProtect(const std::vector<std::uint8_t> &plaintext);
        static std::vector<std::uint8_t> dpapiUnprotect(const std::vector<std::uint8_t> &blob);

        static std::string normalizeEmail(const std::string &raw);
        static std::string normalizePhone(const std::string &raw);
        static bool constantTimeEquals(const std::string &a, const std::string &b);
    };

}