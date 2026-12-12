(() => {
  const CUR = {
    EGP: ["E£", "Egyptian Pound"],
    SAR: ["SAR", "Saudi Riyal"],
    AED: ["AED", "UAE Dirham"],
    USD: ["$", "US Dollar"],
    EUR: ["€", "Euro"],
  };

  const ACC = {
    cobalt: ["#2563EB", "#3B82F6", "Nexus Cobalt"],
    emerald: ["#059669", "#10B981", "Emerald"],
    indigo: ["#4F46E5", "#6366F1", "Indigo"],
    charcoal: ["#1E293B", "#475569", "Slate Charcoal"],
    amber: ["#D97706", "#F59E0B", "Amber Gold"],
    crimson: ["#DC2626", "#EF4444", "Crimson"],
    teal: ["#0D9488", "#14B8A6", "Teal"],
    violet: ["#7C3AED", "#8B5CF6", "Violet"],
  };

  const SC = {
    Processing: "amb",
    "In Transit": "amb",
    Delivered: "grn",
    Draft: "gry",
    Paid: "grn",
    Scheduled: "gry",
    "Past Due": "red",
    "In Progress": "amb",
    Active: "grn",
    Completed: "grn",
    Planned: "gry",
    Open: "amb",
    Resolved: "grn",
    Sent: "amb",
    Won: "grn",
    Lost: "red",
  };

  const PS = {
    orders: {
      n: "Orders & Fulfillments",
      k: [
        "Total Orders",
        "Lifetime Spend",
        "Avg Order Value",
        "Active Deliveries",
      ],
      h: [
        "Order #",
        "Order Date",
        "Items Summary",
        "Fulfillment Status",
        "Order Total",
      ],
      i: ["Product / SKU", "Notes", "Qty", "Unit Price", "Line Subtotal"],
      cta: "+ New Order",
      t: "Orders",
      rf: "ORD-8846",
      st: ["Processing", "In Transit", "Delivered", "Draft"],
    },
    subscriptions: {
      n: "Subscriptions & Plans",
      k: [
        "Active Plan",
        "Current Cycle Rate",
        "Next Renewal Date",
        "Lifetime Billed",
      ],
      h: [
        "Cycle / Invoice #",
        "Billing Period",
        "Plan & Add-Ons",
        "Billing Status",
        "Cycle Amount",
      ],
      i: ["Plan / Add-On", "Notes", "Qty", "Unit Rate", "Line Subtotal"],
      cta: "+ New Billing Cycle",
      t: "Billing cycles",
      rf: "INV-4504",
      st: ["Paid", "Scheduled", "Past Due"],
    },
    projects: {
      n: "Client Projects & Retainers",
      k: [
        "Active Projects",
        "Total Contract Value",
        "Billed to Date",
        "Next Milestone",
      ],
      h: [
        "Project / Scope",
        "Target Window",
        "Deliverables Summary",
        "Stage",
        "Contract Value",
      ],
      i: [
        "Deliverable Milestone",
        "Status / Notes",
        "Qty",
        "Unit Rate",
        "Milestone Subtotal",
      ],
      cta: "+ New Project",
      t: "Projects",
      rf: "PRJ-2026-14",
      st: ["Planned", "In Progress", "Active", "Completed"],
    },
    services: {
      n: "Appointments & Service Calls",
      k: [
        "Total Service Visits",
        "Last Service Date",
        "Open Tickets",
        "Total Service Spend",
      ],
      h: [
        "Ticket #",
        "Visit Date",
        "Work & Parts Summary",
        "Ticket Status",
        "Service Fee",
      ],
      i: [
        "Diagnostic / Work Item",
        "Tech / Notes",
        "Qty",
        "Unit Fee",
        "Line Subtotal",
      ],
      cta: "+ Log Service Visit",
      t: "Service visits",
      rf: "SRV-3110",
      st: ["Scheduled", "In Progress", "Completed"],
    },
    quotes: {
      n: "B2B Leads & Quotes",
      k: [
        "Quoted Pipeline",
        "Won Deals",
        "Quote Win Rate",
        "Active Quote Window",
      ],
      h: [
        "Quote #",
        "Issued / Valid Date",
        "Line Items Summary",
        "Deal Stage",
        "Quoted Total",
      ],
      i: [
        "Proposed Item / Package",
        "Terms / Notes",
        "Qty",
        "Unit Rate",
        "Line Subtotal",
      ],
      cta: "+ New Quote",
      t: "Quotes",
      rf: "QT-2026-119",
      st: ["Draft", "Sent", "Won", "Lost"],
    },
  };

  const RL = {
    FRONTLINE: ["Frontline", "gry"],
    TEAM_LEAD: ["Team Leader", "ac"],
    OPS_MANAGER: ["Ops Manager", "ac"],
    IT_ADMIN: ["IT Admin", "ac"],
    OWNER: ["Business Owner", "ac"],
  };

  const S = {
    dark: matchMedia("(prefers-color-scheme:dark)").matches,
    boot: {
      initialized: false,
      companyName: "Nexus",
      logoUrl: null,
      brandAccentKey: "cobalt",
      currencyCode: "EGP",
      presetType: "orders",
      statuses: ["Processing", "In Transit", "Delivered", "Draft"],
      customSlots: [
        "Account Tier",
        "Preferred Channel",
        "Tax / VAT ID",
        "Delivery Zone",
      ],
      idleTimeoutSec: 900,
      maskFinancialsForIt: true,
      nodeMode: "UNCONFIGURED",
      hostIp: "127.0.0.1",
      port: 8443,
      reconnecting: false,
    },
    scr: "login",
    v: "hub",
    pv: "hub",
    sessionToken: "",
    user: null,
    loginTab: "pw",
    loginReason: "",
    loginError: "",
    pinUser: "",
    pinDigits: "",
    ob: {
      step: 1,
      mode: "HOST",
      hostIp: "",
      port: "8443",
      pairingKey: "",
      companyName: "",
      currencyCode: "EGP",
      brandAccentKey: "cobalt",
      logoBase64: "",
      logoMime: "",
      logoPreview: "",
      ownerFullName: "",
      ownerUsername: "",
      ownerPassword: "",
      ownerPin: "",
      presetType: "orders",
      customSlots: [
        "Account Tier",
        "Preferred Channel",
        "Tax / VAT ID",
        "Delivery Zone",
      ],
      loadSampleData: true,
      recoveryKey: "",
      issuedPairingKey: "",
      recoveryConfirmed: false,
    },
    q: "",
    fuFilter: "all",
    searchResults: [],
    followups: [],
    directory: [],
    recent: [],
    c360: null,
    c360Animate: false,
    expandedRecords: {},
    teamOverview: null,
    users: [],
    auditLogs: [],
    auditQuery: "",
    auditAction: "",
    auditSince: 0,
    deletedCustomers: [],
    notifications: [],
    unreadCount: 0,
    hostNet: null,
    pairingRevealed: false,
    setTab: 0,
    brandDraft: {
      companyName: "Nexus",
      brandAccentKey: "cobalt",
      logoBase64: "",
      logoMime: "",
      logoPreview: "",
      removeLogo: false,
    },
    cfgDraft: {
      presetType: "orders",
      currencyCode: "EGP",
      customSlots: [
        "Account Tier",
        "Preferred Channel",
        "Tax / VAT ID",
        "Delivery Zone",
      ],
      idleTimeoutSec: 900,
      maskFinancialsForIt: true,
    },
    csv: {
      step: 1,
      text: "",
      headers: [],
      map: {
        fullName: 0,
        companyLabel: -1,
        phone: -1,
        email: -1,
        slot0: -1,
        slot1: -1,
        slot2: -1,
        slot3: -1,
      },
      result: null,
    },
    modal: "",
    modalData: null,
    recLines: [],
    dupWarning: null,
    dupDraft: null,
    conflictDraft: null,
    navOpen: false,
    popOpen: false,
    bellOpen: false,
    idleWarnSec: 0,
  };

  let lastActivityAt = Date.now();
  let renderFn = () => {};

  function reducedMotion() {
    return matchMedia("(prefers-reduced-motion:reduce)").matches;
  }

  function esc(value) {
    return String(value ?? "")
      .replace(/&/g, "&amp;")
      .replace(/</g, "&lt;")
      .replace(/>/g, "&gt;")
      .replace(/"/g, "&quot;")
      .replace(/'/g, "&#39;");
  }

  function fmtPlain(amount, code = S.boot.currencyCode) {
    const sym = (CUR[code] && CUR[code][0]) || code;
    const num = Number(amount) || 0;
    return `${sym} ${num.toLocaleString("en-US", { minimumFractionDigits: 2, maximumFractionDigits: 2 })}`;
  }

  function relTime(unixSec) {
    if (!unixSec) return "";
    const diff = Math.max(0, Math.floor(Date.now() / 1000) - Number(unixSec));
    if (diff < 60) return "just now";
    if (diff < 3600) return `${Math.floor(diff / 60)}m ago`;
    if (diff < 86400) return `${Math.floor(diff / 3600)}h ago`;
    return `${Math.floor(diff / 86400)}d ago`;
  }

  function absTime(unixSec) {
    if (!unixSec) return "";
    const d = new Date(Number(unixSec) * 1000);
    const pad = (n) => String(n).padStart(2, "0");
    return `${d.getFullYear()}-${pad(d.getMonth() + 1)}-${pad(d.getDate())} ${pad(d.getHours())}:${pad(d.getMinutes())}:${pad(d.getSeconds())}`;
  }

  function toast(message) {
    const container = document.getElementById("tc");
    if (!container) return;
    const el = document.createElement("div");
    el.className = "ts";
    el.textContent = message;
    container.appendChild(el);
    setTimeout(() => {
      el.classList.add("x");
      setTimeout(() => el.remove(), reducedMotion() ? 0 : 180);
    }, 2800);
  }

  function applyAccent(key = S.boot.brandAccentKey) {
    const pair = ACC[key] || ACC.cobalt;
    const color = S.dark ? pair[1] : pair[0];
    const root = document.documentElement.style;
    root.setProperty("--ac", color);
    const hover =
      key === "cobalt"
        ? S.dark
          ? "#60A5FA"
          : "#1D4ED8"
        : S.dark
          ? `color-mix(in srgb,${color} 78%,#fff)`
          : `color-mix(in srgb,${color} 86%,#000)`;
    root.setProperty("--ah", hover);
  }

  function syncTitle() {
    const name = (S.boot.companyName || "").trim();
    document.title =
      !S.boot.initialized || !name || name === "Nexus"
        ? "Nexus"
        : `${name} — Nexus`;
  }

  function syncDraftsFromBoot() {
    S.brandDraft.companyName = S.boot.companyName || "Nexus";
    S.brandDraft.brandAccentKey = S.boot.brandAccentKey || "cobalt";
    S.brandDraft.logoBase64 = "";
    S.brandDraft.logoMime = "";
    S.brandDraft.logoPreview = S.boot.logoUrl || "";
    S.brandDraft.removeLogo = false;

    S.cfgDraft.presetType = S.boot.presetType || "orders";
    S.cfgDraft.currencyCode = S.boot.currencyCode || "EGP";
    S.cfgDraft.customSlots = [...(S.boot.customSlots || ["", "", "", ""])];
    while (S.cfgDraft.customSlots.length < 4) S.cfgDraft.customSlots.push("");
    S.cfgDraft.idleTimeoutSec = S.boot.idleTimeoutSec || 900;
    S.cfgDraft.maskFinancialsForIt = Boolean(S.boot.maskFinancialsForIt);
  }

  function render() {
    document.documentElement.dataset.theme = S.dark ? "dark" : "light";
    const accentKey =
      S.scr === "ob"
        ? S.ob.brandAccentKey
        : S.scr === "set" && S.setTab === 0
          ? S.brandDraft.brandAccentKey
          : S.boot.brandAccentKey;
    applyAccent(accentKey);
    syncTitle();
    renderFn();
  }

  async function api(action, payload = {}) {
    return window.NexusBridge.call(action, payload, S.sessionToken);
  }

  function applyBoot(boot) {
    S.boot = { ...S.boot, ...boot };
    syncDraftsFromBoot();
  }

  async function refreshNotifications() {
    if (!S.sessionToken) return;
    const data = await api("get_notifications");
    S.notifications = data.notifications || [];
    S.unreadCount = data.unreadCount || 0;
  }

  async function refreshUsers() {
    if (!S.sessionToken) return;
    const data = await api("list_users");
    S.users = data.users || [];
  }

  async function refreshHubData() {
    if (!S.sessionToken) return;
    const [fu, dir, rec, sr] = await Promise.all([
      api("get_followups_feed", { filter: S.fuFilter }),
      api("get_shared_directory"),
      api("get_recent_customers"),
      S.q.trim()
        ? api("search_customers", { query: S.q.trim() })
        : Promise.resolve({ customers: [] }),
    ]);
    S.followups = fu.tasks || [];
    S.directory = dir.customers || [];
    S.recent = rec.recent || [];
    S.searchResults = sr.customers || [];
  }

  async function openCustomer(customerId) {
    const data = await api("get_customer_360", {
      customerId: Number(customerId),
    });
    if (S.v !== "c360") S.pv = S.v;
    S.scr = "work";
    S.v = "c360";
    S.c360 = data;
    S.c360Animate = true;
    S.navOpen = false;
    S.popOpen = false;
    S.conflictDraft = null;
    S.expandedRecords = {};
    if (data.ledger && data.ledger.records && data.ledger.records.length > 0) {
      S.expandedRecords[data.ledger.records[0].id] = true;
    }
    const rec = await api("get_recent_customers");
    S.recent = rec.recent || [];
    render();
  }

  async function loadScreen(target) {
    S.navOpen = false;
    S.popOpen = false;
    S.bellOpen = false;

    if (target === "trash") {
      S.scr = "set";
      S.setTab = 4;
    } else if (target === "hub" || target === "fu" || target === "dir") {
      S.scr = "work";
      S.v = target;
    } else {
      S.scr = target;
      if (
        target === "set" &&
        S.setTab === 4 &&
        S.user &&
        S.user.role === "IT_ADMIN"
      ) {
        S.setTab = 0;
      }
    }

    try {
      if (S.scr === "work") {
        await refreshHubData();
      } else if (S.scr === "team") {
        S.teamOverview = await api("get_team_overview");
      } else if (S.scr === "users") {
        await refreshUsers();
      } else if (S.scr === "audit") {
        const res = await api("get_audit_logs", {
          query: S.auditQuery,
          action: S.auditAction,
          since: S.auditSince,
        });
        S.auditLogs = res.logs || [];
      } else if (S.scr === "set") {
        syncDraftsFromBoot();
        if (
          S.setTab === 2 &&
          (S.user.role === "IT_ADMIN" || S.user.role === "OWNER")
        ) {
          S.hostNet = await api("get_host_network_info");
        }
        if (
          S.setTab === 4 &&
          (S.user.role === "OPS_MANAGER" || S.user.role === "OWNER")
        ) {
          const del = await api("list_deleted_customers");
          S.deletedCustomers = del.deleted || [];
        }
      }
    } catch (err) {
      toast(err.message);
    }

    render();
  }

  async function lockSession(reason = "manual") {
    const token = S.sessionToken;
    S.sessionToken = "";
    S.user = null;
    S.scr = "login";
    S.loginReason = reason;
    S.loginError = "";
    S.pinDigits = "";
    S.modal = "";
    S.idleWarnSec = 0;
    render();
    if (token) {
      try {
        await window.NexusBridge.call("lock_session", {}, token);
      } catch {
        // Local lock stays active even if Host dropped.
      }
    }
  }

  function expireSession() {
    if (S.scr === "login" || S.scr === "ob") return;
    S.sessionToken = "";
    S.user = null;
    S.scr = "login";
    S.loginReason = "expired";
    S.loginError = "";
    S.pinDigits = "";
    S.modal = "";
    S.modalData = null;
    S.idleWarnSec = 0;
    render();
  }

  function setReconnecting(flag) {
    if (S.boot.reconnecting === flag) return;
    S.boot.reconnecting = flag;
    render();
  }

  async function boot() {
    try {
      const data = await window.NexusBridge.call("get_boot_state", {}, "");
      applyBoot(data);
      S.scr = data.initialized ? "login" : "ob";
    } catch (err) {
      S.scr = "ob";
      toast(err.message);
    }
    render();
  }

  ["mousemove", "keydown", "click"].forEach((evt) => {
    addEventListener(
      evt,
      () => {
        lastActivityAt = Date.now();
        if (S.idleWarnSec > 0) {
          S.idleWarnSec = 0;
          render();
        }
      },
      { passive: true },
    );
  });

  setInterval(() => {
    if (!S.sessionToken || S.scr === "login" || S.scr === "ob") return;
    const timeout = Number(S.boot.idleTimeoutSec || 900);
    if (timeout <= 0) return;
    const idleSec = Math.floor((Date.now() - lastActivityAt) / 1000);
    if (idleSec >= timeout) {
      lockSession("idle");
      return;
    }
    const left = timeout - idleSec;
    const warn = left <= 30 ? left : 0;
    if (warn !== S.idleWarnSec) {
      S.idleWarnSec = warn;
      render();
    }
  }, 1000);

  setInterval(async () => {
    try {
      const bootData = await window.NexusBridge.call("get_boot_state", {}, "");
      const logoChanged = bootData.logoUrl !== S.boot.logoUrl;
      const accentChanged = bootData.brandAccentKey !== S.boot.brandAccentKey;
      const currencyChanged = bootData.currencyCode !== S.boot.currencyCode;
      S.boot = { ...S.boot, ...bootData, reconnecting: false };
      if (S.sessionToken) {
        await refreshNotifications();
      }
      if (logoChanged || accentChanged || currencyChanged) {
        render();
      }
    } catch {
      // Bridge flips reconnecting state on Host unreachable.
    }
  }, 12000);

  window.NexusApp = {
    CUR,
    ACC,
    SC,
    PS,
    RL,
    S,
    esc,
    fmtPlain,
    relTime,
    absTime,
    toast,
    api,
    applyBoot,
    syncDraftsFromBoot,
    refreshHubData,
    refreshUsers,
    refreshNotifications,
    openCustomer,
    loadScreen,
    lockSession,
    expireSession,
    setReconnecting,
    touchActivity: () => {
      lastActivityAt = Date.now();
      S.idleWarnSec = 0;
    },
    setRenderer: (fn) => {
      renderFn = fn;
    },
    render,
    boot,
  };
})();
