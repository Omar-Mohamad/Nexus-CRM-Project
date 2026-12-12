# Nexus CRM

Nexus is a local-first, encrypted Windows desktop CRM built for small and mid-sized teams that want full ownership of their customer data without cloud subscriptions. A single PC can run Nexus standalone, or act as a Host node on a local network serving paired Workstation PCs over encrypted RPC packets.

- **Repository:** https://github.com/Omar-Mohamad/Nexus-CRM-Project.git
- **Version:** `1.0.0`
- **Platform:** Windows 10 / 11 (64-bit)

## Key Features

- **Host & Workstation LAN Architecture:** Run locally on one PC or pair additional Windows PCs on the same subnet over port `8443` using a shared Pairing Key.
- **Layered Encryption & Key Management:**
  - AES-256-GCM field-level encryption via Windows CNG for customer contacts, custom attribute slots, handoff notes, interaction bodies, record totals, and line items.
  - PBKDF2-HMAC-SHA256 (`100,000` iterations) with per-user unique salts and constant-time secret verification.
  - Machine-scoped Windows DPAPI (`CRYPTPROTECT_LOCAL_MACHINE`) key wrapping for `%ProgramData%\Nexus` and a 24-character Recovery Key for backup restoration.
  - Replay-protected `/api/rpc` packets carrying timestamps (`<= 60` s skew window) and unique 16-byte nonces, returning HTTP `403` on invalid keys or replayed envelopes.
- **5-Tier Role-Based Access Control (RBAC):** `FRONTLINE`, `TEAM_LEAD`, `OPS_MANAGER`, `IT_ADMIN`, and `OWNER` roles with configurable financial masking for `IT_ADMIN`, role-scoped `list_users` responses, mandatory open-task reassignment on user deactivation, and an append-only audit log.
- **Authentication & Session Safety:** Password and PIN sign-in, 256-bit session tokens, 5-attempt / 60-second lockout, and configurable idle session lock (default `900` seconds).
- **Customer $360^\circ$ & Configurable Presets:** Instant search, duplicate email/phone hash checks, optimistic concurrency (`expectedVersion`), sequential `NX-` customer codes, 5 business presets (`orders`, `subscriptions`, `projects`, `services`, `quotes`), 5 currencies (`EGP`, `SAR`, `AED`, `USD`, `EUR`), soft delete with 30-day Trash Bin retention, task handoffs, and notifications.
- **CSV Import/Export & Encrypted Backups:** Column-mapped CSV import with duplicate skipping, formula-injection-neutralized CSV export (`=`, `+`, `-`, `@`, `\t`, `\r` prefixed with `'`), and encrypted `.bak` snapshots restorable via the Recovery Key.
- **Bilingual Offline UI:** Light and Dark themes, 8 brand accents, custom logo upload (`256 x 256` rasterization), English (`LTR`) and Arabic (`RTL`) layouts, keyboard shortcuts (`/`, `N`, `1`, `2`, `3`, `Esc`), and zero external font or CDN requests.

## Tech Stack

| Layer | Technologies |
| --- | --- |
| Native Host & IPC | C++17, Win32 API, Microsoft Edge WebView2 (`WebView2LoaderStatic.lib`) |
| Storage | SQLite3 (WAL mode, parameterized statements, savepoint-backed nested transactions, automatic `ensureColumn` schema migrations) |
| Cryptography | Windows CNG (`bcrypt.lib`), Windows DPAPI (`crypt32.lib`) |
| Networking & JSON | `cpp-httplib`, `ws2_32.lib`, `nlohmann/json` |
| Frontend | HTML5, CSS3 (`tokens.css`, `app.css`), Vanilla JavaScript (`bridge.js`, `state.js`, `views.js`) |
| Build & Packaging | CMake, MSVC (x64, static CRT `MultiThreaded`), Inno Setup 6 |

## Repository Structure

```text
Nexus-CRM-Project/
├── CMakeLists.txt
├── assets/
│   ├── nexus.ico
│   ├── nexus_logo.svg
│   └── nexus_{16,32,48,256,512}.png
├── installer/
│   └── nexus_setup.iss
├── src/
│   ├── main.cpp
│   ├── app.rc
│   ├── core/
│   │   ├── Config.hpp
│   │   ├── CryptoEngine.hpp / CryptoEngine.cpp
│   │   ├── Database.hpp / Database.cpp
│   │   ├── AuthManager.hpp / AuthManager.cpp
│   │   ├── CrmService.hpp / CrmService.cpp
│   └── net/
│       └── ApiRouter.hpp / ApiRouter.cpp
├── third_party/
│   ├── sqlite3.h / sqlite3.c
│   ├── json.hpp
│   └── httplib.h
└── ui/
    ├── index.html
    ├── css/
    │   ├── tokens.css
    │   └── app.css
    └── js/
        ├── bridge.js
        ├── state.js
        └── views.js
```

## Installing from Release (`NexusSetup.exe`)

End users do not need source code, CMake, or Visual Studio:

1. Download `NexusSetup.exe` and verify its SHA-256 hash with `Get-FileHash NexusSetup.exe -Algorithm SHA256`.
2. Right-click `NexusSetup.exe` and select **Run as administrator** (if Windows Defender SmartScreen prompts on an unsigned binary, select **More info** -> **Run anyway**).
3. On a **Host PC**, enable the inbound firewall task for TCP port `8443` (`Nexus LAN Host`) on **Private** networks; leave it unchecked on **Workstation PCs**.
4. Launch **Nexus** from the Start Menu or Desktop shortcut:
   - **Host / Standalone:** Complete the 3-step setup wizard and store the generated **Recovery Key** and **Pairing Key** safely.
   - **Workstation:** Select Workstation mode and enter the Host PC's LAN IP, port `8443`, and Pairing Key. Keep automatic Windows time sync enabled so Host and Workstation clocks stay within `60` seconds.

Runtime data (`nexus.db`, branding logos, and `.bak` backups) is stored under `%ProgramData%\Nexus` and preserved across installer upgrades.

## Building from Source

Prerequisites: Windows 10/11 (x64), Visual Studio with **Desktop development with C++** and **C++ CMake tools for Windows**, and **Inno Setup 6**.

```powershell
# 1. Configure (C++17, x64)
cmake -S . -B build -A x64

# 2. Build Release binary
cmake --build build --config Release

# 3. Compile Windows installer
$iscc = @(
  "${env:ProgramFiles}\Inno Setup 6\ISCC.exe",
  "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe",
  "$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe"
) | Where-Object { Test-Path $_ } | Select-Object -First 1

& $iscc installer\nexus_setup.iss
```

## Pre-Production Verification Summary

All 7 audit areas passed on the `v1.0.0` release build:

1. **Cryptography & DPAPI:** Machine-scoped DPAPI round-trip, AES-256-GCM encryption/tamper rejection/empty plaintext handling, and PBKDF2-HMAC-SHA256 (`100,000` iterations) with unique salts and constant-time comparison.
2. **Database Schema, Migration & Concurrency:** Fresh schema creation, idempotent startup, 16-column legacy `ensureColumn` migration, WAL mode, `CHECK`/`FOREIGN KEY` enforcement, and savepoint-backed nested transactions.
3. **Authentication, Lockout & RBAC:** Password/PIN sign-in, 5-attempt / 60-second lockout, session revocation, and role-scoped `list_users` output.
4. **CRM Logic, CSV & Backup/Restore:** Optimistic concurrency, duplicate hash checks, sequential `NX-` codes across 50 consecutive inserts, formula-safe CSV export, and Recovery Key backup/restore.
5. **LAN RPC Server & Node Pairing:** Host/Workstation pairing, HTTP `403` on wrong pairing key, stale timestamps (`> 60` s), and replayed nonces.
6. **Win32 Shell, WebView2 & Bilingual UI:** Graceful IPC worker drain on window shutdown (`g_shuttingDown`, `g_ipcMutex`, `g_ipcCv`, `g_inFlightIpc`), RTL layout support, and zero external URLs in `ui/index.html`.
7. **Clean-Machine Installer & Packaging:** Static CRT and WebView2 loader linking (`dumpbin /dependents` shows only Windows system DLLs) and Inno Setup packaging with WebView2 Runtime detection (`{F3017226-FE2A-4295-8BDF-00C3A9A7E4C5}`).

## Team

- **Omar Wahba** (Team Leader) — Security, Database, API Router, LAN RPC, Admin Services & Build Scaffold
- **Omar Fouad** — Customer Services, Customer $360^\circ$ Ledgers, Tasks/Notifications & CSV Import/Export
- **Mazen Abd El Moaty** — Frontend Design System, App Shell, Onboarding, Customer $360^\circ$ UI, RTL & Responsive Layouts
- **Omar Mostafa** — Frontend Collaboration (with Mazen Abd El Moaty), Presentation Deck, Repository README & App Documentation