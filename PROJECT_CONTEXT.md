# PROJECT_CONTEXT.md — Nexus (Master Product, UI/UX & Engineering Specification)

> **CRITICAL DIRECTIVE FOR AI TOOLS (FIGMA AI & CODE GENERATION):** This document is the single source of truth for **Nexus**. Every architectural rule, UI screen, responsive breakpoint, workspace co-branding rule, purposeful motion guardrail, clearance restriction, currency setting, and preset-adaptive ledger defined below is mandatory. Do **not** revert to a narrow customer drawer, do **not** invent permanent account ownership, and do **not** omit any of the 7 screens, 5 business presets, or 5 supported currencies.

---

## 1. Product Identity & Core Operational Model

* **Official Product Name:** `Nexus` (represents the central connection hub linking frontline staff, team leaders, management, customer conversations, business ledgers, and office workstations).
* **Executable & Installer:** `Nexus.exe` packaged inside `Nexus Setup Wizard` (Inno Setup).
* **Virtual Host & Persistent Data Path:** `https://nexus.local` (WebView2 virtual host mapping) and `%ProgramData%\Nexus\nexus.db` (upgrade-safe storage outside `C:\Program Files`, alongside `%ProgramData%\Nexus\branding\` for custom company logos).
* **Target Market:** Small businesses (~10+ employees working daily across shared customer interactions in local markets, primarily tailored for Egypt, the Gulf/MENA region, and international SMBs) needing fast operational coordination, itemized customer transaction history, strict role clearances, and bank-grade local security.
* **Core Operational Philosophy — Shared Customer Directory (NO Permanent Ownership):**
  * **Customers are NOT permanently assigned to individual employees or teams.** Any customer may reach out at any time, and any authorized employee can search the shared directory, open the customer's full **Customer 360° Workspace**, log interactions or business transactions, and return to the Search Hub.
  * **Search-First Frontline Workflow:** Frontline employees land on a clean, unobstructed **Search Hub** (not a cluttered list of assigned clients). A dedicated **Recently Accessed** sidebar panel tracks the specific customer records *that employee* opened during their shift for one-click return.
  * **Task-Level Handoffs & Escalations:** Employees route **specific follow-up tasks or escalations** (with a pinned internal handoff note) to a teammate, Team Leader, or Ops Manager.
  * **Automatic Attribution:** Every note, status update, or transaction automatically stamps `Last handled by [Employee Name] · [Relative Timestamp]`.
* **Workspace Currency Model (Single Local Market Currency per Business):**
  * Small businesses using Nexus operate in a single local currency rather than multi-currency enterprise accounting.
  * During **First-Run Onboarding** (and editable by Owner/IT Admin in Settings), the Business Owner selects the workspace's active currency from 5 supported currencies:
    1. **Egyptian Pound (`EGP` · `E£`)** — Default / Primary MENA option
    2. **Saudi Riyal (`SAR` · `SAR`)**
    3. **UAE Dirham (`AED` · `AED`)**
    4. **US Dollar (`USD` · `$`)**
    5. **Euro (`EUR` · `€`)**
  * The selected currency symbol/code formats all KPI cards, ledger totals, itemized unit prices, new-record modals, and CSV exports across the workspace (and masks cleanly as `[Symbol] ••••` when IT Admin financial masking is active).
* **Workspace Co-Branding (Business Personalization + Persistent Nexus Identity):**
  * Business Owners (and IT Admins) can personalize the CRM to reflect their own company identity while keeping **Nexus** clearly visible as the underlying platform.
  * **Company Logo:** Optional PNG, SVG, JPG, or WebP logo upload (resized/cached on the Host PC at max `256x256px` inside `%ProgramData%\Nexus\branding\` and synced to all connected Workstations via `https://nexus.local/branding/logo`). Falls back cleanly to a generated monogram badge using the company's initials if no logo is uploaded.
  * **Curated Brand Accent Presets:** To guarantee accessibility and prevent theme-breaking neon colors in Light and Dark modes, owners choose from **8 pre-tested, high-contrast brand accent swatches** (`Nexus Cobalt` [default], `Emerald`, `Indigo`, `Slate Charcoal`, `Amber Gold`, `Crimson`, `Teal`, `Violet`) rather than an unrestricted color picker.
  * **Co-Branding Placement Rules:**
    * **Login & PIN Lock Screen:** Displays `[Company Logo]` + `[Company Name]` prominently at the top of the card, paired with a subtle `"Powered by Nexus"` footer mark.
    * **Workspace Sidebar Header & Window Title:** Sidebar header displays `[Company Logo]` + `[Company Name]` as the active workspace identity, while the native window title (`[Company Name] — Nexus`) and sidebar connection footer preserve the **Nexus** brand identity.

---

## 2. Visual Design System, Purposeful Motion & Fluid Responsive Rules

### 2.1 Visual Aesthetic & Strict Anti-Clutter Guardrails
* **Design Benchmarks:** Modern, calm, high-craft B2B desktop software inspired by **Linear**, **Attio**, and **Notion**.
* **Strictly Prohibited:**
  * Narrow phone-book-style customer drawers that hide transaction history.
  * Legacy 1990s multi-tabbed forms or dense, unstyled spreadsheet grids.
  * Heavy drop shadows, skeuomorphic bevels, or generic frosted-glass/glassmorphism blur effects.
  * Unrestricted custom color pickers or neon background fills that break contrast.
* **Required Craft Details:**
  * Crisp `1px` hairline borders separating surfaces (`#E2E8F0` light / `#1E293B` dark).
  * Generous padding (`16px–24px` container padding, `12px–16px` card spacing).
  * Subtle keycap shortcut badges (`/`, `N`, `1`, `2`, `3`, `Esc`) integrated cleanly into search inputs and buttons.

### 2.2 Typography & Theme Tokens (Design Both Light & Dark Modes)
* **Primary UI Font:** `Inter` (`13px` body, `12px` metadata/pills, `14px` card titles, `18px–22px` page headers).
* **Monospace Font:** `JetBrains Mono` with `tabular-nums` (used for currency figures, timestamps, customer IDs, LAN IP addresses, port numbers, and recovery keys).
* **Light Mode Tokens:**
  * App Canvas Background: `#F8FAFC`
  * Elevated Surface (Cards, Modals, Tables): `#FFFFFF`
  * Navigation & Recent Sidebar Surface: `#F1F5F9`
  * Primary Ink Text: `#0F172A` | Secondary Text: `#475569` | Muted Text: `#94A3B8`
  * Hairline Border: `#E2E8F0`
  * Default Primary Action Accent (`cobalt`): `#2563EB` (Hover: `#1D4ED8`, Text on Accent: `#FFFFFF`)
* **Dark Mode Tokens:**
  * App Canvas Background: `#0B0F19`
  * Elevated Surface (Cards, Modals, Tables): `#111827`
  * Navigation & Recent Sidebar Surface: `#0F172A`
  * Primary Ink Text: `#F8FAFC` | Secondary Text: `#94A3B8` | Muted Text: `#64748B`
  * Hairline Border: `#1E293B`
  * Default Primary Action Accent (`cobalt`): `#3B82F6` (Hover: `#60A5FA`, Text on Accent: `#FFFFFF`)
* **Curated Brand Accent Swatches (Light / Dark Pairs):**
  * `cobalt` (Default): `#2563EB` / `#3B82F6`
  * `emerald`: `#059669` / `#10B981`
  * `indigo`: `#4F46E5` / `#6366F1`
  * `charcoal`: `#1E293B` / `#475569`
  * `amber`: `#D97706` / `#F59E0B`
  * `crimson`: `#DC2626` / `#EF4444`
  * `teal`: `#0D9488` / `#14B8A6`
  * `violet`: `#7C3AED` / `#8B5CF6`
* **Semantic Status Pill Tokens (12% Tinted Fill + High-Contrast Text):**
  * Overdue / Past Due / Urgent Escalation: `#EF4444`
  * Handed Off / In Transit / In Progress / Due Today: `#F59E0B`
  * Completed / Delivered / Paid / Active / Connected: `#10B981`
  * Neutral / Draft / Scheduled / Archived: `#64748B`

### 2.3 Purposeful Motion & Zero-Overhead Performance Specification
> **Engineering & Design Rule:** Animations exist strictly to **orient the user spatially** or **confirm a completed action**. All motion must run exclusively on GPU-composited properties (`transform` and `opacity`) using `cubic-bezier(0.2, 0, 0, 1)`—never animating layout properties (`width`, `height`, `margin`, `top`) or running background JS animation loops.

* **Approved Motion Choreography (`100ms–180ms`):**
  1. **Customer 360° Workspace Entry & Exit (`160ms`):** Navigating from Search Hub / Directory into a customer profile transitions with `opacity: 0 -> 1` and `transform: translateX(10px) -> translateX(0)` (reversing on `← Back [Esc]`) to reinforce spatial depth.
  2. **Expandable Ledger Line-Items (`180ms`):** Clicking a ledger row smoothly rotates its chevron `180deg` (`transform: rotate(90deg)`) and reveals the itemized sub-table with `opacity: 0 -> 1` and `translateY(-4px) -> 0`.
  3. **Modals, Slide-Over Drawers & Notification Popover (`140ms`):** Dialogs and dropdowns open with `scale(0.97) -> scale(1)` + `opacity: 0 -> 1`; mobile sidebar drawers slide via `translateX(-100%) -> 0`.
  4. **Action Confirmation Toasts (`180ms`):** Bottom-right confirmation pills (e.g., *"Activity logged"*, *"Task pinned & routed"*) enter with `translateY(8px) -> 0` + `opacity` fade and dismiss cleanly after `2800ms`.
  5. **Tactile Micro-Feedback (`100ms`):** Primary action buttons apply `transform: scale(0.98)` on `:active` press; the `/` search input transitions border-color smoothly on focus; the Light/Dark icon rotates subtly on theme switch.
* **Mandatory `0ms` Instant Zones (No Motion Allowed):**
  * Live search results and filter chip updates must render instantaneously (`0ms`, zero staggered delays) so frontline agents never wait on animations while assisting callers.
  * Quick Shift PIN keypad taps and table row hover highlights must respond at `0ms`.
* **Accessibility Mandate:** Include `@media (prefers-reduced-motion: reduce)` in CSS to disable transitions automatically when reduced motion is enabled in Windows Settings.

### 2.4 Fluid Responsive Desktop Breakpoints (Mandatory Layout Behavior)
Because employees frequently resize desktop windows to snap **Nexus** side-by-side with a softphone, WhatsApp Desktop, email client, or browser, the UI must adapt fluidly across three breakpoints:
1. **Full Desktop ($\ge 1280\text{px}$ width):**
   * Expanded Left Sidebar (`240px` fixed width) showing Company Co-Branding header + primary navigation + **Recently Accessed Customers** list + Nexus Host connection footer.
   * Fluid Center Workspace (`1fr`).
   * Inside **Customer 360° View**: Two-zone grid with `320px` fixed **Left Profile Rail** + `minmax(0, 1fr)` **Right Adaptive Business Ledger**.
2. **Split-Screen / Compact Desktop ($900\text{px} - 1279\text{px}$ width):**
   * Left Sidebar collapses automatically into a **`64px` Icon Rail** (displaying the square Company Logo mark at top, hover tooltips for nav items, and a popover trigger for *Recently Accessed*).
   * Inside **Customer 360° View** ($\le 960\text{px}$): The two-zone split stacks cleanly into a single-column vertical flow (Profile Rail summary at top, 4 KPI cards in a `2x2` grid, and full-width horizontal-scrollable Business Ledger below).
3. **Narrow / Half-Window ($\le 899\text{px}$ width):**
   * Left Sidebar hides behind a **Top-Bar Hamburger Menu Button** (`☰`) opening a slide-over navigation drawer.
   * Hero Search Hub scales to `100%` container width (`16px` side margins); tables enable smooth horizontal scrolling with sticky Customer/Reference columns.

---

## 3. Preset-Adaptive Customer 360° Architecture (5 Business Models)

Selecting a **Business Workflow Preset** during onboarding configures the **Top 4 KPI Cards**, **Main Ledger Table Columns**, **Expandable Line-Item Details**, and **`+ New [Record]` Modal** inside every customer's profile:

| Business Preset | Top 4 KPI Cards | Main Ledger Columns | Expandable Line-Item Details |
| :--- | :--- | :--- | :--- |
| **1. Orders & Fulfillments** | Total Orders, Lifetime Spend, Avg Order Value, Active Deliveries | Order #, Order Date, Items Summary, Fulfillment Status, Order Total | Product/SKU name, Notes, Qty, Unit Price, Line Subtotal |
| **2. Subscriptions & Plans** | Active Plan, Current Cycle Rate, Next Renewal Date, Lifetime Billed | Cycle / Invoice #, Billing Period, Plan & Add-Ons, Billing Status, Cycle Amount | Base plan fee, Add-on seats/modules, Notes, Qty, Unit Rate, Line Subtotal |
| **3. Client Projects & Retainers** | Active Projects, Total Contract Value, Billed to Date, Next Milestone | Project / Scope, Target Window, Deliverables Summary, Stage, Contract Value | Deliverable milestone name, Status/Notes, Qty, Unit Rate, Milestone Subtotal |
| **4. Appointments & Service Calls** | Total Service Visits, Last Service Date, Open Tickets, Total Service Spend | Ticket #, Visit Date, Work & Parts Summary, Ticket Status, Service Fee | Diagnostic/work item, Tech/Notes, Qty, Unit Fee, Line Subtotal |
| **5. B2B Leads & Quotes** | Quoted Pipeline, Won Deals, Quote Win Rate %, Active Quote Window | Quote #, Issued / Valid Date, Line Items Summary, Deal Stage, Quoted Total | Proposed item/package, Terms/Notes, Qty, Unit Rate, Line Subtotal |

---

## 4. Complete Screen & Modal Inventory (All 7 Screens + Modals)

> **Figma AI Instruction:** Generate dedicated frames for every screen below in **Light Mode** and **Dark Mode**, plus responsive split-screen (`960px`) and narrow (`600px`) variants of **Screen 3A (Search Hub)** and **Screen 3B (Two-Zone Customer 360° Workspace)**.

### Screen 1 — First-Run Onboarding Wizard (3-Step Setup)
* **Layout:** Centered card (`580px` max width, responsive down to `92%` width) with a clean 3-step progress indicator.
* **Step 1 — Deployment Mode:**
  * Radio cards for: (a) **Host / Office Server PC** (creates central database & listens on LAN), (b) **Workstation / Employee PC** (inputs Host LAN IP + Port + **Office Pairing Key**), or (c) **Standalone / Demo Mode** (`127.0.0.1`).
* **Step 2 — Business Branding, Currency, Owner & Disaster Recovery:**
  * **Workspace Identity & Branding:** Company Name input, optional **Company Logo Upload** dropzone (`PNG / SVG / JPG / WebP`, max `256x256px`) with live co-branded header preview, **Curated Brand Accent Swatch** selector (8 presets), and **Primary Workspace Currency** selector (`EGP`, `SAR`, `AED`, `USD`, `EUR`).
  * **Owner Credentials:** Owner Full Name, Username, Password, and 4–6 digit Quick Shift PIN.
  * **Recovery Key:** Displays a generated **24-character Recovery Key** in a monospace box with a `Copy Key` button and mandatory checkbox: *"I have saved this Recovery Key in a safe place."*
* **Step 3 — Business Workflow Preset & Sample Data:**
  * Choose 1 of 5 presets: *Orders & Fulfillments*, *Subscriptions & Plans*, *Client Projects & Retainers*, *Appointments & Service Calls*, or *B2B Leads & Quotes*.
  * Configure up to **4 Customer-Level Profile Attributes** (e.g., `Account Tier`, `Preferred Channel`, `Tax / VAT ID`, `Delivery Zone`).
  * Toggle switch: **"Load Realistic 10-Person Team Sample Dataset"** (populates sample customers, itemized preset records, active escalations, and 5 demo role profiles).

### Screen 2 — Login & Idle PIN Lock Screen
* **Layout:** Centered authentication card (`400px` max width) on clean canvas.
* **Elements:**
  * **Co-Branded Header:** Custom uploaded **Company Logo** (or initial monogram) + **Company Name** prominently displayed, with a subtle `"Powered by Nexus"` badge and active Currency indicator (`EGP` / `SAR` / `AED` / `USD` / `EUR`).
  * Mode tabs: **Password Login** (Username + Password) and **Quick Shift PIN** (Username/Avatar selector + 4–6 digit PIN pad for fast shared-desk switching).
  * Brute-force feedback banner if locked (*"Too many failed attempts. Try again in 58s"*).
  * Connection status pill at bottom: `Connected · Host-PC (192.168.1.42:8443)` or `Standalone Local`.
  * **Demo Role Switcher Strip** (visible when sample data is loaded): One-click chips for `Frontline`, `Team Lead`, `Ops Manager`, `IT Admin`, and `Business Owner`.

### Screen 3A — Main Workspace: Search Hub, Follow-Ups & Shared Directory
* **Top Command Bar (`56px` height):**
  * Left: Hamburger toggle (on narrow screens) + Workspace context breadcrumb.
  * Right: Active Workflow Preset badge, **Notification Bell** with unread counter (dropdown shows routed tasks & overdue escalations), **Light / Dark Theme Toggle**, **Current User & Clearance Chip** + Lock Screen button, and `+ New Customer [N]` button.
* **Left Sidebar (`240px` desktop / `64px` rail / slide-over drawer on narrow):**
  * **Co-Branded Workspace Header:** Displays `[Company Logo]` + `[Company Name]` at the top of the sidebar.
  * **Primary Navigation:** `Search Hub [/]`, `Open Follow-Ups` (with badge count), `Shared Directory`, `Team Overview` (Team Lead/Ops/Owner), `Trash Bin` (Ops/Owner), `Users & Roles` (IT Admin/Owner), `Audit Logs` (IT Admin/Owner), `Settings` (IT Admin/Owner).
  * **Recently Accessed Panel (Your Shift):** Clean list of the last 6–8 customers opened by the logged-in employee during their session, showing Customer Name, Company, and Customer Code (`NX-1042`).
  * **Sidebar Footer:** Nexus platform mark + Host sync status indicator (`Nexus · 192.168.1.42:8443 · WAL Synced` or non-intrusive amber warning banner: `Reconnecting to Host...`).
* **Center Canvas Views:**
  * **Default View — Search-First Frontline Hub:**
    * Prominent **Hero Search Bar** (`Search customers by name, company, phone, email, or code...` with `/` shortcut badge). Typing filters instantaneously (`0ms`).
    * **Follow-Ups & Escalations Routed to You:** Clean action list displaying specific tasks handed off to the user/team (with `Routed to [Name]` pill, task summary, pinned note snippet, and sender timestamp).
    * **Recently Updated in Shared Directory:** Quick-access preview rows showing record count, total formatted currency value (`E£ 12,450.00`), and `Last handled by [Name] · [Time]`.
  * **Open Follow-Ups View:** Full queue of all active follow-up tasks and escalations across the company.
  * **Shared Directory Table View:** Complete sortable customer table with `Import CSV` and `Export CSV` buttons (Ops Manager & Business Owner only).

### Screen 3B — Reworked Two-Zone Customer 360° Workspace (Full Profile View)
Clicking any customer in Search Results, Recently Accessed, Follow-Ups, or the Shared Directory opens the full-width **Customer 360° Workspace** (entering with a smooth `160ms` slide/fade transition):
* **Top Identity & Action Bar:**
  * `← Back [Esc]` button, Customer Full Name, Monospace Code (`NX-1042`), Company Name, `Last handled by [Name] · [Time]` stamp, `Hand Off Task` button, and `Archive` button (Ops Manager & Owner only).
* **Left Zone — Profile Rail (`320px` fixed on Desktop, Full Width `< 960px`):**
  1. **Pinned Internal Handoff Note Banner:** Highlighted amber callout box pinned at the top whenever an active task/escalation exists, showing `Routed: [Employee]`, task instructions, sender name/role, and a `✓ Mark Done` button.
  2. **Customer Profile & 4 Custom Attributes Card:** Tier badge (`Enterprise` / `Growth` / `Standard`), Phone & Email (with one-click copy), a `2x2` grid of the **4 Customer-Level Custom Slots** (e.g., *Account Tier*, *Preferred Channel*, *Tax / VAT ID*, *Delivery Zone*), and a 3-button quick-action strip (`Log Call`, `Add Note`, `Escalate`).
  3. **Team Activity Trail:** Chronological feed of all employee calls, notes, handoffs, and system events—each stamped with `Author Name`, `Clearance Role`, and `Timestamp`.
* **Right Zone — Preset-Adaptive Business Ledger (Fluid Width):**
  1. **Top 4-Card KPI Strip:** Dynamically renders the 4 financial and operational KPIs for the active Business Preset formatted in the workspace's selected currency (`E£`, `SAR`, `AED`, `$`, or `€`).
  2. **Expandable Business Records Table:**
     * Header with Preset Ledger Title, Record Count pill, and primary CTA button (`+ New Order` / `+ New Billing Cycle` / `+ New Project` / `+ Log Service Visit` / `+ New Quote`).
     * Clicking any ledger row smoothly rotates the chevron and expands an **Itemized Breakdown Sub-Table** (`180ms`) showing individual products/deliverables/services, line notes, quantities, unit prices, and line subtotals.
     * Clicking `+ New [Record]` opens a modal with a dynamic **Itemized Line-Item Builder** that calculates totals live in the workspace currency.

### Screen 4 — Team & Bottleneck Overview (Team Leader, Ops Manager, Business Owner)
* **Top KPI Strip (4 Stat Cards):** `Open Follow-Ups`, `Overdue Tasks`, `Active Escalations`, `Interactions Today`.
* **Employee Workload & Activity Breakdown:** Horizontal progress/load bars per employee showing active routed tasks, overdue items, and customer interactions handled today.

### Screen 5 — User & Clearance Management (IT Admin & Business Owner Only)
* **Directory Table:** Full Name, Username, Team/Squad, Clearance Tier Pill (`Frontline`, `Team Leader`, `Ops Manager`, `IT Admin`, `Business Owner`), Account State (`Active`, `Locked`, `Disabled`), and actions (`Edit Role`, `Reset Password/PIN`, `Deactivate`).
* **Mandatory Offboarding Reassignment Modal:** When deactivating an employee who has open routed tasks or escalations, requires selecting a teammate/Team Lead to receive those open tasks before deactivation completes.

### Screen 6 — Immutable Audit Log Viewer (Business Owner & IT Admin Only)
* **Filter Bar:** Search by actor/target, filter by Event Type (`LOGIN_SUCCESS`, `LOGIN_FAILED`, `LOGIN_LOCKOUT`, `CLEARANCE_DENIED`, `CUSTOMER_CREATED`, `BUSINESS_RECORD_CREATED`, `TASK_HANDOFF`, `ACCOUNT_DELETED`, `ACCOUNT_RESTORED`, `CSV_IMPORT`, `CSV_EXPORT`, `USER_UPDATED`, `CURRENCY_CHANGED`, `BRANDING_UPDATED`), and date range.
* **Read-Only Security Table:** `Timestamp (Mono)`, `Actor & Role`, `Action Badge`, `Target Record`, `Workstation IP`, and `Details`. Labeled *"Append-Only Security Log — Records cannot be altered or deleted."*

### Screen 7 — Workspace Settings, Branding, CSV Wizard, Trash & Backups
* **Tab 1 — Branding & Appearance (Owner / IT Admin):** Update Company Name, upload/replace **Company Logo** (`PNG / SVG / JPG / WebP`), choose from the **8 Curated Brand Accent Swatches**, or click `"Reset to Default Nexus Branding"`.
* **Tab 2 — Workflow, Currency & Custom Slots (Owner / IT Admin):** Switch business preset, change **Workspace Currency** (`EGP`, `SAR`, `AED`, `USD`, `EUR`), customize stage names/colors, configure the 4 customer-level custom slot labels, toggle financial masking for IT Admins, and set Idle Auto-Lock timeout (`5m / 15m / 30m`).
* **Tab 3 — Host Network & Pairing (Owner / IT Admin):** Displays Host Machine Name, LAN IP (`192.168.1.x`), configurable Port (`8443`), and masked/revealable **Office Pairing Key** for connecting workstations.
* **Tab 4 — CSV Import & Export (Owner / Ops Manager):** Launches the **3-Step CSV Import Modal** (Upload CSV $\rightarrow$ Map Columns to Name, Phone, Email & 4 Custom Slots $\rightarrow$ Skip Duplicates Summary) or exports customer + ledger summaries in the active currency.
* **Tab 5 — 30-Day Soft-Delete Trash Bin (Owner / Ops Manager):** Lists soft-deleted customer records (`is_deleted = 1`) with deletion timestamp, actor, and one-click `Restore Record` button.
* **Tab 6 — Encrypted Backups & Restore (Owner / IT Admin):** Create encrypted `.bak` snapshot or restore from `.bak` using the 24-character Recovery Key.

---

## 5. 5-Tier Clearance Matrix (Enforced in C++ Backend)

| Tier | Role Enum | Directory & Ledger Visibility | Allowed Mutations | System & Admin Privileges |
| :--- | :--- | :--- | :--- | :--- |
| **1. Frontline Employee** | `FRONTLINE` | Full shared customer directory (search/recent), full Customer 360° ledger, and tasks routed to self | Create customer, edit profile, log calls/notes, add preset business records/items, hand off/escalate tasks | None |
| **2. Team Leader** | `TEAM_LEAD` | Full shared directory, Customer 360° ledgers, and all team tasks & escalations | All Frontline actions + reassign tasks/escalations across team | Team & Bottleneck Overview |
| **3. Operations / Service Delivery Manager** | `OPS_MANAGER` | Company-wide directory, financial totals, and all tasks | Full CRUD, cross-team task routing, soft-delete/restore, CSV import/export | Company-wide Team & Bottleneck Overview |
| **4. IT Administrator** | `IT_ADMIN` | System metadata, user directory, and non-financial record counts (all currency figures masked as `[Symbol] ••••` by default) | Manage branding, presets, currency, custom slot labels, Host network settings, encrypted backups | Create/disable users, assign roles, reset credentials, view Audit Logs |
| **5. Business Owner** | `OWNER` | **Unrestricted** (all customers, full financial ledgers, audit logs, system settings) | Full unrestricted access to every operation | Full system admin, create/revoke IT Admins, toggle IT financial masking |

---

## 6. Technical Stack & Security Architecture (C++17 + WebView2 + SQLite)

### 6.1 Repository Layout & Vendored Dependencies
```text
Nexus/
├── CMakeLists.txt
├── PROJECT_CONTEXT.md
├── third_party/
│   ├── sqlite3.h / sqlite3.c       # SQLite amalgamation (WAL mode)
│   ├── json.hpp                    # nlohmann::json single-header
│   └── httplib.h                   # cpp-httplib single-header HTTP server/client
├── src/
│   ├── main.cpp                    # Win32 host, WebView2 virtual host, Dual-Mode boot
│   ├── core/
│   │   ├── Config.hpp              # App paths (%ProgramData%\Nexus), ports, currencies
│   │   ├── CryptoEngine.hpp/.cpp   # Windows CNG (AES-256-GCM, PBKDF2, DPAPI)
│   │   ├── Database.hpp/.cpp       # SQLite WAL wrapper, parameterized statements
│   │   ├── AuthManager.hpp/.cpp    # Sessions, 5-attempt lockout, 5-tier RBAC guard
│   │   └── CrmService.hpp/.cpp     # Search, Customer 360° ledgers, branding, handoffs, CSV
│   └── net/
│       └── ApiRouter.hpp/.cpp      # JSON IPC, logo asset route & encrypted LAN endpoints
├── ui/
│   ├── index.html                  # Fluid responsive shell (7 screens + modals)
│   ├── css/
│   │   ├── tokens.css              # Light/Dark tokens, 8 brand swatches & motion vars
│   │   └── app.css                 # Responsive breakpoints + GPU-composited transitions
│   └── js/
│       ├── bridge.js               # WebView2 IPC + LAN polling + reconnect banner
│       ├── state.js                # Client state, branding, currency, shortcuts, idle lock
│       └── views.js                # Screen & Customer 360° preset renderers
└── installer/
    └── nexus_setup.iss             # Inno Setup Windows wizard script
```

### 6.2 Cryptographic & Concurrency Guarantees
* **In-Transit LAN Encryption:** All Workstation $\leftrightarrow$ Host HTTP JSON payloads are encrypted with **AES-256-GCM** (`bcrypt.h`) using the 256-bit **Office Pairing Key** and a fresh 96-bit random nonce per packet.
* **At-Rest Field Encryption:** Sensitive customer and financial fields (`contact_email_enc`, `contact_phone_enc`, `custom_slots_enc`, `pinned_handoff_enc`, interaction `body_enc`, business record `total_amount_enc`, and line item `items_json_enc`) are encrypted with **AES-256-GCM** via a **Workspace Master Key**.
* **Key Wrapping & Recovery:** The Workspace Master Key is stored wrapped via **Windows DPAPI (`CryptProtectData`)** on the Host PC, with a **24-character Recovery Key** (PBKDF2-wrapped) for cross-machine backup restoration.
* **Password & PIN Hardening:** Salted **PBKDF2-HMAC-SHA256** (`BCryptDeriveKeyPBKDF2`, 100,000 iterations), 5-attempt brute-force lockout (60s), 256-bit random session tokens, and configurable idle UI auto-lock.
* **Database Integrity:** `PRAGMA journal_mode=WAL;`, `PRAGMA busy_timeout=5000;`, `PRAGMA foreign_keys=ON;`, 100% parameterized queries, salted contact lookup hash for pre-save duplicate warnings, integer `version` column for optimistic concurrency control, 30-day soft-delete (`is_deleted`), and append-only `audit_logs`.

---

## 7. SQLite Database Schema (`%ProgramData%\Nexus\nexus.db`)

```sql
PRAGMA journal_mode = WAL;
PRAGMA foreign_keys = ON;
PRAGMA busy_timeout = 5000;

CREATE TABLE teams (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL UNIQUE
);

CREATE TABLE users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    full_name TEXT NOT NULL,
    username TEXT NOT NULL UNIQUE,
    password_hash TEXT NOT NULL,
    pin_hash TEXT,
    salt TEXT NOT NULL,
    role TEXT NOT NULL CHECK(role IN ('FRONTLINE','TEAM_LEAD','OPS_MANAGER','IT_ADMIN','OWNER')),
    team_id INTEGER REFERENCES teams(id),
    is_active INTEGER NOT NULL DEFAULT 1,
    failed_attempts INTEGER NOT NULL DEFAULT 0,
    locked_until INTEGER NOT NULL DEFAULT 0,
    created_at INTEGER NOT NULL
);

CREATE TABLE workspace_config (
    id INTEGER PRIMARY KEY CHECK (id = 1),
    company_name TEXT NOT NULL,
    logo_filename TEXT,                 -- Stored in %ProgramData%\Nexus\branding\ (NULL = monogram)
    brand_accent_key TEXT NOT NULL DEFAULT 'cobalt'
        CHECK(brand_accent_key IN ('cobalt','emerald','indigo','charcoal','amber','crimson','teal','violet')),
    currency_code TEXT NOT NULL DEFAULT 'EGP' CHECK(currency_code IN ('EGP','SAR','AED','USD','EUR')),
    preset_type TEXT NOT NULL CHECK(preset_type IN ('orders','subscriptions','projects','services','quotes')),
    statuses_json TEXT NOT NULL,
    custom_slots_json TEXT NOT NULL,
    idle_timeout_sec INTEGER NOT NULL DEFAULT 900,
    mask_financials_for_it INTEGER NOT NULL DEFAULT 1,
    wrapped_master_key BLOB NOT NULL,
    recovery_wrapped_key BLOB NOT NULL,
    pairing_key_hash TEXT NOT NULL
);

CREATE TABLE customers (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    customer_code TEXT NOT NULL UNIQUE, -- e.g., NX-1042
    full_name TEXT NOT NULL,
    company_label TEXT,
    tier_label TEXT NOT NULL DEFAULT 'Standard',
    contact_email_enc BLOB,
    contact_phone_enc BLOB,
    contact_lookup_hash TEXT,           -- Salted hash for duplicate detection
    active_task_title TEXT,
    routed_to_user_id INTEGER REFERENCES users(id),
    routed_to_team_id INTEGER REFERENCES teams(id),
    next_action_date INTEGER,
    pinned_handoff_enc BLOB,
    custom_slots_enc BLOB,
    last_handled_by TEXT NOT NULL,
    last_handled_at INTEGER NOT NULL,
    version INTEGER NOT NULL DEFAULT 1,
    is_deleted INTEGER NOT NULL DEFAULT 0,
    deleted_at INTEGER
);

CREATE TABLE business_records (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    customer_id INTEGER NOT NULL REFERENCES customers(id),
    preset_type TEXT NOT NULL CHECK(preset_type IN ('orders','subscriptions','projects','services','quotes')),
    reference_code TEXT NOT NULL,       -- e.g., ORD-8841, INV-4490, SRV-3109, QT-2026-118
    display_date TEXT NOT NULL,
    status TEXT NOT NULL,
    total_amount_enc BLOB NOT NULL,     -- Encrypted numeric total in workspace currency
    items_json_enc BLOB NOT NULL,       -- Encrypted JSON array of { name, note, qty, unitPrice }
    created_by_name TEXT NOT NULL,
    created_at INTEGER NOT NULL
);

CREATE TABLE recent_views (
    user_id INTEGER NOT NULL REFERENCES users(id),
    customer_id INTEGER NOT NULL REFERENCES customers(id),
    viewed_at INTEGER NOT NULL,
    PRIMARY KEY (user_id, customer_id)
);

CREATE TABLE interactions (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    customer_id INTEGER NOT NULL REFERENCES customers(id),
    author_id INTEGER NOT NULL REFERENCES users(id),
    author_name TEXT NOT NULL,
    author_role TEXT NOT NULL,
    type TEXT NOT NULL CHECK(type IN ('NOTE','CALL','HANDOFF','STATUS_CHANGE','SYSTEM')),
    body_enc BLOB NOT NULL,
    created_at INTEGER NOT NULL
);

CREATE TABLE notifications (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL REFERENCES users(id),
    customer_id INTEGER NOT NULL REFERENCES customers(id),
    message TEXT NOT NULL,
    is_read INTEGER NOT NULL DEFAULT 0,
    created_at INTEGER NOT NULL
);

CREATE TABLE audit_logs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    timestamp INTEGER NOT NULL,
    actor_id INTEGER,
    actor_name TEXT NOT NULL,
    actor_role TEXT NOT NULL,
    action TEXT NOT NULL,
    target_type TEXT,
    target_id TEXT,
    workstation_ip TEXT,
    details TEXT
);
```

---

## 8. JSON IPC & Encrypted LAN API Contract

Every message between the WebView2 UI and the C++ engine uses this uniform JSON envelope (encrypted with AES-256-GCM when transmitted across LAN):

```json
// Request (UI -> C++)
{
  "requestId": "req-3019",
  "sessionToken": "<256-bit-hex-token>",
  "action": "create_business_record",
  "payload": {
    "customerId": 42,
    "presetType": "orders",
    "referenceCode": "ORD-8845",
    "displayDate": "Nov 24, 2026",
    "status": "Processing",
    "items": [
      { "name": "Heavy-Duty Thermal Label Rolls (Case of 24)", "note": "Batch #TL-92", "qty": 4, "unitPrice": 1450.00 }
    ]
  }
}

// Response (C++ -> UI)
{
  "requestId": "req-3019",
  "ok": true,
  "error": null,
  "data": {
    "recordId": 109,
    "currencyCode": "EGP",
    "formattedTotal": "E£ 5,800.00",
    "lastHandledBy": "Sara K.",
    "lastHandledAt": 1795552920
  }
}
```

### Complete Action Registry
* **Boot, Branding & Auth:** `get_boot_state` (returns company name, logo URL/data, and `brandAccentKey`), `setup_host_workspace` (sets `currencyCode`, optional logo, and `brandAccentKey`), `connect_workstation`, `login_password`, `login_pin`, `logout`, `lock_session`
* **Search, Customer 360° & Ledgers:** `search_customers`, `get_followups_feed`, `get_shared_directory`, `get_recent_customers`, `get_customer_360` (returns profile rail + preset ledger + records `recent_views`), `create_customer` (checks duplicates), `update_customer` (checks `expectedVersion`), `create_business_record`, `update_business_record_status`, `handoff_task`, `complete_active_task`, `log_interaction`, `soft_delete_customer`, `restore_customer`
* **Notifications, CSV & Admin:** `get_notifications`, `mark_notification_read`, `get_team_overview`, `list_users`, `create_user`, `update_user_role`, `reset_user_credentials`, `deactivate_user` (requires `reassignTasksToUserId`), `get_audit_logs`, `update_workspace_branding` (upload/reset logo & accent swatch), `update_workspace_settings` (supports updating `currencyCode`), `import_csv`, `export_csv`, `create_backup`, `restore_backup`