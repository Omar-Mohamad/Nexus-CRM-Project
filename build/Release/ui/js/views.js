(() => {
  const A = window.NexusApp;
  const {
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
  } = A;

  S.lang = localStorage.getItem("nexus.lang") === "ar" ? "ar" : "en";
  const isAr = () => S.lang === "ar";

  const EN = {
    langToggle: "عربي",
    navHub: "Search Hub",
    navFu: "Open Follow-Ups",
    navDir: "Shared Directory",
    navTeam: "Team Overview",
    navTrash: "Trash Bin",
    navUsers: "Users & Roles",
    navAudit: "Audit Logs",
    navSet: "Settings",
    secWorkspace: "Workspace",
    secManage: "Manage",
    recentShift: "Recently accessed · your shift",
    recentTitle: "Recently accessed",
    recentEmpty: "No profiles opened yet",
    standaloneLabel: "Nexus · Standalone",
    reconnectingShort: "Reconnecting to Host…",
    reconnectingBanner: "Host unreachable — retrying.",
    walSynced: "WAL Synced",
    lockingIn: "Locking in",
    staySignedIn: "Stay signed in",
    notifications: "Notifications",
    noNotifications: "No notifications",
    toggleTheme: "Toggle theme",
    lockScreen: "Lock screen",
    newCustomer: "New Customer",
    clearanceRequired: "Clearance required",
    clearanceDesc: "Your {role} clearance cannot open this area.",
    backToHub: "Back to Search Hub",
    overdue: "Overdue",
    escalated: "Escalated",
    dueToday: "Due today",
    inDays: "In {n}d",
    open: "Open",
    routedTo: "Routed to {target}",
    unassigned: "Unassigned",
    teamQueueFallback: "Team",
    fromActor: "from {name}",
    lastHandledBy: "Last handled by {name}",
    noMatchTitle: "No customers match “{q}”",
    noMatchDesc:
      "Search by name, company, NX- code, exact email, or exact phone.",
    createCustomer: "Create customer",
    resultsCount: "{n} results",
    resultOne: "1 result",
    routedToYou: "Routed to you",
    followupsAndEsc: "Follow-ups & escalations",
    noFollowupsMine: "No open follow-ups routed to you.",
    recentlyUpdated: "Recently updated",
    sharedDirectory: "Shared Directory",
    shiftEyebrow: "Your shift · shared directory",
    readyHeading: "Ready when you are, {name}",
    there: "there",
    searchPlaceholder:
      "Search customers by name, company, phone, email, or code...",
    openedShift: "Opened this shift",
    directoryRecords: "Directory records",
    overduesStat: "Overdue",
    openCount: "{n} open",
    filterAll: "All company tasks",
    filterMine: "Routed to me",
    filterOverdue: "Overdue",
    filterEscalated: "Escalated",
    noMatchingTasks: "No matching open tasks.",
    customersCount: "{n} customers",
    importCsv: "Import CSV",
    exportCsv: "Export CSV",
    thCustomer: "Customer",
    thCode: "Code",
    thTier: "Tier",
    thTotalValue: "Total value",
    thLastHandled: "Last handled by",
    none: "None",
    pinnedHandoff: "Pinned handoff ({n} open)",
    routedPrefix: "Routed: {target}",
    markDone: "Mark Done",
    reassign: "Reassign",
    otherFollowups: "Other open follow-ups",
    done: "Done",
    voided: "Voided",
    voidRecord: "Void record",
    voidedBy: "Voided by {name}: {reason}",
    recordTotal: "Record total",
    noRecordsYet: "No {items} yet",
    noRecordsDesc: "Add the first record to start this customer’s ledger.",
    back: "Back",
    edit: "Edit",
    handOffTask: "Hand Off Task",
    archive: "Archive",
    clear: "Clear",
    phoneCopied: "Phone copied",
    emailCopied: "Email copied",
    logCall: "Log Call",
    addNote: "Add Note",
    escalate: "Escalate",
    teamActivity: "Team activity",
    readFullNote: "Read full note",
    recordsCount: "{n} records",
    financialsMasked: "Financials masked",
    kpiOpenFollowups: "Open Follow-Ups",
    kpiOverdueTasks: "Overdue Tasks",
    kpiActiveEsc: "Active Escalations",
    kpiInteractionsToday: "Interactions Today",
    yourTeam: "Your team",
    companyWide: "Company-wide",
    employeeWorkload: "Employee workload",
    workloadStats:
      "{active} active · {overdue} overdue · {interactions} interactions",
    addEmployee: "Add Employee",
    thFullName: "Full Name",
    thUsername: "Username",
    thTeam: "Team",
    thClearance: "Clearance",
    thState: "State",
    thActions: "Actions",
    stateDisabled: "Disabled",
    stateLocked: "Locked",
    stateActive: "Active",
    editRole: "Edit Role",
    resetCreds: "Reset Password/PIN",
    deactivate: "Deactivate",
    auditTitle: "Audit Log",
    auditImmutable:
      "Append-Only Security Log — Records cannot be altered or deleted.",
    auditSearchPh: "Search actor or target",
    allEvents: "All event types",
    thTimestamp: "Timestamp",
    thActor: "Actor",
    thAction: "Action",
    thTarget: "Target",
    thWorkstation: "Workstation",
    thDetails: "Details",
    settingsTitle: "Workspace Settings",
    tabBranding: "Branding & Appearance",
    tabWorkflow: "Workflow, Currency & Slots",
    tabNetwork: "Host & Pairing",
    tabCsv: "CSV Import / Export",
    tabTrash: "Trash Bin",
    tabBackups: "Backups",
    companyIdentity: "Company identity",
    companyName: "Company name",
    uploadLogo: "Upload / Replace logo",
    removeLogo: "Remove logo",
    logoHint:
      "PNG, SVG, JPG or WebP · resized to 256×256 and synced to workstations.",
    brandAccent: "Brand accent",
    livePreview: "Live preview",
    yourCompany: "Your company",
    active: "Active",
    primaryAction: "Primary action",
    accentPill: "Accent pill",
    filterChip: "Filter chip",
    resetBranding: "Reset to Default Nexus Branding",
    saveBranding: "Save branding",
    businessPreset: "Business preset",
    workspaceCurrency: "Workspace currency",
    previewPrefix: "Preview:",
    customerAttrs: "Customer attributes",
    upTo4: "up to 4",
    maskItToggle: "Mask financial figures for IT Admins",
    idleAutoLock: "Idle Auto-Lock",
    saveWorkflow: "Save workflow settings",
    hostMachine: "Host machine",
    lanIp: "LAN IP",
    port: "Port",
    officePairingKey: "Office Pairing Key",
    officePairingKeyWs: "Office Pairing Key (for Workstations)",
    reveal: "Reveal",
    hide: "Hide",
    pairingKeyCopied: "Pairing key copied",
    importCustomers: "Import customers",
    stepOf3: "Step {n} of 3",
    csvFile: "CSV file",
    skipCol: "— Skip —",
    fullName: "Full name",
    company: "Company",
    phone: "Phone",
    email: "Email",
    slotFallback: "Custom slot {n}",
    importedCount: "{n} imported",
    duplicatesSkipped: "{n} duplicates skipped",
    continueBtn: "Continue",
    importAnother: "Import another",
    exportHeading: "Export customers & ledger summaries",
    exportCurrencyNote: "Amounts are exported in {code}",
    thDeleted: "Deleted",
    thBy: "By",
    thPurgesIn: "Purges in",
    daysCount: "{n} days",
    restoreRecord: "Restore Record",
    createBackupTitle: "Create encrypted backup",
    createBackupDesc:
      "Saves the workspace and ledgers as an encrypted .bak snapshot.",
    createBackupBtn: "Create backup",
    restoreBackupTitle: "Restore from backup",
    backupPathPh: "Full path to .bak file",
    recoveryKeyPh: "24-character Recovery Key",
    restoreWorkspaceBtn: "Restore workspace",
    obStepDeployment: "Deployment",
    obStepBranding: "Branding & Owner",
    obStepWorkflow: "Workflow",
    obTitle1: "How will this PC be used?",
    obSub1: "You can pair more workstations later.",
    obModeHost: "Host / Office Server PC",
    obModeHostDesc: "Creates the central database and listens on your LAN.",
    obModeWs: "Workstation / Employee PC",
    obModeWsDesc:
      "Connects to the Host with its LAN IP, port, and Office Pairing Key.",
    obModeSa: "Standalone / Demo Mode",
    obModeSaDesc: "Runs on 127.0.0.1, ideal for trying Nexus.",
    obHostIpPh: "Host LAN IP, e.g. 192.168.1.42",
    obTitle2: "Brand your workspace",
    obSub2:
      "Co-brand Nexus with your company identity. Nexus stays visible as the platform.",
    wsIdentity: "Workspace identity",
    primaryCurrency: "Primary workspace currency",
    logoAdded: "Logo added · click to replace",
    logoUpload: "Upload company logo",
    logoMax: "PNG, SVG, JPG or WebP · max 256×256px",
    ownerCreds: "Owner credentials",
    ownerFullName: "Owner full name",
    password: "Password",
    quickPinLabel: "Quick Shift PIN (4–6 digits)",
    obTitle3: "Pick a business workflow",
    obSub3:
      "Sets each customer’s KPIs, ledger, and record form. Change it later in Settings.",
    obSampleTitle: "Load realistic 10-person team sample data",
    obSampleDesc: "Sample customers, itemized records, and escalations.",
    welcomeNexus: "Welcome to Nexus",
    connectWorkstation: "Connect Workstation",
    launchNexus: "Launch Nexus",
    standaloneLocal: "Standalone Local",
    connectedPrefix: "Connected ·",
    lockedIdle: "Locked after inactivity",
    sessionExpired: "Session ended — sign in again",
    signInWorkspace: "Sign in to your workspace",
    passwordLogin: "Password Login",
    quickShiftPin: "Quick Shift PIN",
    signIn: "Sign in",
    unlockWithPin: "Unlock with PIN",
    poweredByNexus: "Powered by Nexus",
    saveRecoveryTitle: "Save your Recovery Key",
    saveRecoveryDesc:
      "Shown once. Required to restore encrypted backups on another PC.",
    copyKey: "Copy Key",
    recoveryCopied: "Recovery Key copied",
    recoveryAck: "I have saved this Recovery Key in a safe place.",
    continueToSignIn: "Continue to Sign In",
    tier: "Tier",
    possibleDup: "Possible duplicate: {name} ·",
    openExisting: "Open existing",
    createAnyway: "Create anyway",
    cancel: "Cancel",
    editCustomer: "Edit Customer",
    conflictBanner: "Another employee saved changes while you were editing",
    reloadLatest: "Reload latest",
    copyMyEdits: "Copy my edits",
    saveChanges: "Save changes",
    reference: "Reference",
    date: "Date",
    status: "Status",
    itemPh: "Item",
    notePh: "Note",
    addLine: "Add line",
    total: "Total",
    saveRecord: "Save record",
    voidTitle: "Void {ref}",
    voidDesc:
      "Voided records stay visible in the ledger and are excluded from KPI totals.",
    reason: "Reason",
    escalateTitle: "Escalate follow-up",
    handoffTitle: "Hand off task",
    taskTitle: "Task title",
    pinnedNote: "Pinned internal note",
    routeToEmployee: "Route to employee",
    teamQueueOpt: "— Team queue —",
    routeToTeam: "Route to team",
    noneOpt: "— None —",
    dueDateOpt: "Due date (optional)",
    markAsEscalation: "Mark as escalation",
    routeTask: "Route task",
    reassignTask: "Reassign task",
    recipient: "Recipient",
    details: "Details",
    saveActivity: "Save activity",
    copyNote: "Copy note",
    noteCopied: "Note copied",
    close: "Close",
    quickShiftPinShort: "Quick Shift PIN",
    clearance: "Clearance",
    teamIdOpt: "Team ID (optional)",
    teamId: "Team ID",
    createUser: "Create user",
    editRoleTitle: "Edit Role · {name}",
    updateRole: "Update role",
    resetCredsTitle: "Reset credentials · {name}",
    newPassword: "New password",
    newPin: "New PIN",
    saveCredentials: "Save credentials",
    deactivateTitle: "Reassign open tasks before deactivating",
    deactivateDesc:
      "Direct tasks routed to {name} move to the selected teammate. Team-routed tasks stay with the team.",
    reassignTo: "Reassign to",
    onlyIfNoTasks: "— Only if no direct tasks —",
    reassignDeactivate: "Reassign & deactivate",
    toastTaskChanged: "Task changed — reloaded",
    toastTaskDone: "Task marked done",
    toastCopied: "Copied",
    toastArchived: "Moved to Trash Bin",
    toastRestored: "Record restored",
    toastBrandingUpdated: "Branding updated",
    toastBrandingReset: "Branding reset",
    toastSettingsSaved: "Settings saved",
    toastSelectCsv: "Select a CSV file first",
    toastCsvEmpty: "CSV header row is empty",
    toastImported: "Imported {n} customers",
    toastCsvExported: "CSV exported",
    toastBackupSaved: "Backup saved: {path}",
    toastCustomerCreated: "Customer created",
    toastEditsCopied: "Edits copied",
    toastStatusUpdated: "Status updated",
    toastCustomerUpdated: "Customer updated",
    toastRecordSaved: "Record saved · {total}",
    toastRecordVoided: "Record voided",
    toastTaskRouted: "Task pinned & routed",
    toastTaskReassigned: "Task reassigned",
    toastActivityLogged: "Activity logged",
    toastEmployeeAdded: "Employee added",
    toastRoleUpdated: "Role updated",
    toastCredsUpdated: "Credentials updated",
    toastEmployeeDeactivated: "Employee deactivated",
    toastBackupRestored: "Backup restored",
  };

  const AR = {
    langToggle: "EN",
    navHub: "مركز البحث",
    navFu: "المتابعات المفتوحة",
    navDir: "الدليل المشترك",
    navTeam: "نظرة على الفريق",
    navTrash: "سلة المحذوفات",
    navUsers: "المستخدمون والصلاحيات",
    navAudit: "سجل التدقيق",
    navSet: "الإعدادات",
    secWorkspace: "مساحة العمل",
    secManage: "الإدارة",
    recentShift: "آخر الملفات · ورديتك",
    recentTitle: "آخر الملفات المفتوحة",
    recentEmpty: "لم يُفتح أي ملف بعد",
    standaloneLabel: "Nexus · محلي مستقل",
    reconnectingShort: "جارٍ إعادة الاتصال بالمضيف…",
    reconnectingBanner: "تعذّر الوصول للمضيف — جارٍ إعادة المحاولة.",
    walSynced: "مزامنة WAL نشطة",
    lockingIn: "سيتم القفل خلال",
    staySignedIn: "ابقَ مسجّلاً",
    notifications: "الإشعارات",
    noNotifications: "لا توجد إشعارات",
    toggleTheme: "تبديل المظهر",
    lockScreen: "قفل الشاشة",
    newCustomer: "عميل جديد",
    clearanceRequired: "صلاحية مطلوبة",
    clearanceDesc: "صلاحية «{role}» لا تسمح بفتح هذا القسم.",
    backToHub: "العودة لمركز البحث",
    overdue: "متأخر",
    escalated: "مُصعَّد",
    dueToday: "مستحق اليوم",
    inDays: "خلال {n} ي",
    open: "مفتوح",
    routedTo: "محوَّل إلى {target}",
    unassigned: "غير معيَّن",
    teamQueueFallback: "الفريق",
    fromActor: "من {name}",
    lastHandledBy: "آخر متابعة: {name}",
    noMatchTitle: "لا يوجد عملاء يطابقون «{q}»",
    noMatchDesc: "ابحث بالاسم أو الشركة أو رمز NX- أو البريد أو الهاتف.",
    createCustomer: "إنشاء عميل",
    resultsCount: "{n} نتائج",
    resultOne: "نتيجة واحدة",
    routedToYou: "محوَّل إليك",
    followupsAndEsc: "المتابعات والتصعيدات",
    noFollowupsMine: "لا توجد متابعات مفتوحة محوَّلة إليك.",
    recentlyUpdated: "المحدَّثة مؤخراً",
    sharedDirectory: "الدليل المشترك",
    shiftEyebrow: "ورديتك · الدليل المشترك",
    readyHeading: "أهلاً بك يا {name}",
    there: "بك",
    searchPlaceholder: "ابحث بالاسم أو الشركة أو الهاتف أو البريد أو الرمز...",
    openedShift: "مفتوحة هذه الوردية",
    directoryRecords: "سجلات الدليل",
    overduesStat: "متأخرة",
    openCount: "{n} مفتوحة",
    filterAll: "كل مهام الشركة",
    filterMine: "محوَّلة إليّ",
    filterOverdue: "متأخرة",
    filterEscalated: "مُصعَّدة",
    noMatchingTasks: "لا توجد مهام مطابقة.",
    customersCount: "{n} عميل",
    importCsv: "استيراد CSV",
    exportCsv: "تصدير CSV",
    thCustomer: "العميل",
    thCode: "الرمز",
    thTier: "الفئة",
    thTotalValue: "إجمالي القيمة",
    thLastHandled: "آخر متابعة",
    none: "لا يوجد",
    pinnedHandoff: "تسليم مثبّت ({n} مفتوحة)",
    routedPrefix: "محوَّل إلى: {target}",
    markDone: "تم الإنجاز",
    reassign: "إعادة تعيين",
    otherFollowups: "متابعات مفتوحة أخرى",
    done: "تم",
    voided: "مُلغى",
    voidRecord: "إلغاء السجل",
    voidedBy: "أُلغي بواسطة {name}: {reason}",
    recordTotal: "إجمالي السجل",
    noRecordsYet: "لا توجد {items} بعد",
    noRecordsDesc: "أضف أول سجل لبدء دفتر هذا العميل.",
    back: "رجوع",
    edit: "تعديل",
    handOffTask: "تسليم مهمة",
    archive: "أرشفة",
    clear: "مستقر",
    phoneCopied: "تم نسخ الهاتف",
    emailCopied: "تم نسخ البريد",
    logCall: "تسجيل مكالمة",
    addNote: "إضافة ملاحظة",
    escalate: "تصعيد",
    teamActivity: "نشاط الفريق",
    readFullNote: "قراءة الملاحظة كاملة",
    recordsCount: "{n} سجلات",
    financialsMasked: "الأرقام المالية مخفية",
    kpiOpenFollowups: "المتابعات المفتوحة",
    kpiOverdueTasks: "المهام المتأخرة",
    kpiActiveEsc: "التصعيدات النشطة",
    kpiInteractionsToday: "تفاعلات اليوم",
    yourTeam: "فريقك",
    companyWide: "على مستوى الشركة",
    employeeWorkload: "عبء العمل للموظفين",
    workloadStats: "{active} نشطة · {overdue} متأخرة · {interactions} تفاعل",
    addEmployee: "إضافة موظف",
    thFullName: "الاسم الكامل",
    thUsername: "اسم المستخدم",
    thTeam: "الفريق",
    thClearance: "الصلاحية",
    thState: "الحالة",
    thActions: "إجراءات",
    stateDisabled: "معطّل",
    stateLocked: "مقفول",
    stateActive: "نشط",
    editRole: "تعديل الصلاحية",
    resetCreds: "إعادة تعيين كلمة المرور/PIN",
    deactivate: "تعطيل",
    auditTitle: "سجل التدقيق",
    auditImmutable: "سجل أمان للإضافة فقط — لا يمكن تعديل السجلات أو حذفها.",
    auditSearchPh: "ابحث بالمنفّذ أو الهدف",
    allEvents: "كل أنواع الأحداث",
    thTimestamp: "الوقت",
    thActor: "المنفّذ",
    thAction: "الإجراء",
    thTarget: "الهدف",
    thWorkstation: "الجهاز",
    thDetails: "التفاصيل",
    settingsTitle: "إعدادات مساحة العمل",
    tabBranding: "الهوية والمظهر",
    tabWorkflow: "سير العمل والعملة والحقول",
    tabNetwork: "المضيف والربط",
    tabCsv: "استيراد / تصدير CSV",
    tabTrash: "سلة المحذوفات",
    tabBackups: "النسخ الاحتياطي",
    companyIdentity: "هوية الشركة",
    companyName: "اسم الشركة",
    uploadLogo: "رفع / استبدال الشعار",
    removeLogo: "إزالة الشعار",
    logoHint: "PNG أو SVG أو JPG أو WebP · يُضبط إلى 256×256 ويُزامن للأجهزة.",
    brandAccent: "لون الهوية",
    livePreview: "معاينة مباشرة",
    yourCompany: "شركتك",
    active: "نشط",
    primaryAction: "إجراء أساسي",
    accentPill: "شارة مميزة",
    filterChip: "وسم تصفية",
    resetBranding: "استعادة هوية Nexus الافتراضية",
    saveBranding: "حفظ الهوية",
    businessPreset: "نموذج العمل",
    workspaceCurrency: "عملة مساحة العمل",
    previewPrefix: "معاينة:",
    customerAttrs: "حقول العميل",
    upTo4: "حتى 4 حقول",
    maskItToggle: "إخفاء الأرقام المالية عن مسؤول تقنية المعلومات",
    idleAutoLock: "القفل التلقائي عند الخمول",
    saveWorkflow: "حفظ إعدادات العمل",
    hostMachine: "جهاز المضيف",
    lanIp: "عنوان LAN IP",
    port: "المنفذ",
    officePairingKey: "مفتاح ربط المكتب",
    officePairingKeyWs: "مفتاح ربط المكتب (لأجهزة الموظفين)",
    reveal: "إظهار",
    hide: "إخفاء",
    pairingKeyCopied: "تم نسخ مفتاح الربط",
    importCustomers: "استيراد العملاء",
    stepOf3: "الخطوة {n} من 3",
    csvFile: "ملف CSV",
    skipCol: "— تخطي —",
    fullName: "الاسم الكامل",
    company: "الشركة",
    phone: "الهاتف",
    email: "البريد الإلكتروني",
    slotFallback: "حقل مخصص {n}",
    importedCount: "تم استيراد {n}",
    duplicatesSkipped: "تم تخطي {n} مكرر",
    continueBtn: "متابعة",
    importAnother: "استيراد ملف آخر",
    exportHeading: "تصدير العملاء وملخصات الدفاتر",
    exportCurrencyNote: "تُصدَّر المبالغ بعملة {code}",
    thDeleted: "تاريخ الحذف",
    thBy: "بواسطة",
    thPurgesIn: "الحذف النهائي خلال",
    daysCount: "{n} يوم",
    restoreRecord: "استعادة السجل",
    createBackupTitle: "إنشاء نسخة احتياطية مشفّرة",
    createBackupDesc: "يحفظ مساحة العمل والدفاتر كملف ‎.bak مشفّر.",
    createBackupBtn: "إنشاء نسخة احتياطية",
    restoreBackupTitle: "الاستعادة من نسخة احتياطية",
    backupPathPh: "المسار الكامل لملف ‎.bak",
    recoveryKeyPh: "مفتاح الاسترداد (24 حرفاً)",
    restoreWorkspaceBtn: "استعادة مساحة العمل",
    obStepDeployment: "التشغيل",
    obStepBranding: "الهوية والمالك",
    obStepWorkflow: "سير العمل",
    obTitle1: "كيف سيُستخدم هذا الجهاز؟",
    obSub1: "يمكنك ربط أجهزة إضافية لاحقاً.",
    obModeHost: "جهاز مضيف / خادم المكتب",
    obModeHostDesc:
      "ينشئ قاعدة البيانات المركزية ويستقبل اتصالات الشبكة المحلية.",
    obModeWs: "جهاز عمل / موظف",
    obModeWsDesc: "يتصل بالمضيف عبر عنوان LAN IP والمنفذ ومفتاح ربط المكتب.",
    obModeSa: "وضع مستقل / تجريبي",
    obModeSaDesc: "يعمل محلياً على 127.0.0.1 لتجربة Nexus.",
    obHostIpPh: "عنوان المضيف مثل 192.168.1.42",
    obTitle2: "خصّص هوية مساحة العمل",
    obSub2: "اعرض هوية شركتك مع بقاء Nexus ظاهراً كمنصة.",
    wsIdentity: "هوية مساحة العمل",
    primaryCurrency: "العملة الأساسية",
    logoAdded: "تمت إضافة الشعار · انقر للاستبدال",
    logoUpload: "رفع شعار الشركة",
    logoMax: "PNG أو SVG أو JPG أو WebP · بحد أقصى 256×256px",
    ownerCreds: "بيانات المالك",
    ownerFullName: "الاسم الكامل للمالك",
    password: "كلمة المرور",
    quickPinLabel: "رمز PIN السريع (4–6 أرقام)",
    obTitle3: "اختر نموذج عملك",
    obSub3: "يضبط المؤشرات والدفتر ونموذج السجلات، ويمكن تغييره لاحقاً.",
    obSampleTitle: "تحميل بيانات تجريبية لفريق من 10 أفراد",
    obSampleDesc: "عملاء وسجلات مفصّلة وتصعيدات جاهزة للتجربة.",
    welcomeNexus: "مرحباً بك في Nexus",
    connectWorkstation: "ربط جهاز العمل",
    launchNexus: "تشغيل Nexus",
    standaloneLocal: "محلي مستقل",
    connectedPrefix: "متصل ·",
    lockedIdle: "تم القفل بعد فترة خمول",
    sessionExpired: "انتهت الجلسة — سجّل الدخول مجدداً",
    signInWorkspace: "سجّل الدخول إلى مساحة العمل",
    passwordLogin: "كلمة المرور",
    quickShiftPin: "رمز الوردية السريع",
    signIn: "تسجيل الدخول",
    unlockWithPin: "فتح برمز PIN",
    poweredByNexus: "يعمل بواسطة Nexus",
    saveRecoveryTitle: "احفظ مفتاح الاسترداد",
    saveRecoveryDesc:
      "يظهر مرة واحدة فقط، ومطلوب لاستعادة النسخ المشفّرة على جهاز آخر.",
    copyKey: "نسخ المفتاح",
    recoveryCopied: "تم نسخ مفتاح الاسترداد",
    recoveryAck: "حفظت مفتاح الاسترداد في مكان آمن.",
    continueToSignIn: "المتابعة لتسجيل الدخول",
    tier: "الفئة",
    possibleDup: "عميل مكرر محتمل: {name} ·",
    openExisting: "فتح الموجود",
    createAnyway: "إنشاء على أي حال",
    cancel: "إلغاء",
    editCustomer: "تعديل العميل",
    conflictBanner: "حفظ موظف آخر تعديلات أثناء تحريرك",
    reloadLatest: "تحميل الأحدث",
    copyMyEdits: "نسخ تعديلاتي",
    saveChanges: "حفظ التغييرات",
    reference: "المرجع",
    date: "التاريخ",
    status: "الحالة",
    itemPh: "البند",
    notePh: "ملاحظة",
    addLine: "إضافة بند",
    total: "الإجمالي",
    saveRecord: "حفظ السجل",
    voidTitle: "إلغاء {ref}",
    voidDesc: "تبقى السجلات المُلغاة ظاهرة في الدفتر وتُستبعد من المؤشرات.",
    reason: "السبب",
    escalateTitle: "تصعيد المتابعة",
    handoffTitle: "تسليم مهمة",
    taskTitle: "عنوان المهمة",
    pinnedNote: "ملاحظة داخلية مثبّتة",
    routeToEmployee: "تحويل إلى موظف",
    teamQueueOpt: "— قائمة الفريق —",
    routeToTeam: "تحويل إلى فريق",
    noneOpt: "— لا يوجد —",
    dueDateOpt: "تاريخ الاستحقاق (اختياري)",
    markAsEscalation: "تحديد كتصعيد",
    routeTask: "توجيه المهمة",
    reassignTask: "إعادة تعيين المهمة",
    recipient: "المستلم",
    details: "التفاصيل",
    saveActivity: "حفظ النشاط",
    copyNote: "نسخ الملاحظة",
    noteCopied: "تم نسخ الملاحظة",
    close: "إغلاق",
    quickShiftPinShort: "رمز PIN السريع",
    clearance: "الصلاحية",
    teamIdOpt: "رقم الفريق (اختياري)",
    teamId: "رقم الفريق",
    createUser: "إنشاء مستخدم",
    editRoleTitle: "تعديل الصلاحية · {name}",
    updateRole: "تحديث الصلاحية",
    resetCredsTitle: "إعادة تعيين البيانات · {name}",
    newPassword: "كلمة المرور الجديدة",
    newPin: "رمز PIN الجديد",
    saveCredentials: "حفظ البيانات",
    deactivateTitle: "أعد تعيين المهام قبل التعطيل",
    deactivateDesc:
      "تنتقل المهام المباشرة لـ {name} إلى الزميل المختار، بينما تبقى مهام الفريق كما هي.",
    reassignTo: "إعادة تعيين إلى",
    onlyIfNoTasks: "— فقط إن لم توجد مهام مباشرة —",
    reassignDeactivate: "إعادة التعيين والتعطيل",
    toastTaskChanged: "تغيّرت المهمة — أُعيد التحميل",
    toastTaskDone: "تم إنهاء المهمة",
    toastCopied: "تم النسخ",
    toastArchived: "نُقل إلى سلة المحذوفات",
    toastRestored: "تمت استعادة السجل",
    toastBrandingUpdated: "تم تحديث الهوية",
    toastBrandingReset: "تمت استعادة الهوية الافتراضية",
    toastSettingsSaved: "تم حفظ الإعدادات",
    toastSelectCsv: "اختر ملف CSV أولاً",
    toastCsvEmpty: "صف العناوين في CSV فارغ",
    toastImported: "تم استيراد {n} عميل",
    toastCsvExported: "تم تصدير CSV",
    toastBackupSaved: "تم حفظ النسخة: {path}",
    toastCustomerCreated: "تم إنشاء العميل",
    toastEditsCopied: "تم نسخ التعديلات",
    toastStatusUpdated: "تم تحديث الحالة",
    toastCustomerUpdated: "تم تحديث العميل",
    toastRecordSaved: "تم حفظ السجل · {total}",
    toastRecordVoided: "تم إلغاء السجل",
    toastTaskRouted: "تم تثبيت المهمة وتوجيهها",
    toastTaskReassigned: "تمت إعادة تعيين المهمة",
    toastActivityLogged: "تم تسجيل النشاط",
    toastEmployeeAdded: "تمت إضافة الموظف",
    toastRoleUpdated: "تم تحديث الصلاحية",
    toastCredsUpdated: "تم تحديث بيانات الدخول",
    toastEmployeeDeactivated: "تم تعطيل الموظف",
    toastBackupRestored: "تمت استعادة النسخة الاحتياطية",
  };

  const ROLE_AR = {
    FRONTLINE: "واجهة أمامية",
    TEAM_LEAD: "قائد فريق",
    OPS_MANAGER: "مدير عمليات",
    IT_ADMIN: "مسؤول تقنية المعلومات",
    OWNER: "مالك العمل",
  };

  const STATUS_AR = {
    Processing: "قيد التجهيز",
    "In Transit": "في الطريق",
    Delivered: "تم التسليم",
    Draft: "مسودة",
    Paid: "مدفوعة",
    Scheduled: "مجدولة",
    "Past Due": "متأخرة السداد",
    "In Progress": "قيد التنفيذ",
    Active: "نشط",
    Completed: "مكتمل",
    Planned: "مخطط",
    Open: "مفتوح",
    Resolved: "محلول",
    Sent: "مُرسَل",
    Won: "ناجح",
    Lost: "مفقود",
  };

  const TIER_AR = {
    Standard: "قياسي",
    Growth: "نمو",
    Enterprise: "مؤسسات",
  };

  const CUR_AR = {
    EGP: "جنيه مصري",
    SAR: "ريال سعودي",
    AED: "درهم إماراتي",
    USD: "دولار أمريكي",
    EUR: "يورو",
  };

  const ACC_AR = {
    cobalt: "أزرق كوبالت",
    emerald: "زمردي",
    indigo: "نيلي",
    charcoal: "رمادي فحمي",
    amber: "ذهبي كهرماني",
    crimson: "قرمزي",
    teal: "تركوازي",
    violet: "بنفسجي",
  };

  const PS_AR = {
    orders: {
      n: "الطلبات والتنفيذ",
      k: ["إجمالي الطلبات", "إجمالي الإنفاق", "متوسط الطلب", "شحنات نشطة"],
      h: [
        "رقم الطلب",
        "تاريخ الطلب",
        "ملخص البنود",
        "حالة التنفيذ",
        "إجمالي الطلب",
      ],
      i: [
        "المنتج / الرمز",
        "ملاحظات",
        "الكمية",
        "سعر الوحدة",
        "المجموع الفرعي",
      ],
      cta: "+ طلب جديد",
      t: "الطلبات",
    },
    subscriptions: {
      n: "الاشتراكات والخطط",
      k: [
        "الخطة النشطة",
        "قيمة الدورة الحالية",
        "التجديد القادم",
        "إجمالي الفوترة",
      ],
      h: [
        "الدورة / الفاتورة",
        "فترة الفوترة",
        "الخطة والإضافات",
        "حالة الفوترة",
        "مبلغ الدورة",
      ],
      i: [
        "الخطة / الإضافة",
        "ملاحظات",
        "الكمية",
        "سعر الوحدة",
        "المجموع الفرعي",
      ],
      cta: "+ دورة فوترة جديدة",
      t: "دورات الفوترة",
    },
    projects: {
      n: "مشاريع العملاء والعقود",
      k: [
        "مشاريع نشطة",
        "إجمالي قيمة العقود",
        "متوسط القيمة",
        "المرحلة القادمة",
      ],
      h: [
        "المشروع / النطاق",
        "الفترة المستهدفة",
        "ملخص المخرجات",
        "المرحلة",
        "قيمة العقد",
      ],
      i: [
        "مخرج المرحلة",
        "الحالة / ملاحظات",
        "الكمية",
        "التكلفة",
        "المجموع الفرعي",
      ],
      cta: "+ مشروع جديد",
      t: "المشاريع",
    },
    services: {
      n: "المواعيد وزيارات الخدمة",
      k: ["إجمالي الزيارات", "آخر زيارة", "تذاكر مفتوحة", "إجمالي رسوم الخدمة"],
      h: [
        "رقم التذكرة",
        "تاريخ الزيارة",
        "الأعمال والقطع",
        "حالة التذكرة",
        "رسوم الخدمة",
      ],
      i: [
        "بند الفحص / العمل",
        "الفني / ملاحظات",
        "الكمية",
        "الرسوم",
        "المجموع الفرعي",
      ],
      cta: "+ تسجيل زيارة خدمة",
      t: "زيارات الخدمة",
    },
    quotes: {
      n: "عروض الأسعار وصفقات B2B",
      k: ["إجمالي العروض", "صفقات رابحة", "نسبة الفوز", "نافذة العرض النشط"],
      h: [
        "رقم العرض",
        "الإصدار / الصلاحية",
        "ملخص البنود",
        "مرحلة الصفقة",
        "إجمالي العرض",
      ],
      i: [
        "البند المقترح",
        "الشروط / ملاحظات",
        "الكمية",
        "سعر الوحدة",
        "المجموع الفرعي",
      ],
      cta: "+ عرض سعر جديد",
      t: "عروض الأسعار",
    },
  };

  function t(key, vars = null) {
    const dict = isAr() ? AR : EN;
    let out = dict[key] ?? EN[key] ?? key;
    if (vars) {
      Object.entries(vars).forEach(([k, v]) => {
        out = out.replaceAll(`{${k}}`, String(v));
      });
    }
    return out;
  }

  function presetOf(key) {
    const base = PS[key] || PS.orders;
    if (!isAr()) return base;
    return { ...base, ...(PS_AR[key] || PS_AR.orders) };
  }

  const trRole = (role) =>
    isAr() ? ROLE_AR[role] || role : (RL[role] && RL[role][0]) || role;
  const trStatus = (st) => (isAr() ? STATUS_AR[st] || st : st);
  const trTier = (tier) => (isAr() ? TIER_AR[tier] || tier : tier);
  const trCurName = (code) =>
    isAr() ? CUR_AR[code] || code : (CUR[code] && CUR[code][1]) || code;
  const trAccName = (key) =>
    isAr() ? ACC_AR[key] || key : (ACC[key] && ACC[key][2]) || key;
  const trType = (kind) => {
    if (!isAr()) return kind;
    if (kind === "CALL") return "مكالمة";
    if (kind === "NOTE") return "ملاحظة";
    return kind;
  };

  function fmtRel(unixSec) {
    if (!isAr()) return relTime(unixSec);
    if (!unixSec) return "";
    const diff = Math.max(0, Math.floor(Date.now() / 1000) - Number(unixSec));
    if (diff < 60) return "الآن";
    if (diff < 3600) return `منذ ${Math.floor(diff / 60)} د`;
    if (diff < 86400) return `منذ ${Math.floor(diff / 3600)} س`;
    return `منذ ${Math.floor(diff / 86400)} ي`;
  }

  const MONTHS = [
    "Jan",
    "Feb",
    "Mar",
    "Apr",
    "May",
    "Jun",
    "Jul",
    "Aug",
    "Sep",
    "Oct",
    "Nov",
    "Dec",
  ];

  function todayDisplayDate() {
    const d = new Date();
    return `${MONTHS[d.getMonth()]} ${d.getDate()}, ${d.getFullYear()}`;
  }

  function parseCsvHeaderRow(text) {
    const clean = String(text || "").replace(/^\uFEFF/, "");
    const headers = [];
    let field = "";
    let inQuotes = false;

    for (let i = 0; i < clean.length; i += 1) {
      const ch = clean[i];
      if (inQuotes) {
        if (ch === '"' && clean[i + 1] === '"') {
          field += '"';
          i += 1;
        } else if (ch === '"') {
          inQuotes = false;
        } else {
          field += ch;
        }
      } else if (ch === '"') {
        inQuotes = true;
      } else if (ch === ",") {
        headers.push(field.trim());
        field = "";
      } else if (ch === "\r" || ch === "\n") {
        break;
      } else {
        field += ch;
      }
    }

    headers.push(field.trim());
    return headers.filter((h, idx) => h.length > 0 || idx < headers.length - 1);
  }

  function guessCsvMap(headers) {
    const find = (patterns) =>
      headers.findIndex((h) => patterns.some((rx) => rx.test(h)));
    const fullName = find([/^full\s*name$/i, /customer/i, /name/i]);
    return {
      fullName: fullName >= 0 ? fullName : headers.length ? 0 : -1,
      companyLabel: find([/company/i, /business/i, /org/i]),
      phone: find([/phone/i, /mobile/i, /tel/i]),
      email: find([/e-?mail/i]),
      slot0: -1,
      slot1: -1,
      slot2: -1,
      slot3: -1,
    };
  }

  const IC = {
    search: '<circle cx="11" cy="11" r="7"/><path d="M20 20l-3.5-3.5"/>',
    list: '<path d="M9 6h11M9 12h11M9 18h11M4 6h.01M4 12h.01M4 18h.01"/>',
    table:
      '<rect x="3" y="4" width="18" height="16" rx="2"/><path d="M3 10h18M3 15h18M9 4v16"/>',
    bell: '<path d="M6 16v-5a6 6 0 0112 0v5l2 2H4zM10 21h4"/>',
    sun: '<circle cx="12" cy="12" r="4"/><path d="M12 2v2M12 20v2M4 12H2M22 12h-2M5 5l1.5 1.5M17.5 17.5L19 19M5 19l1.5-1.5M17.5 6.5L19 5"/>',
    moon: '<path d="M20 14A8 8 0 019.5 4 8 8 0 1020 14z"/>',
    lock: '<rect x="5" y="11" width="14" height="9" rx="2"/><path d="M8 11V8a4 4 0 018 0v3"/>',
    users:
      '<circle cx="9" cy="8" r="3.5"/><path d="M2.5 20a6.5 6.5 0 0113 0M16 5a3.5 3.5 0 010 7M18 14a6.5 6.5 0 013.5 6"/>',
    shield: '<path d="M12 3l8 3v6c0 5-3.5 8-8 9-4.5-1-8-4-8-9V6z"/>',
    gear: '<circle cx="12" cy="12" r="3"/><path d="M12 2v3M12 19v3M2 12h3M19 12h3M5 5l2 2M17.5 17l2 2M5 19l2-2M17 7l2-2"/>',
    trash: '<path d="M4 7h16M9 7V4h6v3M6 7l1 13h10l1-13"/>',
    chart: '<path d="M4 20V10M10 20V4M16 20v-8M22 20H2"/>',
    plus: '<path d="M12 5v14M5 12h14"/>',
    phone:
      '<path d="M5 4h4l2 5-2.5 1.5a11 11 0 005 5L15 13l5 2v4a2 2 0 01-2 2A16 16 0 013 6a2 2 0 012-2z"/>',
    mail: '<rect x="3" y="5" width="18" height="14" rx="2"/><path d="M3 7l9 6 9-6"/>',
    copy: '<rect x="9" y="9" width="11" height="11" rx="2"/><path d="M5 15V6a2 2 0 012-2h9"/>',
    menu: '<path d="M4 6h16M4 12h16M4 18h16"/>',
    check: '<path d="M5 12l5 5 9-10"/>',
    back: '<path d="M15 5l-7 7 7 7"/>',
    clock: '<circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/>',
    send: '<path d="M4 12l16-8-6 16-2-7z"/>',
    note: '<path d="M5 4h14v16H5zM9 9h6M9 13h4"/>',
    chev: '<path d="M9 6l6 6-6 6"/>',
    up: '<path d="M12 19V5M5 12l7-7 7 7"/>',
  };

  const FLIP_ICONS = new Set(["chev", "back", "send"]);
  const MK =
    '<svg viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M7 17V7l10 10V7"/><circle cx="7" cy="17" r="1.3" fill="#fff"/><circle cx="17" cy="7" r="1.3" fill="#fff"/></svg>';
  const I = (name) =>
    `<svg class="${FLIP_ICONS.has(name) ? "rtl-flip" : ""}" viewBox="0 0 24 24" width="16" height="16" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round">${IC[name] || ""}</svg>`;
  const P = (text, color = "gry") =>
    `<span class="p" style="--c:var(--${color})">${text}</span>`;
  const PD = (text, color = "gry") =>
    `<span class="p" style="--c:var(--${color})"><i class="dot" style="--c:var(--${color})"></i>${esc(text)}</span>`;
  const K = (key) => `<span class="k">${esc(key)}</span>`;
  const B = (label, cls = "", attrs = "") =>
    `<button type="button" class="btn ${cls}" ${attrs}>${label}</button>`;
  const langBtn = () => B(esc(t("langToggle")), "", 'data-act="toggle-lang"');

  const initials = (name) =>
    String(name || "N")
      .trim()
      .split(/\s+/)
      .map((w) => w[0] || "")
      .join("")
      .slice(0, 2)
      .toUpperCase() || "N";
  const avatarMonogram = (name, tier = "Standard", size = 36) => {
    const cls = tier === "Enterprise" ? "e" : tier === "Growth" ? "gr" : "st";
    return `<div class="mg ${cls}" style="width:${size}px;height:${size}px;font-size:${size > 40 ? 15 : 12}px">${esc(initials(name))}</div>`;
  };

  function resolveLogoSrc(src) {
    if (!src) return "";
    try {
      const url = new URL(src, location.href);
      if (url.pathname === "/branding/logo") {
        const file = url.searchParams.get("v");
        if (file) {
          return `https://branding.nexus.local/${encodeURIComponent(file)}`;
        }
      }
    } catch {
      // Keep non-URL values as-is.
    }
    return src;
  }

  function companyMark(size, srcOverride = null, nameOverride = null) {
    const rawSrc = srcOverride !== null ? srcOverride : S.boot.logoUrl;
    const src = resolveLogoSrc(rawSrc);
    const name = nameOverride !== null ? nameOverride : S.boot.companyName;
    if (src) {
      return `<img class="cmi" alt="" src="${esc(src)}" style="width:${size}px;height:${size}px" data-fallback-initials="${esc(initials(name))}" data-fallback-size="${size}">`;
    }
    return `<span class="lg" style="width:${size}px;height:${size}px;font-size:${Math.round(size * 0.42)}px">${esc(initials(name))}</span>`;
  }

  function highlight(raw) {
    const safe = esc(raw);
    const q = S.q.trim();
    if (!q) return safe;
    const escapedQuery = esc(q).replace(/[.*+?^${}()|[\]\\]/g, "\\$&");
    return safe.replace(
      new RegExp(`(${escapedQuery})`, "ig"),
      "<mark>$1</mark>",
    );
  }

  function moneyHtml(val) {
    if (!val) return `<span class="mono">${esc(fmtPlain(0))}</span>`;
    return `<span class="mono">${esc(val.formatted)}</span>`;
  }

  function taskBadge(task) {
    if (task.isOverdue) return P(esc(t("overdue")), "red");
    if (task.isEscalated) return P(esc(t("escalated")), "red");
    if (task.dueAt) {
      const diff = Number(task.dueAt) - Math.floor(Date.now() / 1000);
      if (diff <= 86400) return P(esc(t("dueToday")), "amb");
      return P(esc(t("inDays", { n: Math.ceil(diff / 86400) })), "gry");
    }
    return P(esc(t("open")), "amb");
  }

  function swatchGrid(selectedKey, actName) {
    return `<div class="sw">${Object.entries(ACC)
      .map(
        ([k, v]) => `
      <button type="button" class="swb ${selectedKey === k ? "on" : ""}" data-act="${actName}" data-accent="${k}">
        <i style="background:${S.dark ? v[1] : v[0]}"></i>
        <span>${esc(trAccName(k))}</span>
      </button>`,
      )
      .join("")}</div>`;
  }

  function brandPreview(companyName, logoSrc) {
    return `<div class="c g" style="background:var(--nav)">
      <div class="eb">${esc(t("livePreview"))}</div>
      <div class="row" style="gap:10px;padding:10px;background:var(--sf);border:1px solid var(--bd);border-radius:10px">
        ${companyMark(32, logoSrc, companyName)}
        <b>${esc(companyName || t("yourCompany"))}</b>
        <span style="flex:1"></span>
        ${P(esc(t("active")), "grn")}
      </div>
      <div class="row" style="flex-wrap:wrap">
        ${B(esc(t("primaryAction")), "pr")}
        ${P(esc(t("accentPill")), "ac")}
        <span class="chip on">${esc(t("filterChip"))}</span>
      </div>
    </div>`;
  }

  const NAV_ITEMS = [
    [
      "hub",
      "navHub",
      "search",
      "FRONTLINE TEAM_LEAD OPS_MANAGER IT_ADMIN OWNER",
      "/",
    ],
    [
      "fu",
      "navFu",
      "list",
      "FRONTLINE TEAM_LEAD OPS_MANAGER IT_ADMIN OWNER",
      "count",
    ],
    [
      "dir",
      "navDir",
      "table",
      "FRONTLINE TEAM_LEAD OPS_MANAGER IT_ADMIN OWNER",
      "",
    ],
    ["team", "navTeam", "chart", "TEAM_LEAD OPS_MANAGER OWNER", ""],
    ["trash", "navTrash", "trash", "OPS_MANAGER OWNER", ""],
    ["users", "navUsers", "users", "IT_ADMIN OWNER", ""],
    ["audit", "navAudit", "shield", "IT_ADMIN OWNER", ""],
    ["set", "navSet", "gear", "IT_ADMIN OWNER", ""],
  ];

  const ROLE_ACCESS = {
    team: "TEAM_LEAD OPS_MANAGER OWNER",
    users: "IT_ADMIN OWNER",
    audit: "IT_ADMIN OWNER",
    set: "OPS_MANAGER IT_ADMIN OWNER",
  };

  function recentListHtml() {
    if (!S.recent.length) {
      return `<div class="mu" style="padding:6px 10px;font-size:12px">${esc(t("recentEmpty"))}</div>`;
    }
    return S.recent
      .map(
        (c) => `
      <div class="rc row" data-act="open-customer" data-id="${c.id}">
        ${avatarMonogram(c.fullName, c.tierLabel, 28)}
        <div>
          <b>${esc(c.fullName)}</b>
          <div>${esc(c.companyLabel || "—")} · <span class="mono">${esc(c.customerCode)}</span></div>
        </div>
      </div>`,
      )
      .join("");
  }

  function shell(crumb, body) {
    const role = (S.user && S.user.role) || "FRONTLINE";
    const userName = (S.user && S.user.fullName) || "";
    const activeId =
      S.scr === "work"
        ? S.v === "c360"
          ? S.pv
          : S.v
        : S.scr === "set" && S.setTab === 4
          ? "trash"
          : S.scr;

    const visibleNav = NAV_ITEMS.filter((n) => n[3].includes(role));
    const manageStart = visibleNav.findIndex(
      (x) => !["hub", "fu", "dir"].includes(x[0]),
    );
    const navHtml = visibleNav
      .map((n, ix) => {
        const label = t(n[1]);
        const head =
          ix === 0
            ? `<div class="sh" style="padding-top:2px">${esc(t("secWorkspace"))}</div>`
            : ix === manageStart
              ? `<div class="sh">${esc(t("secManage"))}</div>`
              : "";
        const tail =
          n[4] === "count"
            ? S.followups.length
              ? P(String(S.followups.length), "red")
              : ""
            : n[4]
              ? K(n[4])
              : "";
        return `${head}<button type="button" class="ni ${n[0] === activeId ? "on" : ""}" title="${esc(label)}" data-nav="${n[0]}">${I(n[2])}<span>${esc(label)}</span>${tail}</button>`;
      })
      .join("");

    const parts = crumb.split(" / ");
    const crumbHtml = parts
      .map(
        (p, idx) =>
          `<span style="${idx === parts.length - 1 ? "color:var(--ink);font-weight:500" : ""}">${esc(p)}</span>`,
      )
      .join(I("chev"));

    const hostLabel =
      S.boot.nodeMode === "STANDALONE"
        ? t("standaloneLabel")
        : `Nexus · ${S.boot.hostIp}:${S.boot.port}`;

    const bellHtml = S.bellOpen
      ? `<div class="bell">${
          S.notifications.length
            ? S.notifications
                .slice(0, 8)
                .map(
                  (n) => `
          <div data-act="mark-notif" data-id="${n.id}" data-cid="${n.customerId}">
            <b>${n.isRead ? "" : "• "}${esc(n.message)}</b>
            <div class="mu mono" style="font-size:11px">${esc(fmtRel(n.createdAt))}</div>
          </div>`,
                )
                .join("")
            : `<div class="mu">${esc(t("noNotifications"))}</div>`
        }</div>`
      : "";

    const denied = ROLE_ACCESS[S.scr] && !ROLE_ACCESS[S.scr].includes(role);
    const deniedBody = `<div class="body"><div class="c g" style="max-width:420px;margin:48px auto;text-align:center;justify-items:center">
      ${I("lock")}
      <h3>${esc(t("clearanceRequired"))}</h3>
      <p class="s2">${esc(t("clearanceDesc", { role: trRole(role) }))}</p>
      ${B(esc(t("backToHub")), "", 'data-nav="hub"')}
    </div></div>`;

    return `<div class="app ${S.navOpen ? "nv" : ""}">
      <div class="bh">${companyMark(30)}<b>${esc(S.boot.companyName)}</b></div>
      <header class="top">
        <button type="button" class="btn hb" data-act="toggle-nav">${I("menu")}</button>
        <span class="tcm">${companyMark(28)}</span>
        <span class="hm crumb">${crumbHtml}</span>
        <span class="ttl">${esc(parts[parts.length - 1])}</span>
        <span class="sp"></span>
        <span class="hm hp">${P(esc(presetOf(S.boot.presetType).n), "ac")}</span>
        ${langBtn()}
        <button type="button" class="btn" title="${esc(t("notifications"))}" data-act="toggle-bell" style="position:relative">
          ${I("bell")}
          ${S.unreadCount > 0 ? `<span class="p" style="--c:var(--red);position:absolute;top:-7px;inset-inline-end:-7px;padding:0 5px">${S.unreadCount}</span>` : ""}
        </button>
        <button type="button" class="btn thm" title="${esc(t("toggleTheme"))}" data-act="toggle-theme">${I(S.dark ? "sun" : "moon")}</button>
        <span class="row hm">
          <div class="av">${esc(initials(userName))}</div>
          <span class="row hp" style="gap:8px"><span>${esc(userName)}</span>${P(esc(trRole(role)), RL[role][1])}</span>
        </span>
        <button type="button" class="btn" title="${esc(t("lockScreen"))}" data-act="lock-screen">${I("lock")}</button>
        <button type="button" class="btn pr" data-act="open-modal" data-modal="new">${I("plus")}<span class="hm">${esc(t("newCustomer"))}</span><span class="hm">${K("N")}</span></button>
      </header>
      <nav class="sb">
        <div class="dbh">${companyMark(30)}<b>${esc(S.boot.companyName)}</b></div>
        <div class="usr"><div class="av">${esc(initials(userName))}</div><div><b>${esc(userName)}</b><div>${P(esc(trRole(role)), RL[role][1])}</div></div></div>
        ${navHtml}
        <button type="button" class="ni rcb" title="${esc(t("recentTitle"))}" data-act="toggle-pop">${I("clock")}</button>
        <div class="sh rcl">${esc(t("recentShift"))}</div>
        <div class="rcl">${recentListHtml()}</div>
        <div class="sf2">
          <i class="lg nxm" title="Nexus">${MK}</i>
          <i class="dot" style="--c:var(--${S.boot.reconnecting ? "amb" : "grn"})"></i>
          <span>${S.boot.reconnecting ? esc(t("reconnectingShort")) : `<span class="mono">${esc(hostLabel)}</span><br>${esc(t("walSynced"))}`}</span>
        </div>
        ${S.popOpen ? `<div class="pop"><div class="sh" style="padding-top:4px">${esc(t("recentTitle"))}</div>${recentListHtml()}</div>` : ""}
      </nav>
      <div class="main">
        ${bellHtml}
        ${S.boot.reconnecting ? `<div class="bn" style="--c:var(--amb);border-radius:0;border-width:0 0 1px;padding:6px 16px">${I("clock")}<span>${esc(t("reconnectingBanner"))}</span></div>` : ""}
        ${S.idleWarnSec > 0 ? `<div class="bn" style="--c:var(--amb);border-radius:0;border-width:0 0 1px;padding:6px 16px">${I("clock")}<span>${esc(t("lockingIn"))} <b class="mono">${S.idleWarnSec}s</b></span><span style="flex:1"></span>${B(esc(t("staySignedIn")), "", 'data-act="stay-signed-in"')}</div>` : ""}
        ${denied ? deniedBody : body}
      </div>
      <div class="scrim" data-act="close-nav"></div>
    </div>`;
  }

  function followupCard(task) {
    const borderColor = task.isOverdue || task.isEscalated ? "red" : "amb";
    const targetLabel =
      task.routedToUserName || task.routedToTeamName || t("unassigned");
    return `<div class="c qc" style="border-inline-start:3px solid var(--${borderColor})" data-act="open-customer" data-id="${task.customerId}">
      <div class="row" style="gap:12px">
        ${avatarMonogram(task.customerName, task.tierLabel)}
        <div style="flex:1;min-width:0">
          <div class="row" style="flex-wrap:wrap;gap:6px"><b style="font-size:14px">${esc(task.customerName)}</b><span class="mu">${esc(task.companyLabel)}</span></div>
          <div class="s2">${esc(task.title)}</div>
        </div>
        ${taskBadge(task)}
      </div>
      ${task.handoffNote ? `<div class="s2" style="background:var(--nav);border-radius:8px;padding:8px 12px">${I("note")}<span style="margin-inline-start:6px">${esc(task.handoffNote)}</span></div>` : ""}
      <div class="row" style="flex-wrap:wrap">
        ${PD(t("routedTo", { target: targetLabel }), "amb")}
        <span class="mu">${esc(t("fromActor", { name: task.createdByName }))} · <span class="mono">${esc(fmtRel(task.createdAt))}</span></span>
        <span style="flex:1"></span>
        <span class="ret">${esc(t("open"))} ${K("↵")}</span>
      </div>
    </div>`;
  }

  function customerRow(c) {
    const preset = presetOf(S.boot.presetType);
    return `<div class="c qc rw" data-act="open-customer" data-id="${c.id}">
      ${avatarMonogram(c.fullName, c.tierLabel)}
      <div style="min-width:0">
        <b>${highlight(c.fullName)}</b> <span class="mu">${highlight(c.companyLabel)}</span>
        <div class="mono mu" style="font-size:11px">${highlight(c.customerCode)} · ${esc(c.phone || "—")}</div>
      </div>
      <div style="text-align:end">
        <div style="font-weight:500">${moneyHtml(c.totalValue)}</div>
        <div class="mu" style="font-size:11px">${c.recordCount} ${esc(preset.t.toLowerCase())}</div>
      </div>
      <div class="mu hm" style="min-width:150px;text-align:end">
        ${esc(t("lastHandledBy", { name: c.lastHandledBy }))}
        <div class="mono" style="font-size:11px">${esc(fmtRel(c.lastHandledAt))}</div>
      </div>
      <span class="ret">${K("↵")}</span>
    </div>`;
  }

  function emptySearch(q) {
    return `<div class="c g" style="text-align:center;padding:44px 24px;justify-items:center">
      <div class="mg st" style="width:48px;height:48px;border-radius:14px">${I("search")}</div>
      <h3>${esc(t("noMatchTitle", { q }))}</h3>
      <p class="s2">${esc(t("noMatchDesc"))}</p>
      ${B(`${I("plus")} ${esc(t("createCustomer"))}`, "pr", 'data-act="open-modal" data-modal="new"')}
    </div>`;
  }

  function renderHubResults() {
    const q = S.q.trim();
    if (q) {
      const countText =
        S.searchResults.length === 1
          ? t("resultOne")
          : t("resultsCount", { n: S.searchResults.length });
      return S.searchResults.length
        ? `<div class="eb" style="margin-bottom:10px">${esc(countText)}</div><div class="q">${S.searchResults.map(customerRow).join("")}</div>`
        : emptySearch(q);
    }

    const mine = S.followups.filter(
      (task) => S.user && task.routedToUserId === S.user.id,
    );
    return `<div class="row" style="margin-bottom:10px"><h3>${esc(t("routedToYou"))}</h3>${P(String(mine.length), "amb")}<span class="mu">${esc(t("followupsAndEsc"))}</span></div>
      <div class="q">${mine.length ? mine.map(followupCard).join("") : `<div class="c mu">${esc(t("noFollowupsMine"))}</div>`}</div>
      <div class="row" style="margin:28px 0 10px"><h3>${esc(t("recentlyUpdated"))}</h3><span class="mu">${esc(t("sharedDirectory"))}</span></div>
      <div class="q">${S.directory.slice(0, 6).map(customerRow).join("")}</div>`;
  }

  function viewHub() {
    const firstName = ((S.user && S.user.fullName) || t("there")).split(
      /\s+/,
    )[0];
    const mineCount = S.followups.filter(
      (task) => S.user && task.routedToUserId === S.user.id,
    ).length;
    const overdueCount = S.followups.filter((task) => task.isOverdue).length;
    return shell(
      t("navHub"),
      `<div class="body hubbg"><div class="in">
      <div class="hero">
        <div class="eb">${esc(t("shiftEyebrow"))}</div>
        <h1 style="font-size:28px">${esc(t("readyHeading", { name: firstName }))}</h1>
        <div class="sr">${I("search")}<input id="hub-search" value="${esc(S.q)}" placeholder="${esc(t("searchPlaceholder"))}">${K("/")}</div>
        <div class="stats">
          ${[
            [t("openedShift"), S.recent.length, "gry"],
            [t("directoryRecords"), S.directory.length, "grn"],
            [t("routedToYou"), mineCount, "amb"],
            [t("overduesStat"), overdueCount, "red"],
          ]
            .map(
              (s) =>
                `<div><div class="mono sv">${s[1]}</div><div class="s2"><i class="dot" style="--c:var(--${s[2]});display:inline-block;margin-inline-end:6px"></i>${esc(s[0])}</div></div>`,
            )
            .join("")}
        </div>
      </div>
      <div id="rs">${renderHubResults()}</div>
    </div></div>`,
    );
  }

  function viewFollowups() {
    const filters = [
      ["all", t("filterAll")],
      ["mine", t("filterMine")],
      ["overdue", t("filterOverdue")],
      ["escalated", t("filterEscalated")],
    ];
    return shell(
      t("navFu"),
      `<div class="body"><div class="in">
      <div class="row" style="margin-bottom:14px;flex-wrap:wrap"><h1>${esc(t("navFu"))}</h1>${P(esc(t("openCount", { n: S.followups.length })), "amb")}</div>
      <div class="row" style="flex-wrap:wrap;margin-bottom:14px">
        ${filters.map(([k, label]) => `<button type="button" class="chip ${S.fuFilter === k ? "on" : ""}" data-act="set-fu-filter" data-filter="${k}">${esc(label)}</button>`).join("")}
      </div>
      <div class="q">${S.followups.length ? S.followups.map(followupCard).join("") : `<div class="c mu">${esc(t("noMatchingTasks"))}</div>`}</div>
    </div></div>`,
    );
  }

  function viewDirectory() {
    const preset = presetOf(S.boot.presetType);
    const canCsv =
      S.user && (S.user.role === "OPS_MANAGER" || S.user.role === "OWNER");
    return shell(
      t("navDir"),
      `<div class="body">
      <div class="row" style="margin-bottom:14px;flex-wrap:wrap">
        <h1>${esc(t("navDir"))}</h1>
        <span class="mu">${esc(t("customersCount", { n: S.directory.length }))}</span>
        <span style="flex:1"></span>
        ${canCsv ? B(esc(t("importCsv")), "", 'data-nav="set" data-set-tab="3"') + B(esc(t("exportCsv")), "", 'data-act="export-csv"') : ""}
      </div>
      <div class="tw rt"><table>
        <tr><th>${esc(t("thCustomer"))}</th><th>${esc(t("thCode"))}</th><th>${esc(t("thTier"))}</th><th>${esc(preset.t)}</th><th>${esc(t("thTotalValue"))}</th><th>${esc(t("thLastHandled"))}</th></tr>
        ${S.directory
          .map(
            (c) => `<tr class="lr0" data-act="open-customer" data-id="${c.id}">
          <td><div class="row" style="gap:10px">${avatarMonogram(c.fullName, c.tierLabel, 30)}<div><b>${esc(c.fullName)}</b><div class="mu" style="font-size:11px">${esc(c.companyLabel)}</div></div></div></td>
          <td class="mono s2">${esc(c.customerCode)}</td>
          <td>${P(esc(trTier(c.tierLabel)), c.tierLabel === "Enterprise" ? "ac" : "gry")}</td>
          <td class="mono">${c.recordCount}</td>
          <td>${moneyHtml(c.totalValue)}</td>
          <td class="s2">${esc(c.lastHandledBy)} · <span class="mono">${esc(fmtRel(c.lastHandledAt))}</span></td>
        </tr>`,
          )
          .join("")}
      </table></div>
    </div>`,
    );
  }

  function computePresetKpis(ledger) {
    const records = (ledger.records || []).filter((r) => !r.isVoided);
    const totalHtml = moneyHtml(ledger.activeTotal);
    const avgHtml = moneyHtml(ledger.averageValue);
    const countBy = (list) =>
      records.filter((r) => list.includes(r.status)).length;

    if (ledger.presetType === "orders") {
      return [
        String(ledger.activeCount),
        totalHtml,
        avgHtml,
        String(countBy(["Processing", "In Transit"])),
      ];
    }
    if (ledger.presetType === "subscriptions") {
      const latest = records[0];
      return [
        latest ? esc(trStatus(latest.status)) : esc(t("none")),
        latest ? moneyHtml(latest.total) : totalHtml,
        latest ? `<span class="mono">${esc(latest.displayDate)}</span>` : "—",
        totalHtml,
      ];
    }
    if (ledger.presetType === "projects") {
      return [
        String(countBy(["In Progress", "Active"])),
        totalHtml,
        avgHtml,
        records[0]
          ? `<span class="mono">${esc(records[0].displayDate)}</span>`
          : "—",
      ];
    }
    if (ledger.presetType === "services") {
      return [
        String(ledger.activeCount),
        records[0]
          ? `<span class="mono">${esc(records[0].displayDate)}</span>`
          : "—",
        String(countBy(["Scheduled", "In Progress"])),
        totalHtml,
      ];
    }
    const won = countBy(["Won"]);
    const decided = countBy(["Won", "Lost"]);
    return [
      totalHtml,
      String(won),
      `<span class="mono">${decided ? Math.round((100 * won) / decided) : 0}%</span>`,
      records[0]
        ? `<span class="mono">${esc(records[0].displayDate)}</span>`
        : "—",
    ];
  }

  function viewCustomer360() {
    if (!S.c360) return viewHub();
    const { customer: c, tasks, interactions, ledger } = S.c360;
    const preset = presetOf(ledger.presetType);
    const kpiVals = computePresetKpis(ledger);
    const role = (S.user && S.user.role) || "FRONTLINE";
    const canArchive = role === "OPS_MANAGER" || role === "OWNER";
    const canReassign =
      role === "TEAM_LEAD" || role === "OPS_MANAGER" || role === "OWNER";
    const canAddRecord = role !== "IT_ADMIN";
    const openTasks = tasks.filter((task) => task.status === "OPEN");
    const pinned = openTasks[0] || null;
    const backLabel =
      S.pv === "dir" ? t("navDir") : S.pv === "fu" ? t("navFu") : t("navHub");
    const animCls = S.c360Animate ? "ei" : "";
    S.c360Animate = false;

    const pinnedHtml = pinned
      ? `<div class="bn" style="--c:var(--amb);flex-direction:column;align-items:flex-start;border-inline-start:3px solid var(--amb)">
      <div class="eb" style="color:color-mix(in srgb,var(--amb) 70%,var(--ink))">${I("send")} ${esc(t("pinnedHandoff", { n: openTasks.length }))}</div>
      <div class="row" style="flex-wrap:wrap"><b>${esc(t("routedPrefix", { target: pinned.routedToUserName || pinned.routedToTeamName || t("teamQueueFallback") }))}</b>${taskBadge(pinned)}</div>
      <div><b>${esc(pinned.title)}</b>${pinned.handoffNote ? ` — ${esc(pinned.handoffNote)}` : ""}</div>
      <div class="mu">${esc(pinned.createdByName)} · ${P(esc(trRole(pinned.createdByRole)))}</div>
      <div class="row" style="flex-wrap:wrap">
        ${B(`${I("check")} ${esc(t("markDone"))}`, "", `data-act="complete-task" data-id="${pinned.taskId}" data-version="${pinned.version}"`)}
        ${canReassign ? B(esc(t("reassign")), "", `data-act="open-reassign" data-id="${pinned.taskId}" data-version="${pinned.version}" data-title="${esc(pinned.title)}"`) : ""}
      </div>
    </div>`
      : "";

    const extraTasksHtml =
      openTasks.length > 1
        ? `<div class="c g">
      <h3>${esc(t("otherFollowups"))}</h3>
      ${openTasks
        .slice(1)
        .map(
          (
            task,
          ) => `<div class="row" style="flex-wrap:wrap;border-top:1px solid var(--bd);padding-top:8px">
        <div style="flex:1;min-width:140px"><b>${esc(task.title)}</b><div class="mu">${esc(task.routedToUserName || task.routedToTeamName)}</div></div>
        ${B(esc(t("done")), "", `data-act="complete-task" data-id="${task.taskId}" data-version="${task.version}"`)}
      </div>`,
        )
        .join("")}
    </div>`
        : "";

    const ledgerHtml = ledger.records.length
      ? `<div class="lgt">
      <div class="lgh lgg">${preset.h.map((h, i) => `<span ${i === 4 ? 'style="text-align:end"' : ""}>${esc(h)}</span>`).join("")}</div>
      ${ledger.records
        .map((r) => {
          const isOpen = Boolean(S.expandedRecords[r.id]);
          const summary = r.items.map((x) => `${x.name} ×${x.qty}`).join(", ");
          return `<div class="lgi ${r.isVoided ? "void" : ""}">
          <div class="lgr lgg ${isOpen ? "open" : ""}" data-act="toggle-ledger" data-idx="${r.id}">
            <span class="c0"><span class="chv">${I("chev")}</span><b class="mono">${esc(r.referenceCode)}</b></span>
            <span class="c1 mono s2">${esc(r.displayDate)}</span>
            <span class="c2 s2">${esc(summary)}</span>
            <span class="c3">${r.isVoided ? PD(t("voided"), "red") : PD(trStatus(r.status), SC[r.status] || "gry")}</span>
            <span class="c4">${moneyHtml(r.total)}</span>
          </div>
          <div class="lgx" ${isOpen ? "" : "hidden"}>
            <div class="sub rv">
              <div class="ith itg">${preset.i.map((h, k) => `<span ${k > 2 ? 'style="text-align:end"' : ""}>${esc(h)}</span>`).join("")}</div>
              ${r.items
                .map(
                  (x) => `<div class="itg">
                <span class="i0">${esc(x.name)}</span>
                <span class="i1 s2">${esc(x.note || "—")}</span>
                <span class="i2 mono">${x.qty}</span>
                <span class="i3">${moneyHtml(x.unitPrice)}</span>
                <span class="i4">${moneyHtml(x.lineSubtotal)}</span>
              </div>`,
                )
                .join("")}
              <div class="itt" style="flex-wrap:wrap">
                ${!r.isVoided && canAddRecord ? `<select style="width:auto" data-record-status="${r.id}">${(S.boot.statuses || preset.st).map((st) => `<option value="${esc(st)}" ${st === r.status ? "selected" : ""}>${esc(trStatus(st))}</option>`).join("")}</select>` : ""}
                ${!r.isVoided && canArchive ? B(esc(t("voidRecord")), "dg", `data-act="open-void" data-id="${r.id}" data-ref="${esc(r.referenceCode)}"`) : ""}
                ${r.isVoided ? `<span class="mu">${esc(t("voidedBy", { name: r.voidedByName, reason: r.voidReason }))}</span>` : ""}
                <span style="flex:1"></span>
                <span class="s2">${esc(t("recordTotal"))}</span>
                <b>${moneyHtml(r.total)}</b>
              </div>
            </div>
          </div>
        </div>`;
        })
        .join("")}
    </div>`
      : `<div class="c g" style="text-align:center;padding:32px;justify-items:center">
      ${I("note")}
      <h3>${esc(t("noRecordsYet", { items: preset.t.toLowerCase() }))}</h3>
      <p class="s2">${esc(t("noRecordsDesc"))}</p>
      ${canAddRecord ? B(esc(preset.cta), "pr", 'data-act="open-modal" data-modal="rec"') : ""}
    </div>`;

    return shell(
      `${backLabel} / ${c.fullName}`,
      `<div class="pv ${animCls}">
      <div class="idb">
        <button type="button" class="btn" data-act="back-c360">${I("back")}<span class="hm">${esc(t("back"))}</span><span class="hm">${K("Esc")}</span></button>
        ${avatarMonogram(c.fullName, c.tierLabel, 48)}
        <div>
          <div class="row" style="flex-wrap:wrap;gap:10px">
            <h1 style="font-size:22px">${esc(c.fullName)}</h1>
            <span class="k">${esc(c.customerCode)}</span>
            ${P(esc(trTier(c.tierLabel)), c.tierLabel === "Enterprise" ? "ac" : "gry")}
          </div>
          <div class="s2">${esc(c.companyLabel)} · <span class="mu">${esc(t("lastHandledBy", { name: c.lastHandledBy }))} · <span class="mono">${esc(fmtRel(c.lastHandledAt))}</span></span></div>
        </div>
        <span style="flex:1"></span>
        <div class="row ia">
          ${B(esc(t("edit")), "", 'data-act="open-modal" data-modal="edit"')}
          ${B(`${I("send")} ${esc(t("handOffTask"))}`, "", 'data-act="open-modal" data-modal="handoff"')}
          ${canArchive ? B(`${I("trash")} ${esc(t("archive"))}`, "dg", `data-act="archive-customer" data-id="${c.id}"`) : ""}
        </div>
      </div>
      <div class="body"><div class="z">
        <div class="zr g">
          ${pinnedHtml}
          ${extraTasksHtml}
          <div class="c g">
            <div class="row">${P(esc(trTier(c.tierLabel)), c.tierLabel === "Enterprise" ? "ac" : "gry")}<span style="flex:1"></span>${pinned ? taskBadge(pinned) : P(esc(t("clear")), "grn")}</div>
            <div class="row s2">${I("phone")}<span class="mono" style="flex:1">${esc(c.phone || "—")}</span>${c.phone ? B(I("copy"), "", `title="Copy" data-act="copy-text" data-text="${esc(c.phone)}" data-label="${esc(t("phoneCopied"))}"`) : ""}</div>
            <div class="row s2">${I("mail")}<span style="flex:1;overflow:hidden;text-overflow:ellipsis">${esc(c.email || "—")}</span>${c.email ? B(I("copy"), "", `title="Copy" data-act="copy-text" data-text="${esc(c.email)}" data-label="${esc(t("emailCopied"))}"`) : ""}</div>
            <div class="g" style="grid-template-columns:1fr 1fr">
              ${(S.boot.customSlots || []).map((label, idx) => `<div><span class="fl">${esc(label)}</span><b class="${idx === 2 ? "mono" : ""}" style="font-weight:500">${esc((c.customSlots && c.customSlots[idx]) || "—")}</b></div>`).join("")}
            </div>
            <div class="row" style="flex-wrap:wrap">
              ${B(`${I("phone")} ${esc(t("logCall"))}`, "", 'data-act="open-modal" data-modal="call"')}
              ${B(`${I("note")} ${esc(t("addNote"))}`, "", 'data-act="open-modal" data-modal="note-add"')}
              ${B(`${I("up")} ${esc(t("escalate"))}`, "", 'data-act="open-modal" data-modal="escalate"')}
            </div>
          </div>
        </div>
        <div class="zt c g">
          <h3>${esc(t("teamActivity"))}</h3>
          <div class="tl">
            ${interactions
              .map(
                (entry, idx) => `<div>
              <div class="row" style="flex-wrap:wrap"><b>${esc(entry.authorName)}</b>${entry.authorRole ? P(esc(trRole(entry.authorRole))) : ""}${P(esc(trType(entry.type)))}</div>
              <div class="mono mu" style="font-size:12px;margin:2px 0 4px">${esc(absTime(entry.createdAt))}</div>
              <div class="s2 nt">${esc(entry.body)}</div>
              ${entry.body.length > 90 ? `<button type="button" class="lk" data-act="read-note" data-idx="${idx}">${esc(t("readFullNote"))}</button>` : ""}
            </div>`,
              )
              .join("")}
          </div>
        </div>
        <div class="zl">
          <div class="kp4">
            ${preset.k.map((label, idx) => `<div class="c"><div class="eb">${esc(label)}</div><div class="kv">${kpiVals[idx]}</div></div>`).join("")}
          </div>
          <div class="row" style="margin-bottom:12px;flex-wrap:wrap">
            <h3 style="font-size:15px">${esc(preset.t)}</h3>
            ${P(esc(t("recordsCount", { n: ledger.records.length })))}
            ${ledger.financialsMasked ? P(`${I("lock")} ${esc(t("financialsMasked"))}`) : ""}
            <span style="flex:1"></span>
            ${canAddRecord ? B(esc(preset.cta), "pr", 'data-act="open-modal" data-modal="rec"') : ""}
          </div>
          ${ledgerHtml}
        </div>
      </div></div>
    </div>`,
    );
  }

  function viewTeam() {
    const data = S.teamOverview || {
      kpis: {
        openFollowUps: 0,
        overdueTasks: 0,
        activeEscalations: 0,
        interactionsToday: 0,
      },
      employees: [],
    };
    const k = data.kpis;
    return shell(
      t("navTeam"),
      `<div class="body">
      <div class="kp">
        ${[
          [t("kpiOpenFollowups"), k.openFollowUps, "gry"],
          [t("kpiOverdueTasks"), k.overdueTasks, "red"],
          [t("kpiActiveEsc"), k.activeEscalations, "amb"],
          [t("kpiInteractionsToday"), k.interactionsToday, "grn"],
        ]
          .map(
            (x) =>
              `<div class="c"><div class="eb">${esc(x[0])}</div><div class="mono" style="font-size:30px;font-weight:500;margin:6px 0">${x[1]}</div>${P(esc(data.scopedToTeam ? t("yourTeam") : t("companyWide")), x[2])}</div>`,
          )
          .join("")}
      </div>
      <div class="c g">
        <h3>${esc(t("employeeWorkload"))}</h3>
        ${data.employees
          .map((w) => {
            const okPct = Math.min(
              100,
              Math.max(0, (w.activeTasks - w.overdueTasks) * 10),
            );
            const badPct = Math.min(100 - okPct, w.overdueTasks * 10);
            return `<div class="row" style="flex-wrap:wrap">
            <div class="av">${esc(initials(w.fullName))}</div>
            <div style="width:130px"><b>${esc(w.fullName)}</b><div class="mu">${esc(trRole(w.role))}</div></div>
            <div style="flex:1;min-width:140px"><div class="bar"><i style="width:${okPct}%"></i><i style="width:${badPct}%;background:var(--red)"></i></div></div>
            <span class="s2" style="font-size:12px">${esc(t("workloadStats", { active: w.activeTasks, overdue: w.overdueTasks, interactions: w.interactionsToday }))}</span>
          </div>`;
          })
          .join("")}
      </div>
    </div>`,
    );
  }

  function viewUsers() {
    const now = Math.floor(Date.now() / 1000);
    return shell(
      t("navUsers"),
      `<div class="body">
      <div class="row" style="margin-bottom:14px;flex-wrap:wrap">
        <h1>${esc(t("navUsers"))}</h1>
        <span style="flex:1"></span>
        ${B(`${I("plus")} ${esc(t("addEmployee"))}`, "pr", 'data-act="open-modal" data-modal="add-user"')}
      </div>
      <div class="tw rt"><table>
        <tr><th>${esc(t("thFullName"))}</th><th>${esc(t("thUsername"))}</th><th>${esc(t("thTeam"))}</th><th>${esc(t("thClearance"))}</th><th>${esc(t("thState"))}</th><th>${esc(t("thActions"))}</th></tr>
        ${S.users
          .map((u) => {
            const stateKey = !u.isActive
              ? "stateDisabled"
              : u.lockedUntil > now
                ? "stateLocked"
                : "stateActive";
            const stateColor =
              stateKey === "stateActive"
                ? "grn"
                : stateKey === "stateLocked"
                  ? "amb"
                  : "gry";
            return `<tr>
            <td><div class="row"><div class="av">${esc(initials(u.fullName))}</div><b>${esc(u.fullName)}</b></div></td>
            <td class="mono s2">${esc(u.username)}</td>
            <td class="s2">${esc(u.teamName || "—")}</td>
            <td>${P(esc(trRole(u.role)), RL[u.role][1])}</td>
            <td>${P(esc(t(stateKey)), stateColor)}</td>
            <td data-actions="1"><div class="row">
              ${B(esc(t("editRole")), "", `data-act="open-edit-user" data-id="${u.id}"`)}
              ${B(esc(t("resetCreds")), "", `data-act="open-reset-user" data-id="${u.id}"`)}
              ${u.isActive ? B(esc(t("deactivate")), "dg", `data-act="open-deactivate" data-id="${u.id}"`) : ""}
            </div></td>
          </tr>`;
          })
          .join("")}
      </table></div>
    </div>`,
    );
  }

  function viewAudit() {
    const events = [
      "LOGIN_SUCCESS",
      "LOGIN_FAILED",
      "LOGIN_LOCKOUT",
      "CLEARANCE_DENIED",
      "CUSTOMER_CREATED",
      "BUSINESS_RECORD_CREATED",
      "BUSINESS_RECORD_VOIDED",
      "TASK_HANDOFF",
      "TASK_COMPLETED",
      "ACCOUNT_DELETED",
      "ACCOUNT_RESTORED",
      "CSV_IMPORT",
      "CSV_EXPORT",
      "USER_UPDATED",
      "CURRENCY_CHANGED",
      "BRANDING_UPDATED",
    ];
    return shell(
      t("navAudit"),
      `<div class="body">
      <div class="row" style="margin-bottom:12px;flex-wrap:wrap">
        <h1>${esc(t("auditTitle"))}</h1>
        <span style="flex:1"></span>
        ${P(`${I("lock")} ${esc(t("auditImmutable"))}`)}
      </div>
      <div class="row" style="margin-bottom:12px;flex-wrap:wrap">
        <input id="audit-query" style="flex:2;min-width:180px" value="${esc(S.auditQuery)}" placeholder="${esc(t("auditSearchPh"))}">
        <select id="audit-action" style="flex:1;min-width:150px">
          <option value="">${esc(t("allEvents"))}</option>
          ${events.map((ev) => `<option value="${ev}" ${S.auditAction === ev ? "selected" : ""}>${ev}</option>`).join("")}
        </select>
      </div>
      <div class="tw rt aw"><table>
        <tr><th>${esc(t("thTimestamp"))}</th><th>${esc(t("thActor"))}</th><th>${esc(t("thAction"))}</th><th>${esc(t("thTarget"))}</th><th>${esc(t("thWorkstation"))}</th><th>${esc(t("thDetails"))}</th></tr>
        ${S.auditLogs
          .map(
            (r) => `<tr>
          <td class="mono s2">${esc(absTime(r.timestamp))}</td>
          <td><span><b>${esc(r.actorName)}</b><div class="mu" style="font-size:12px">${esc(trRole(r.actorRole))}</div></span></td>
          <td>${P(esc(r.action), r.action.includes("DENIED") || r.action.includes("LOCKOUT") ? "red" : "gry")}</td>
          <td class="mono">${esc(r.targetId || r.targetType)}</td>
          <td class="mono s2">${esc(r.workstationIp)}</td>
          <td class="s2">${esc(r.details)}</td>
        </tr>`,
          )
          .join("")}
      </table></div>
    </div>`,
    );
  }

  function viewSettings() {
    const role = (S.user && S.user.role) || "FRONTLINE";
    const tabs = [
      [t("tabBranding"), "IT_ADMIN OWNER", 0],
      [t("tabWorkflow"), "IT_ADMIN OWNER", 1],
      [t("tabNetwork"), "IT_ADMIN OWNER", 2],
      [t("tabCsv"), "OPS_MANAGER OWNER", 3],
      [t("tabTrash"), "OPS_MANAGER OWNER", 4],
      [t("tabBackups"), "IT_ADMIN OWNER", 5],
    ].filter((tab) => tab[1].includes(role));

    if (!tabs.some((tab) => tab[2] === S.setTab)) {
      S.setTab = tabs[0] ? tabs[0][2] : 0;
    }

    const bd = S.brandDraft;
    const cd = S.cfgDraft;
    const isOwner = role === "OWNER";

    const panes = {
      0: `<div class="c g">
          <h3>${esc(t("companyIdentity"))}</h3>
          <div><span class="fl">${esc(t("companyName"))}</span><input id="brand-name" value="${esc(bd.companyName)}"></div>
          <input type="file" id="logo-file" accept="image/png,image/svg+xml,image/jpeg,image/webp" hidden>
          <div class="row" style="gap:14px;flex-wrap:wrap">
            ${companyMark(64, bd.removeLogo ? "" : bd.logoPreview, bd.companyName)}
            <div class="g" style="gap:8px;flex:1;min-width:200px">
              <div class="row" style="flex-wrap:wrap">
                ${B(`${I("up")} ${esc(t("uploadLogo"))}`, "", 'data-act="pick-logo"')}
                ${bd.logoPreview && !bd.removeLogo ? B(esc(t("removeLogo")), "dg", 'data-act="remove-logo"') : ""}
              </div>
              <div class="mu">${esc(t("logoHint"))}</div>
            </div>
          </div>
        </div>
        <div class="c g"><h3>${esc(t("brandAccent"))}</h3>${swatchGrid(bd.brandAccentKey, "brand-accent")}</div>
        ${brandPreview(bd.companyName, bd.removeLogo ? "" : bd.logoPreview)}
        <div class="row" style="justify-content:flex-end;flex-wrap:wrap">
          ${B(esc(t("resetBranding")), "", 'data-act="brand-reset"')}
          ${B(esc(t("saveBranding")), "pr", 'data-act="brand-save"')}
        </div>`,
      1: `<div class="c g">
          <h3>${esc(t("businessPreset"))}</h3>
          <div class="opts">${Object.keys(PS)
            .map(
              (k) =>
                `<button type="button" class="opt ${cd.presetType === k ? "on" : ""}" data-act="cfg-preset" data-preset="${k}">${esc(presetOf(k).n)}</button>`,
            )
            .join("")}</div>
        </div>
        <div class="c g">
          <h3>${esc(t("workspaceCurrency"))}</h3>
          <div class="opts">${Object.keys(CUR)
            .map(
              (k) =>
                `<button type="button" class="opt ${cd.currencyCode === k ? "on" : ""}" data-act="cfg-currency" data-currency="${k}"><span><b>${k}</b> <span class="mono mu">${esc(CUR[k][0])}</span></span><span class="mu" style="font-weight:400">${esc(trCurName(k))}</span></button>`,
            )
            .join("")}</div>
          <div class="s2">${esc(t("previewPrefix"))} <span class="mono">${esc(fmtPlain(12450, cd.currencyCode))}</span></div>
        </div>
        <div class="c g">
          <h3>${esc(t("customerAttrs"))} <span class="mu">${esc(t("upTo4"))}</span></h3>
          <div class="g2">${[0, 1, 2, 3].map((i) => `<input data-cfg-slot="${i}" value="${esc(cd.customSlots[i] || "")}">`).join("")}</div>
          ${isOwner ? `<div class="row"><button type="button" class="tg ${cd.maskFinancialsForIt ? "on" : ""}" data-act="cfg-mask"></button>${esc(t("maskItToggle"))}</div>` : ""}
        </div>
        <div class="c row" style="flex-wrap:wrap">
          <b>${esc(t("idleAutoLock"))}</b>
          <span class="seg" style="margin-inline-start:auto">
            ${[
              [300, "5m"],
              [900, "15m"],
              [1800, "30m"],
            ]
              .map(
                ([sec, lbl]) =>
                  `<button type="button" class="${Number(cd.idleTimeoutSec) === sec ? "on" : ""}" data-act="cfg-idle" data-sec="${sec}">${lbl}</button>`,
              )
              .join("")}
          </span>
        </div>
        <div class="row" style="justify-content:flex-end">${B(esc(t("saveWorkflow")), "pr", 'data-act="cfg-save"')}</div>`,
      2: `<div class="c g">
          <div class="g2">
            <div><span class="fl">${esc(t("hostMachine"))}</span><input value="${esc((S.hostNet && S.hostNet.hostMachine) || "")}" readonly></div>
            <div><span class="fl">${esc(t("lanIp"))}</span><input class="mono" value="${esc((S.hostNet && S.hostNet.lanIp) || S.boot.hostIp)}" readonly></div>
            <div><span class="fl">${esc(t("port"))}</span><input class="mono" value="${esc((S.hostNet && S.hostNet.port) || S.boot.port)}" readonly></div>
          </div>
          <div>
            <span class="fl">${esc(t("officePairingKey"))}</span>
            <div class="row">
              <input class="mono" readonly value="${esc(S.pairingRevealed && S.hostNet ? S.hostNet.pairingKey : "••••••••••••••••••••••••••••••••")}">
              ${B(esc(S.pairingRevealed ? t("hide") : t("reveal")), "", 'data-act="toggle-pairing-reveal"')}
              ${S.hostNet ? B(I("copy"), "", `data-act="copy-text" data-text="${esc(S.hostNet.pairingKey)}" data-label="${esc(t("pairingKeyCopied"))}"`) : ""}
            </div>
          </div>
        </div>`,
      3: `<div class="c g">
          <div class="row"><h3>${esc(t("importCustomers"))}</h3><span class="mu" style="margin-inline-start:auto">${esc(t("stepOf3", { n: S.csv.step }))}</span></div>
          <div class="bar"><i style="width:${S.csv.step * 33.4}%"></i></div>
          ${S.csv.step === 1 ? `<div><span class="fl">${esc(t("csvFile"))}</span><input type="file" id="csv-file" accept=".csv,text/csv"></div>` : ""}
          ${
            S.csv.step === 2
              ? `<div class="g">${[
                  ["fullName", t("fullName")],
                  ["companyLabel", t("company")],
                  ["phone", t("phone")],
                  ["email", t("email")],
                  [
                    "slot0",
                    S.boot.customSlots[0] || t("slotFallback", { n: 1 }),
                  ],
                  [
                    "slot1",
                    S.boot.customSlots[1] || t("slotFallback", { n: 2 }),
                  ],
                  [
                    "slot2",
                    S.boot.customSlots[2] || t("slotFallback", { n: 3 }),
                  ],
                  [
                    "slot3",
                    S.boot.customSlots[3] || t("slotFallback", { n: 4 }),
                  ],
                ]
                  .map(
                    ([key, label]) => `<div class="row">
            <span class="s2" style="flex:1">${esc(label)}</span>${isAr() ? "←" : "→"}
            <select style="flex:1" data-csv-map="${key}">
              <option value="-1">${esc(t("skipCol"))}</option>
              ${S.csv.headers.map((h, idx) => `<option value="${idx}" ${S.csv.map[key] === idx ? "selected" : ""}>${esc(h)}</option>`).join("")}
            </select>
          </div>`,
                  )
                  .join("")}</div>`
              : ""
          }
          ${S.csv.step === 3 && S.csv.result ? `<div class="row">${P(esc(t("importedCount", { n: S.csv.result.imported })), "grn")}${P(esc(t("duplicatesSkipped", { n: S.csv.result.skippedDuplicates })), "amb")}</div>` : ""}
          <div class="row" style="justify-content:flex-end">
            ${S.csv.step === 2 ? B(esc(t("back")), "", 'data-act="csv-back"') : ""}
            ${S.csv.step < 3 ? B(esc(S.csv.step === 1 ? t("continueBtn") : t("importCsv")), "pr", 'data-act="csv-next"') : B(esc(t("importAnother")), "", 'data-act="csv-back"')}
          </div>
        </div>
        <div class="c row">
          <div><h3>${esc(t("exportHeading"))}</h3><div class="mu">${esc(t("exportCurrencyNote", { code: S.boot.currencyCode }))}</div></div>
          <span style="flex:1"></span>
          ${B(esc(t("exportCsv")), "", 'data-act="export-csv"')}
        </div>`,
      4: `<div class="tw rt"><table>
          <tr><th>${esc(t("thCustomer"))}</th><th>${esc(t("thDeleted"))}</th><th>${esc(t("thBy"))}</th><th>${esc(t("thPurgesIn"))}</th><th></th></tr>
          ${S.deletedCustomers
            .map(
              (r) => `<tr>
            <td><b>${esc(r.fullName)}</b><div class="mono mu" style="font-size:11px">${esc(r.customerCode)}</div></td>
            <td class="mono s2">${esc(absTime(r.deletedAt))}</td>
            <td>${esc(r.deletedByName)}</td>
            <td>${P(esc(t("daysCount", { n: r.daysUntilPurge })), r.daysUntilPurge < 10 ? "amb" : "gry")}</td>
            <td data-actions="1">${B(`${I("check")} ${esc(t("restoreRecord"))}`, "", `data-act="restore-customer" data-id="${r.id}"`)}</td>
          </tr>`,
            )
            .join("")}
        </table></div>`,
      5: `<div class="g2">
          <div class="c g">
            <h3>${esc(t("createBackupTitle"))}</h3>
            <p class="s2">${esc(t("createBackupDesc"))}</p>
            ${B(esc(t("createBackupBtn")), "pr", 'data-act="backup-create"')}
          </div>
          <form class="c g" data-form="restore-backup">
            <h3>${esc(t("restoreBackupTitle"))}</h3>
            <input name="backupPath" class="mono" placeholder="${esc(t("backupPathPh"))}" required>
            <input name="recoveryKey" class="mono" placeholder="${esc(t("recoveryKeyPh"))}" required>
            <button type="submit" class="btn">${esc(t("restoreWorkspaceBtn"))}</button>
          </form>
        </div>`,
    };

    return shell(
      t("navSet"),
      `<div class="body">
      <h1 style="margin-bottom:14px">${esc(t("settingsTitle"))}</h1>
      <div class="tabs" role="tablist">
        ${tabs.map((tab) => `<button type="button" role="tab" class="tb ${S.setTab === tab[2] ? "on" : ""}" data-act="set-tab" data-tab="${tab[2]}">${esc(tab[0])}</button>`).join("")}
      </div>
      <div class="g" style="max-width:860px">${panes[S.setTab] || ""}</div>
    </div>`,
    );
  }

  function viewOnboarding() {
    const ob = S.ob;
    const modes = [
      ["HOST", t("obModeHost"), t("obModeHostDesc")],
      ["WORKSTATION", t("obModeWs"), t("obModeWsDesc")],
      ["STANDALONE", t("obModeSa"), t("obModeSaDesc")],
    ];
    const steps = [
      t("obStepDeployment"),
      t("obStepBranding"),
      t("obStepWorkflow"),
    ]
      .map(
        (label, i) =>
          `<div class="stp ${i + 1 <= ob.step ? "on" : ""}"><i>${i + 1 < ob.step ? I("check") : i + 1}</i><span class="hm">${esc(label)}</span></div>`,
      )
      .join("<hr>");

    let body = "";
    if (ob.step === 1) {
      body = `<div><div class="eb" style="margin-bottom:6px">${esc(t("stepOf3", { n: 1 }))} · ${esc(t("obStepDeployment"))}</div><h1>${esc(t("obTitle1"))}</h1><p class="s2">${esc(t("obSub1"))}</p></div>
        <div class="g">${modes
          .map(
            ([
              code,
              title,
              desc,
            ]) => `<div class="rad ${ob.mode === code ? "on" : ""}" data-act="ob-mode" data-mode="${code}">
          <i class="ro"></i><div><b>${esc(title)}</b><div class="s2">${esc(desc)}</div></div>
        </div>`,
          )
          .join("")}</div>
        ${
          ob.mode === "WORKSTATION"
            ? `<div class="g">
          <div class="row"><input id="ob-host-ip" class="mono" value="${esc(ob.hostIp)}" placeholder="${esc(t("obHostIpPh"))}"><input id="ob-port" class="mono" style="width:100px" value="${esc(ob.port)}" placeholder="8443"></div>
          <input id="ob-pairing" class="mono" value="${esc(ob.pairingKey)}" placeholder="${esc(t("officePairingKey"))}">
        </div>`
            : ""
        }`;
    } else if (ob.step === 2) {
      body = `<div><div class="eb" style="margin-bottom:6px">${esc(t("stepOf3", { n: 2 }))} · ${esc(t("obStepBranding"))}</div><h1>${esc(t("obTitle2"))}</h1><p class="s2">${esc(t("obSub2"))}</p></div>
        <div class="c g">
          <b>${esc(t("wsIdentity"))}</b>
          <div class="g2">
            <div><span class="fl">${esc(t("companyName"))}</span><input id="ob-company" value="${esc(ob.companyName)}"></div>
            <div><span class="fl">${esc(t("primaryCurrency"))}</span><select id="ob-currency">${Object.keys(
              CUR,
            )
              .map(
                (k) =>
                  `<option value="${k}" ${ob.currencyCode === k ? "selected" : ""}>${k} — ${esc(trCurName(k))}</option>`,
              )
              .join("")}</select></div>
          </div>
          <input type="file" id="logo-file" accept="image/png,image/svg+xml,image/jpeg,image/webp" hidden>
          <div class="drop" data-act="pick-logo" style="cursor:pointer">
            ${ob.logoPreview ? companyMark(56, ob.logoPreview, ob.companyName) : I("note")}
            <b>${esc(ob.logoPreview ? t("logoAdded") : t("logoUpload"))}</b>
            <span>${esc(t("logoMax"))}</span>
          </div>
          <div><span class="fl">${esc(t("brandAccent"))}</span>${swatchGrid(ob.brandAccentKey, "ob-accent")}</div>
          ${brandPreview(ob.companyName, ob.logoPreview)}
        </div>
        <div class="c g">
          <b>${esc(t("ownerCreds"))}</b>
          <div class="g2">
            <div><span class="fl">${esc(t("ownerFullName"))}</span><input id="ob-owner-name" value="${esc(ob.ownerFullName)}"></div>
            <div><span class="fl">${esc(t("thUsername"))}</span><input id="ob-owner-user" value="${esc(ob.ownerUsername)}"></div>
            <div><span class="fl">${esc(t("password"))}</span><input id="ob-owner-pass" type="password" value="${esc(ob.ownerPassword)}"></div>
            <div><span class="fl">${esc(t("quickPinLabel"))}</span><input id="ob-owner-pin" class="mono" inputmode="numeric" maxlength="6" value="${esc(ob.ownerPin)}"></div>
          </div>
        </div>`;
    } else {
      body = `<div><div class="eb" style="margin-bottom:6px">${esc(t("stepOf3", { n: 3 }))} · ${esc(t("obStepWorkflow"))}</div><h1>${esc(t("obTitle3"))}</h1><p class="s2">${esc(t("obSub3"))}</p></div>
        <div class="g">${Object.keys(PS)
          .map((k) => {
            const p = presetOf(k);
            return `<div class="rad ${ob.presetType === k ? "on" : ""}" data-act="ob-preset" data-preset="${k}">
            <i class="ro"></i><div><b>${esc(p.n)}</b><div class="s2">${esc(p.k.join(" · "))}</div></div>
          </div>`;
          })
          .join("")}</div>
        <div class="c g">
          <b>${esc(t("customerAttrs"))} <span class="mu" style="font-weight:400">${esc(t("upTo4"))}</span></b>
          <div class="g2">${[0, 1, 2, 3].map((i) => `<input data-ob-slot="${i}" value="${esc(ob.customSlots[i] || "")}">`).join("")}</div>
        </div>
        <div class="c row">
          <div><b>${esc(t("obSampleTitle"))}</b><div class="s2">${esc(t("obSampleDesc"))}</div></div>
          <button type="button" class="tg ${ob.loadSampleData ? "on" : ""}" style="margin-inline-start:auto" data-act="ob-sample"></button>
        </div>`;
    }

    const nextLabel =
      ob.step === 1 && ob.mode === "WORKSTATION"
        ? t("connectWorkstation")
        : ob.step < 3
          ? t("continueBtn")
          : t("launchNexus");

    return `<div class="page"><div class="c g" style="width:580px;max-width:92%;padding:24px;gap:20px">
      <div class="row"><span class="lg">${MK}</span><b style="font-size:15px">${esc(t("welcomeNexus"))}</b><span style="flex:1"></span>${langBtn()}</div>
      <div class="row">${steps}</div>
      ${body}
      <div class="row" style="justify-content:flex-end">
        ${ob.step > 1 ? B(esc(t("back")), "", 'data-act="ob-back"') : ""}
        ${B(esc(nextLabel), "pr", 'data-act="ob-next"')}
      </div>
    </div></div>`;
  }

  function viewLogin() {
    const dots = [0, 1, 2, 3, 4, 5]
      .map((i) => `<i class="${i < S.pinDigits.length ? "on" : ""}"></i>`)
      .join("");
    const hostPill =
      S.boot.nodeMode === "STANDALONE"
        ? esc(t("standaloneLocal"))
        : `${esc(t("connectedPrefix"))} <span class="mono">${esc(S.boot.hostIp)}:${S.boot.port}</span>`;

    return `<div class="page"><div class="c au">
      <div class="row" style="gap:14px">
        ${companyMark(44)}
        <div style="flex:1;min-width:0">
          <div class="row" style="flex-wrap:wrap"><b style="font-size:17px">${esc(S.boot.companyName)}</b>${P(esc(S.boot.currencyCode), "ac")}</div>
          <div class="mu">${esc(
            S.loginReason === "idle"
              ? t("lockedIdle")
              : S.loginReason === "expired"
                ? t("sessionExpired")
                : t("signInWorkspace"),
          )}</div>
        </div>
        ${langBtn()}
      </div>
      ${S.loginError ? `<div class="bn" style="--c:var(--red)">${I("lock")}<span>${esc(S.loginError)}</span></div>` : ""}
      <div class="seg">
        <button type="button" style="flex:1;justify-content:center" class="${S.loginTab === "pw" ? "on" : ""}" data-act="login-tab" data-tab="pw">${esc(t("passwordLogin"))}</button>
        <button type="button" style="flex:1;justify-content:center" class="${S.loginTab === "pin" ? "on" : ""}" data-act="login-tab" data-tab="pin">${esc(t("quickShiftPin"))}</button>
      </div>
      ${
        S.loginTab === "pw"
          ? `<form class="g" data-form="login-pw">
            <div><span class="fl">${esc(t("thUsername"))}</span><input name="username" autocomplete="username" required></div>
            <div><span class="fl">${esc(t("password"))}</span><input name="password" type="password" autocomplete="current-password" required></div>
            <button type="submit" class="btn pr">${esc(t("signIn"))} ${K("↵")}</button>
          </form>`
          : `<div class="g">
            <div><span class="fl">${esc(t("thUsername"))}</span><input id="pin-username" value="${esc(S.pinUser)}" autocomplete="username"></div>
            <div class="dots">${dots}</div>
            <div class="pad">${[
              "1",
              "2",
              "3",
              "4",
              "5",
              "6",
              "7",
              "8",
              "9",
              "clear",
              "0",
              "back",
            ]
              .map((k) => {
                const lbl = k === "clear" ? "C" : k === "back" ? "⌫" : k;
                return `<button type="button" class="btn" data-act="pin-key" data-key="${k}">${lbl}</button>`;
              })
              .join("")}</div>
            ${B(esc(t("unlockWithPin")), "pr", 'data-act="pin-submit"')}
          </div>`
      }
      <div style="display:grid;gap:8px;justify-items:center">${P(hostPill, "grn")}</div>
      <div class="row" style="justify-content:center;gap:6px;color:var(--mut);font-size:12px">
        <i class="lg nxm" style="width:16px;height:16px;border-radius:5px">${MK}</i>${esc(t("poweredByNexus"))}
      </div>
    </div></div>`;
  }

  function renderModal() {
    if (!S.modal) return "";

    if (S.modal === "recovery") {
      return `<div class="ov"><div class="c md">
        <h3 style="font-size:16px">${esc(t("saveRecoveryTitle"))}</h3>
        <p class="s2">${esc(t("saveRecoveryDesc"))}</p>
        <div class="row" style="flex-wrap:wrap">
          <code class="rk">${esc(S.ob.recoveryKey)}</code>
          ${B(`${I("copy")} ${esc(t("copyKey"))}`, "", `data-act="copy-text" data-text="${esc(S.ob.recoveryKey)}" data-label="${esc(t("recoveryCopied"))}"`)}
        </div>
        ${
          S.ob.mode === "HOST" && S.ob.issuedPairingKey
            ? `<div>
          <span class="fl">${esc(t("officePairingKeyWs"))}</span>
          <div class="row"><input class="mono" readonly value="${esc(S.ob.issuedPairingKey)}">${B(I("copy"), "", `data-act="copy-text" data-text="${esc(S.ob.issuedPairingKey)}" data-label="${esc(t("pairingKeyCopied"))}"`)}</div>
        </div>`
            : ""
        }
        <label class="row"><input id="recovery-ack" type="checkbox" style="width:auto;height:auto" ${S.ob.recoveryConfirmed ? "checked" : ""}> ${esc(t("recoveryAck"))}</label>
        <div class="row" style="justify-content:flex-end">${B(esc(t("continueToSignIn")), "pr", `id="recovery-go" ${S.ob.recoveryConfirmed ? "" : "disabled"} data-act="close-modal"`)}</div>
      </div></div>`;
    }

    if (S.modal === "new") {
      const dup = S.dupWarning;
      return `<div class="ov"><form class="c md" data-form="new-customer">
        <div class="row"><h3 style="font-size:16px">${esc(t("newCustomer"))}</h3><span style="flex:1"></span>${K("Esc")}</div>
        <div class="g2">
          <div><span class="fl">${esc(t("fullName"))}</span><input name="fullName" required></div>
          <div><span class="fl">${esc(t("company"))}</span><input name="companyLabel"></div>
          <div><span class="fl">${esc(t("phone"))}</span><input name="phone" class="mono"></div>
          <div><span class="fl">${esc(t("email"))}</span><input name="email"></div>
          <div><span class="fl">${esc(t("tier"))}</span><select name="tierLabel">${["Standard", "Growth", "Enterprise"].map((tier) => `<option value="${tier}">${esc(trTier(tier))}</option>`).join("")}</select></div>
        </div>
        <div class="g2">${[0, 1, 2, 3].map((i) => `<div><span class="fl">${esc(S.boot.customSlots[i] || t("slotFallback", { n: i + 1 }))}</span><input name="slot${i}"></div>`).join("")}</div>
        ${
          dup
            ? `<div class="bn" style="--c:var(--amb);flex-direction:column;align-items:flex-start">
          <b>${esc(t("possibleDup", { name: dup.fullName }))} <span class="mono">${esc(dup.customerCode)}</span></b>
          <div class="row">${B(esc(t("openExisting")), "pr", `data-act="open-customer" data-id="${dup.id}"`)}${B(esc(t("createAnyway")), "", 'data-act="create-duplicate-anyway"')}</div>
        </div>`
            : ""
        }
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("createCustomer"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "edit" && S.c360) {
      const c = S.c360.customer;
      return `<div class="ov"><form class="c md" data-form="edit-customer">
        <div class="row"><h3 style="font-size:16px">${esc(t("editCustomer"))}</h3><span style="flex:1"></span>${K("Esc")}</div>
        <div class="g2">
          <div><span class="fl">${esc(t("fullName"))}</span><input name="fullName" value="${esc(c.fullName)}" required></div>
          <div><span class="fl">${esc(t("company"))}</span><input name="companyLabel" value="${esc(c.companyLabel)}"></div>
          <div><span class="fl">${esc(t("phone"))}</span><input name="phone" class="mono" value="${esc(c.phone)}"></div>
          <div><span class="fl">${esc(t("email"))}</span><input name="email" value="${esc(c.email)}"></div>
          <div><span class="fl">${esc(t("tier"))}</span><select name="tierLabel">${["Standard", "Growth", "Enterprise"].map((tier) => `<option value="${tier}" ${c.tierLabel === tier ? "selected" : ""}>${esc(trTier(tier))}</option>`).join("")}</select></div>
        </div>
        <div class="g2">${[0, 1, 2, 3].map((i) => `<div><span class="fl">${esc(S.boot.customSlots[i] || t("slotFallback", { n: i + 1 }))}</span><input name="slot${i}" value="${esc((c.customSlots && c.customSlots[i]) || "")}"></div>`).join("")}</div>
        ${
          S.conflictDraft
            ? `<div class="bn" style="--c:var(--red);flex-direction:column;align-items:flex-start">
          <b>${esc(t("conflictBanner"))}</b>
          <div class="row">${B(esc(t("reloadLatest")), "pr", 'data-act="reload-customer"')}${B(esc(t("copyMyEdits")), "", 'data-act="copy-conflict-edits"')}</div>
        </div>`
            : ""
        }
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("saveChanges"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "rec") {
      const preset = presetOf(S.boot.presetType);
      const total = S.recLines.reduce(
        (acc, x) => acc + (Number(x.qty) || 0) * (Number(x.unitPrice) || 0),
        0,
      );
      return `<div class="ov"><form class="c md" style="width:680px" data-form="new-record">
        <div class="row"><h3 style="font-size:16px">${esc(preset.cta.slice(2))}</h3><span style="flex:1"></span>${K("Esc")}</div>
        <div class="g2">
          <div><span class="fl">${esc(t("reference"))}</span><input name="referenceCode" class="mono" value="${esc(preset.rf)}" required></div>
          <div><span class="fl">${esc(t("date"))}</span><input name="displayDate" class="mono" value="${esc(todayDisplayDate())}" required></div>
          <div><span class="fl">${esc(t("status"))}</span><select name="status">${(S.boot.statuses || preset.st).map((st) => `<option value="${esc(st)}">${esc(trStatus(st))}</option>`).join("")}</select></div>
        </div>
        <div class="g" style="gap:8px">
          <div class="lh"><span>${esc(preset.i[0])}</span><span>${esc(preset.i[1])}</span><span>${esc(preset.i[2])}</span><span>${esc(preset.i[3])}</span><span style="text-align:end">${esc(preset.i[4])}</span></div>
          ${S.recLines
            .map(
              (ln, idx) => `<div class="lr" data-line="${idx}">
            <input data-lf="name" placeholder="${esc(t("itemPh"))}" value="${esc(ln.name)}" required>
            <input data-lf="note" placeholder="${esc(t("notePh"))}" value="${esc(ln.note)}">
            <input data-lf="qty" class="mono" type="number" step="any" min="0" value="${esc(ln.qty)}">
            <input data-lf="unitPrice" class="mono" type="number" step="any" min="0" value="${esc(ln.unitPrice)}">
            <div class="row" style="justify-content:flex-end"><b class="mono ls">${esc(fmtPlain((Number(ln.qty) || 0) * (Number(ln.unitPrice) || 0)))}</b>${S.recLines.length > 1 ? B("×", "", `data-act="remove-line" data-idx="${idx}"`) : ""}</div>
          </div>`,
            )
            .join("")}
        </div>
        <div>${B(`${I("plus")} ${esc(t("addLine"))}`, "", 'data-act="add-line"')}</div>
        <div class="row" style="justify-content:flex-end;font-size:15px"><span class="s2">${esc(t("total"))}</span><b id="rec-total" class="mono">${esc(fmtPlain(total))}</b></div>
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("saveRecord"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "void" && S.modalData) {
      return `<div class="ov"><form class="c md" data-form="void-record">
        <h3 style="font-size:16px">${esc(t("voidTitle", { ref: S.modalData.ref }))}</h3>
        <p class="s2">${esc(t("voidDesc"))}</p>
        <div><span class="fl">${esc(t("reason"))}</span><input name="reason" required></div>
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("voidRecord"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "handoff" || S.modal === "escalate") {
      const activeUsers = S.users.filter((u) => u.isActive);
      const teams = [];
      const seen = new Set();
      activeUsers.forEach((u) => {
        if (u.teamId && !seen.has(u.teamId)) {
          seen.add(u.teamId);
          teams.push([u.teamId, u.teamName || `Team ${u.teamId}`]);
        }
      });
      return `<div class="ov"><form class="c md" data-form="handoff-task">
        <h3 style="font-size:16px">${esc(S.modal === "escalate" ? t("escalateTitle") : t("handoffTitle"))}</h3>
        <div><span class="fl">${esc(t("taskTitle"))}</span><input name="title" required></div>
        <div><span class="fl">${esc(t("pinnedNote"))}</span><textarea name="handoffNote"></textarea></div>
        <div class="g2">
          <div><span class="fl">${esc(t("routeToEmployee"))}</span><select name="routedToUserId"><option value="0">${esc(t("teamQueueOpt"))}</option>${activeUsers.map((u) => `<option value="${u.id}">${esc(u.fullName)} · ${esc(trRole(u.role))}</option>`).join("")}</select></div>
          <div><span class="fl">${esc(t("routeToTeam"))}</span><select name="routedToTeamId"><option value="0">${esc(t("noneOpt"))}</option>${teams.map(([id, name]) => `<option value="${id}">${esc(name)}</option>`).join("")}</select></div>
        </div>
        <div><span class="fl">${esc(t("dueDateOpt"))}</span><input name="dueDate" type="date"></div>
        <label class="row"><input name="isEscalated" type="checkbox" style="width:auto;height:auto" ${S.modal === "escalate" ? "checked" : ""}> ${esc(t("markAsEscalation"))}</label>
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("routeTask"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "reassign" && S.modalData) {
      const activeUsers = S.users.filter((u) => u.isActive);
      return `<div class="ov"><form class="c md" data-form="reassign-task">
        <h3 style="font-size:16px">${esc(t("reassignTask"))}</h3>
        <p class="s2">${esc(S.modalData.title)}</p>
        <div><span class="fl">${esc(t("recipient"))}</span><select name="routedToUserId">${activeUsers.map((u) => `<option value="${u.id}">${esc(u.fullName)} · ${esc(trRole(u.role))}</option>`).join("")}</select></div>
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("reassign"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "call" || S.modal === "note-add") {
      const isCall = S.modal === "call";
      return `<div class="ov"><form class="c md" data-form="log-interaction">
        <h3 style="font-size:16px">${esc(isCall ? t("logCall") : t("addNote"))}</h3>
        <input type="hidden" name="type" value="${isCall ? "CALL" : "NOTE"}">
        <div><span class="fl">${esc(t("details"))}</span><textarea name="body" required></textarea></div>
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("saveActivity"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "note-read" && S.modalData && S.c360) {
      const entry = S.modalData;
      return `<div class="ov"><div class="c md" style="width:560px">
        <div class="row" style="gap:12px;align-items:flex-start">
          <div class="av" style="width:36px;height:36px">${esc(initials(entry.authorName))}</div>
          <div style="flex:1;min-width:0">
            <div class="row" style="flex-wrap:wrap"><b style="font-size:15px">${esc(entry.authorName)}</b>${entry.authorRole ? P(esc(trRole(entry.authorRole))) : ""}${P(esc(trType(entry.type)))}</div>
            <div class="mono mu" style="font-size:12px;margin-top:2px">${esc(absTime(entry.createdAt))}</div>
          </div>
          ${K("Esc")}
        </div>
        <div class="nb2">${esc(entry.body)}</div>
        <div class="row" style="justify-content:flex-end">
          ${B(`${I("copy")} ${esc(t("copyNote"))}`, "", `data-act="copy-text" data-text="${esc(entry.body)}" data-label="${esc(t("noteCopied"))}"`)}
          ${B(esc(t("close")), "pr", 'data-act="close-modal"')}
        </div>
      </div></div>`;
    }

    if (S.modal === "add-user") {
      return `<div class="ov"><form class="c md" data-form="add-user">
        <h3 style="font-size:16px">${esc(t("addEmployee"))}</h3>
        <div class="g2">
          <div><span class="fl">${esc(t("fullName"))}</span><input name="fullName" required></div>
          <div><span class="fl">${esc(t("thUsername"))}</span><input name="username" required></div>
          <div><span class="fl">${esc(t("password"))}</span><input name="password" type="password" required></div>
          <div><span class="fl">${esc(t("quickShiftPinShort"))}</span><input name="pin" class="mono" maxlength="6"></div>
          <div><span class="fl">${esc(t("clearance"))}</span><select name="role">${Object.keys(
            RL,
          )
            .map((k) => `<option value="${k}">${esc(trRole(k))}</option>`)
            .join("")}</select></div>
          <div><span class="fl">${esc(t("teamIdOpt"))}</span><input name="teamId" type="number" min="0" value="0"></div>
        </div>
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("createUser"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "edit-role" && S.modalData) {
      const u = S.modalData;
      return `<div class="ov"><form class="c md" data-form="edit-role">
        <h3 style="font-size:16px">${esc(t("editRoleTitle", { name: u.fullName }))}</h3>
        <div class="g2">
          <div><span class="fl">${esc(t("clearance"))}</span><select name="role">${Object.keys(
            RL,
          )
            .map(
              (k) =>
                `<option value="${k}" ${u.role === k ? "selected" : ""}>${esc(trRole(k))}</option>`,
            )
            .join("")}</select></div>
          <div><span class="fl">${esc(t("teamId"))}</span><input name="teamId" type="number" min="0" value="${u.teamId || 0}"></div>
        </div>
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("updateRole"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "reset-creds" && S.modalData) {
      return `<div class="ov"><form class="c md" data-form="reset-creds">
        <h3 style="font-size:16px">${esc(t("resetCredsTitle", { name: S.modalData.fullName }))}</h3>
        <div class="g2">
          <div><span class="fl">${esc(t("newPassword"))}</span><input name="password" type="password"></div>
          <div><span class="fl">${esc(t("newPin"))}</span><input name="pin" class="mono" maxlength="6"></div>
        </div>
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("saveCredentials"))}</button></div>
      </form></div>`;
    }

    if (S.modal === "off" && S.modalData) {
      const target = S.modalData;
      const others = S.users.filter((u) => u.isActive && u.id !== target.id);
      return `<div class="ov"><form class="c md" data-form="deactivate-user">
        <h3 style="font-size:16px">${esc(t("deactivateTitle"))}</h3>
        <p class="s2">${esc(t("deactivateDesc", { name: target.fullName }))}</p>
        <div><span class="fl">${esc(t("reassignTo"))}</span><select name="reassignTasksToUserId"><option value="0">${esc(t("onlyIfNoTasks"))}</option>${others.map((u) => `<option value="${u.id}">${esc(u.fullName)} · ${esc(trRole(u.role))}</option>`).join("")}</select></div>
        <div class="row" style="justify-content:flex-end">${B(esc(t("cancel")), "", 'data-act="close-modal"')}<button type="submit" class="btn pr">${esc(t("reassignDeactivate"))}</button></div>
      </form></div>`;
    }

    return "";
  }

  function renderStage() {
    document.documentElement.lang = isAr() ? "ar" : "en";
    document.documentElement.dir = isAr() ? "rtl" : "ltr";

    const stage = document.getElementById("stage");
    if (!stage) return;

    let html = "";
    if (S.scr === "ob") html = viewOnboarding();
    else if (S.scr === "login") html = viewLogin();
    else if (S.scr === "work") {
      if (S.v === "fu") html = viewFollowups();
      else if (S.v === "dir") html = viewDirectory();
      else if (S.v === "c360") html = viewCustomer360();
      else html = viewHub();
    } else if (S.scr === "team") html = viewTeam();
    else if (S.scr === "users") html = viewUsers();
    else if (S.scr === "audit") html = viewAudit();
    else if (S.scr === "set") html = viewSettings();

    stage.innerHTML = html + renderModal();

    stage.querySelectorAll(".rt").forEach((wrap) => {
      const headers = [...wrap.querySelectorAll("th")].map(
        (th) => th.textContent,
      );
      wrap.querySelectorAll("td").forEach((td) => {
        td.dataset.l = headers[td.cellIndex] || "";
      });
    });
  }

  function resizeLogoFile(file, onDone) {
    const reader = new FileReader();
    reader.onload = () => {
      const img = new Image();
      img.onload = () => {
        const scale = Math.min(
          1,
          256 / Math.max(img.width || 256, img.height || 256),
        );
        const canvas = document.createElement("canvas");
        canvas.width = Math.round((img.width || 256) * scale);
        canvas.height = Math.round((img.height || 256) * scale);
        canvas
          .getContext("2d")
          .drawImage(img, 0, 0, canvas.width, canvas.height);
        const dataUrl = canvas.toDataURL("image/png");
        onDone(dataUrl, dataUrl.split(",")[1] || "", "image/png");
      };
      img.src = reader.result;
    };
    reader.readAsDataURL(file);
  }

  function captureOnboardingInputs() {
    const hostIp = document.getElementById("ob-host-ip");
    const port = document.getElementById("ob-port");
    const pairing = document.getElementById("ob-pairing");
    if (hostIp) S.ob.hostIp = hostIp.value.trim();
    if (port) S.ob.port = port.value.trim() || "8443";
    if (pairing) S.ob.pairingKey = pairing.value.trim();

    const co = document.getElementById("ob-company");
    const cur = document.getElementById("ob-currency");
    const on = document.getElementById("ob-owner-name");
    const ou = document.getElementById("ob-owner-user");
    const op = document.getElementById("ob-owner-pass");
    const opin = document.getElementById("ob-owner-pin");
    if (co) S.ob.companyName = co.value;
    if (cur) S.ob.currencyCode = cur.value;
    if (on) S.ob.ownerFullName = on.value;
    if (ou) S.ob.ownerUsername = ou.value;
    if (op) S.ob.ownerPassword = op.value;
    if (opin) S.ob.ownerPin = opin.value;

    document.querySelectorAll("[data-ob-slot]").forEach((el) => {
      S.ob.customSlots[Number(el.dataset.obSlot)] = el.value;
    });
  }

  async function completeLogin(resp) {
    S.sessionToken = resp.sessionToken;
    S.user = resp.user;
    S.loginError = "";
    S.pinDigits = "";
    A.touchActivity();
    await Promise.all([A.refreshUsers(), A.refreshNotifications()]);
    await A.loadScreen("hub");
  }

  function downloadCsv(text, currencyCode) {
    const blob = new Blob([text], { type: "text/csv;charset=utf-8" });
    const url = URL.createObjectURL(blob);
    const a = document.createElement("a");
    a.href = url;
    a.download = `nexus-customers-${currencyCode.toLowerCase()}.csv`;
    document.body.appendChild(a);
    a.click();
    a.remove();
    URL.revokeObjectURL(url);
  }

  document.addEventListener("click", async (event) => {
    const navBtn = event.target.closest("[data-nav]");
    if (navBtn) {
      if (navBtn.dataset.setTab) S.setTab = Number(navBtn.dataset.setTab);
      await A.loadScreen(navBtn.dataset.nav);
      return;
    }

    const el = event.target.closest("[data-act]");
    if (!el) return;
    const act = el.dataset.act;

    try {
      if (act === "toggle-lang") {
        if (S.scr === "ob") captureOnboardingInputs();
        S.lang = isAr() ? "en" : "ar";
        localStorage.setItem("nexus.lang", S.lang);
        A.render();
      } else if (act === "toggle-nav") {
        S.navOpen = !S.navOpen;
        A.render();
      } else if (act === "close-nav") {
        S.navOpen = false;
        A.render();
      } else if (act === "toggle-pop") {
        S.popOpen = !S.popOpen;
        A.render();
      } else if (act === "toggle-bell") {
        S.bellOpen = !S.bellOpen;
        A.render();
      } else if (act === "toggle-theme") {
        S.dark = !S.dark;
        A.render();
      } else if (act === "lock-screen") {
        await A.lockSession("manual");
      } else if (act === "stay-signed-in") {
        A.touchActivity();
        A.render();
      } else if (act === "open-customer") {
        S.modal = "";
        await A.openCustomer(el.dataset.id);
      } else if (act === "back-c360") {
        S.v = S.pv;
        await A.refreshHubData();
        A.render();
      } else if (act === "set-fu-filter") {
        S.fuFilter = el.dataset.filter;
        await A.refreshHubData();
        A.render();
      } else if (act === "toggle-ledger") {
        const id = el.dataset.idx;
        S.expandedRecords[id] = !S.expandedRecords[id];
        A.render();
      } else if (act === "open-modal") {
        S.modal = el.dataset.modal;
        S.dupWarning = null;
        if (S.modal === "rec") {
          S.recLines = [{ name: "", note: "", qty: 1, unitPrice: 0 }];
        }
        if (S.modal === "handoff" || S.modal === "escalate") {
          await A.refreshUsers();
        }
        A.render();
      } else if (act === "close-modal") {
        const wasRecovery = S.modal === "recovery";
        S.modal = "";
        S.modalData = null;
        if (wasRecovery) S.scr = "login";
        A.render();
      } else if (act === "open-void") {
        S.modal = "void";
        S.modalData = { id: Number(el.dataset.id), ref: el.dataset.ref };
        A.render();
      } else if (act === "complete-task") {
        const res = await api("complete_active_task", {
          taskId: Number(el.dataset.id),
          expectedVersion: Number(el.dataset.version),
        });
        toast(res.conflict ? t("toastTaskChanged") : t("toastTaskDone"));
        await A.openCustomer(S.c360.customer.id);
      } else if (act === "open-reassign") {
        await A.refreshUsers();
        S.modal = "reassign";
        S.modalData = {
          id: Number(el.dataset.id),
          version: Number(el.dataset.version),
          title: el.dataset.title,
        };
        A.render();
      } else if (act === "read-note") {
        S.modal = "note-read";
        S.modalData = S.c360.interactions[Number(el.dataset.idx)];
        A.render();
      } else if (act === "copy-text") {
        await navigator.clipboard.writeText(el.dataset.text || "");
        toast(el.dataset.label || t("toastCopied"));
      } else if (act === "archive-customer") {
        await api("soft_delete_customer", {
          customerId: Number(el.dataset.id),
        });
        toast(t("toastArchived"));
        S.v = "hub";
        await A.refreshHubData();
        A.render();
      } else if (act === "restore-customer") {
        await api("restore_customer", { customerId: Number(el.dataset.id) });
        toast(t("toastRestored"));
        await A.loadScreen("trash");
      } else if (act === "mark-notif") {
        await api("mark_notification_read", {
          notificationId: Number(el.dataset.id),
        });
        await A.refreshNotifications();
        S.bellOpen = false;
        await A.openCustomer(el.dataset.cid);
      } else if (act === "ob-mode") {
        captureOnboardingInputs();
        S.ob.mode = el.dataset.mode;
        A.render();
      } else if (act === "ob-preset") {
        captureOnboardingInputs();
        S.ob.presetType = el.dataset.preset;
        A.render();
      } else if (act === "ob-accent") {
        captureOnboardingInputs();
        S.ob.brandAccentKey = el.dataset.accent;
        A.render();
      } else if (act === "ob-sample") {
        captureOnboardingInputs();
        S.ob.loadSampleData = !S.ob.loadSampleData;
        A.render();
      } else if (act === "ob-back") {
        captureOnboardingInputs();
        S.ob.step = Math.max(1, S.ob.step - 1);
        A.render();
      } else if (act === "ob-next") {
        captureOnboardingInputs();
        if (S.ob.step === 1 && S.ob.mode === "WORKSTATION") {
          const boot = await window.NexusBridge.call(
            "connect_workstation",
            {
              hostIp: S.ob.hostIp,
              port: Number(S.ob.port) || 8443,
              pairingKey: S.ob.pairingKey,
            },
            "",
          );
          A.applyBoot(boot);
          S.scr = "login";
          A.render();
          return;
        }
        if (S.ob.step < 3) {
          S.ob.step += 1;
          A.render();
          return;
        }
        const setup = await window.NexusBridge.call(
          "setup_host_workspace",
          {
            mode: S.ob.mode,
            port: Number(S.ob.port) || 8443,
            companyName: S.ob.companyName,
            currencyCode: S.ob.currencyCode,
            brandAccentKey: S.ob.brandAccentKey,
            presetType: S.ob.presetType,
            ownerFullName: S.ob.ownerFullName,
            ownerUsername: S.ob.ownerUsername,
            ownerPassword: S.ob.ownerPassword,
            ownerPin: S.ob.ownerPin,
            loadSampleData: S.ob.loadSampleData,
            customSlots: S.ob.customSlots,
            logoBase64: S.ob.logoBase64,
            logoMime: S.ob.logoMime,
          },
          "",
        );
        A.applyBoot(setup.boot);
        S.ob.recoveryKey = setup.recoveryKey;
        S.ob.issuedPairingKey = setup.pairingKey;
        S.ob.recoveryConfirmed = false;
        S.modal = "recovery";
        A.render();
      } else if (act === "pick-logo") {
        const input = document.getElementById("logo-file");
        if (input) input.click();
      } else if (act === "remove-logo") {
        S.brandDraft.removeLogo = true;
        S.brandDraft.logoBase64 = "";
        S.brandDraft.logoPreview = "";
        A.render();
      } else if (act === "login-tab") {
        S.loginTab = el.dataset.tab;
        S.loginError = "";
        A.render();
      } else if (act === "pin-key") {
        const u = document.getElementById("pin-username");
        if (u) S.pinUser = u.value;
        const k = el.dataset.key;
        if (k === "clear") S.pinDigits = "";
        else if (k === "back") S.pinDigits = S.pinDigits.slice(0, -1);
        else if (S.pinDigits.length < 6) S.pinDigits += k;
        A.render();
      } else if (act === "pin-submit") {
        const u = document.getElementById("pin-username");
        if (u) S.pinUser = u.value.trim();
        const resp = await window.NexusBridge.call(
          "login_pin",
          { username: S.pinUser, pin: S.pinDigits },
          "",
        );
        await completeLogin(resp);
      } else if (act === "set-tab") {
        S.setTab = Number(el.dataset.tab);
        await A.loadScreen("set");
      } else if (act === "brand-accent") {
        S.brandDraft.brandAccentKey = el.dataset.accent;
        A.render();
      } else if (act === "brand-save") {
        const boot = await api("update_workspace_branding", {
          companyName: S.brandDraft.companyName,
          brandAccentKey: S.brandDraft.brandAccentKey,
          logoBase64: S.brandDraft.logoBase64,
          logoMime: S.brandDraft.logoMime,
          removeLogo: S.brandDraft.removeLogo,
        });
        A.applyBoot(boot);
        toast(t("toastBrandingUpdated"));
        A.render();
      } else if (act === "brand-reset") {
        const boot = await api("update_workspace_branding", {
          resetDefault: true,
        });
        A.applyBoot(boot);
        toast(t("toastBrandingReset"));
        A.render();
      } else if (act === "cfg-preset") {
        S.cfgDraft.presetType = el.dataset.preset;
        A.render();
      } else if (act === "cfg-currency") {
        S.cfgDraft.currencyCode = el.dataset.currency;
        A.render();
      } else if (act === "cfg-idle") {
        S.cfgDraft.idleTimeoutSec = Number(el.dataset.sec);
        A.render();
      } else if (act === "cfg-mask") {
        S.cfgDraft.maskFinancialsForIt = !S.cfgDraft.maskFinancialsForIt;
        A.render();
      } else if (act === "cfg-save") {
        const payload = {
          presetType: S.cfgDraft.presetType,
          currencyCode: S.cfgDraft.currencyCode,
          customSlots: S.cfgDraft.customSlots,
          idleTimeoutSec: S.cfgDraft.idleTimeoutSec,
        };
        if (S.user && S.user.role === "OWNER") {
          payload.maskFinancialsForIt = S.cfgDraft.maskFinancialsForIt;
        }
        const boot = await api("update_workspace_settings", payload);
        A.applyBoot(boot);
        toast(t("toastSettingsSaved"));
        A.render();
      } else if (act === "toggle-pairing-reveal") {
        S.pairingRevealed = !S.pairingRevealed;
        A.render();
      } else if (act === "csv-back") {
        S.csv.step = 1;
        S.csv.text = "";
        S.csv.headers = [];
        S.csv.result = null;
        A.render();
      } else if (act === "csv-next") {
        if (S.csv.step === 1) {
          if (!S.csv.text) {
            toast(t("toastSelectCsv"));
            return;
          }
          S.csv.headers = parseCsvHeaderRow(S.csv.text);
          if (!S.csv.headers.length) {
            toast(t("toastCsvEmpty"));
            return;
          }
          S.csv.map = guessCsvMap(S.csv.headers);
          S.csv.step = 2;
          A.render();
          return;
        }
        const res = await api("import_csv", {
          csvText: S.csv.text,
          columnMap: S.csv.map,
        });
        S.csv.result = res;
        S.csv.step = 3;
        toast(t("toastImported", { n: res.imported }));
        A.render();
      } else if (act === "export-csv") {
        const res = await api("export_csv");
        downloadCsv(res.csvText, res.currencyCode);
        toast(t("toastCsvExported"));
      } else if (act === "backup-create") {
        const res = await api("create_backup");
        toast(t("toastBackupSaved", { path: res.backupPath }));
      } else if (act === "add-line") {
        S.recLines.push({ name: "", note: "", qty: 1, unitPrice: 0 });
        A.render();
      } else if (act === "remove-line") {
        S.recLines.splice(Number(el.dataset.idx), 1);
        A.render();
      } else if (act === "open-edit-user") {
        S.modal = "edit-role";
        S.modalData = S.users.find((u) => u.id === Number(el.dataset.id));
        A.render();
      } else if (act === "open-reset-user") {
        S.modal = "reset-creds";
        S.modalData = S.users.find((u) => u.id === Number(el.dataset.id));
        A.render();
      } else if (act === "open-deactivate") {
        S.modal = "off";
        S.modalData = S.users.find((u) => u.id === Number(el.dataset.id));
        A.render();
      } else if (act === "create-duplicate-anyway" && S.dupDraft) {
        const res = await api("create_customer", {
          ...S.dupDraft,
          allowDuplicate: true,
        });
        S.modal = "";
        S.dupWarning = null;
        S.dupDraft = null;
        toast(t("toastCustomerCreated"));
        await A.openCustomer(res.customerId);
      } else if (act === "reload-customer" && S.c360) {
        S.conflictDraft = null;
        S.modal = "";
        await A.openCustomer(S.c360.customer.id);
      } else if (act === "copy-conflict-edits" && S.conflictDraft) {
        await navigator.clipboard.writeText(
          JSON.stringify(S.conflictDraft, null, 2),
        );
        toast(t("toastEditsCopied"));
      }
    } catch (err) {
      if (S.scr === "login") {
        S.loginError = err.message;
        S.pinDigits = "";
        A.render();
      } else {
        toast(err.message);
      }
    }
  });

  document.addEventListener("input", async (event) => {
    const target = event.target;
    if (target.id === "hub-search") {
      S.q = target.value;
      const rs = document.getElementById("rs");
      if (!S.q.trim()) {
        S.searchResults = [];
        if (rs) rs.innerHTML = renderHubResults();
        return;
      }
      try {
        const res = await api("search_customers", { query: S.q.trim() });
        S.searchResults = res.customers || [];
        if (rs) rs.innerHTML = renderHubResults();
      } catch (err) {
        toast(err.message);
      }
      return;
    }

    if (target.id === "brand-name") {
      S.brandDraft.companyName = target.value;
    } else if (target.dataset.cfgSlot !== undefined) {
      S.cfgDraft.customSlots[Number(target.dataset.cfgSlot)] = target.value;
    } else if (target.id === "audit-query") {
      S.auditQuery = target.value;
      const res = await api("get_audit_logs", {
        query: S.auditQuery,
        action: S.auditAction,
        since: S.auditSince,
      });
      S.auditLogs = res.logs || [];
      A.render();
    } else if (target.dataset.lf) {
      const row = target.closest("[data-line]");
      if (!row) return;
      const idx = Number(row.dataset.line);
      S.recLines[idx][target.dataset.lf] =
        target.dataset.lf === "qty" || target.dataset.lf === "unitPrice"
          ? Number(target.value) || 0
          : target.value;
      const sub =
        (Number(S.recLines[idx].qty) || 0) *
        (Number(S.recLines[idx].unitPrice) || 0);
      const subEl = row.querySelector(".ls");
      if (subEl) subEl.textContent = fmtPlain(sub);
      const total = S.recLines.reduce(
        (acc, x) => acc + (Number(x.qty) || 0) * (Number(x.unitPrice) || 0),
        0,
      );
      const totEl = document.getElementById("rec-total");
      if (totEl) totEl.textContent = fmtPlain(total);
    }
  });

  document.addEventListener("change", async (event) => {
    const target = event.target;
    if (target.id === "recovery-ack") {
      S.ob.recoveryConfirmed = target.checked;
      const btn = document.getElementById("recovery-go");
      if (btn) btn.disabled = !target.checked;
    } else if (target.id === "logo-file" && target.files && target.files[0]) {
      resizeLogoFile(target.files[0], (preview, b64, mime) => {
        if (S.scr === "ob") {
          S.ob.logoPreview = preview;
          S.ob.logoBase64 = b64;
          S.ob.logoMime = mime;
        } else {
          S.brandDraft.logoPreview = preview;
          S.brandDraft.logoBase64 = b64;
          S.brandDraft.logoMime = mime;
          S.brandDraft.removeLogo = false;
        }
        A.render();
      });
    } else if (target.id === "csv-file" && target.files && target.files[0]) {
      S.csv.text = await target.files[0].text();
    } else if (target.dataset.csvMap) {
      S.csv.map[target.dataset.csvMap] = Number(target.value);
    } else if (target.id === "audit-action") {
      S.auditAction = target.value;
      const res = await api("get_audit_logs", {
        query: S.auditQuery,
        action: S.auditAction,
        since: S.auditSince,
      });
      S.auditLogs = res.logs || [];
      A.render();
    } else if (target.dataset.recordStatus) {
      await api("update_business_record_status", {
        recordId: Number(target.dataset.recordStatus),
        status: target.value,
      });
      toast(t("toastStatusUpdated"));
      await A.openCustomer(S.c360.customer.id);
    }
  });

  document.addEventListener("submit", async (event) => {
    const form = event.target.closest("[data-form]");
    if (!form) return;
    event.preventDefault();
    const fd = new FormData(form);
    const kind = form.dataset.form;

    try {
      if (kind === "login-pw") {
        const resp = await window.NexusBridge.call(
          "login_password",
          {
            username: String(fd.get("username") || "").trim(),
            password: String(fd.get("password") || ""),
          },
          "",
        );
        await completeLogin(resp);
      } else if (kind === "new-customer") {
        const payload = {
          fullName: String(fd.get("fullName") || "").trim(),
          companyLabel: String(fd.get("companyLabel") || "").trim(),
          phone: String(fd.get("phone") || "").trim(),
          email: String(fd.get("email") || "").trim(),
          tierLabel: String(fd.get("tierLabel") || "Standard"),
          customSlots: [0, 1, 2, 3].map((i) =>
            String(fd.get(`slot${i}`) || ""),
          ),
          allowDuplicate: false,
        };
        const res = await api("create_customer", payload);
        if (res.duplicateWarning) {
          S.dupWarning = res.existingCustomer;
          S.dupDraft = payload;
          A.render();
          return;
        }
        S.modal = "";
        toast(t("toastCustomerCreated"));
        await A.openCustomer(res.customerId);
      } else if (kind === "edit-customer" && S.c360) {
        const payload = {
          customerId: S.c360.customer.id,
          expectedVersion: S.c360.customer.version,
          fullName: String(fd.get("fullName") || "").trim(),
          companyLabel: String(fd.get("companyLabel") || "").trim(),
          phone: String(fd.get("phone") || "").trim(),
          email: String(fd.get("email") || "").trim(),
          tierLabel: String(fd.get("tierLabel") || "Standard"),
          customSlots: [0, 1, 2, 3].map((i) =>
            String(fd.get(`slot${i}`) || ""),
          ),
        };
        const res = await api("update_customer", payload);
        if (res.conflict) {
          S.conflictDraft = payload;
          A.render();
          return;
        }
        S.modal = "";
        toast(t("toastCustomerUpdated"));
        await A.openCustomer(S.c360.customer.id);
      } else if (kind === "new-record" && S.c360) {
        const res = await api("create_business_record", {
          customerId: S.c360.customer.id,
          presetType: S.boot.presetType,
          referenceCode: String(fd.get("referenceCode") || "").trim(),
          displayDate: String(fd.get("displayDate") || "").trim(),
          status: String(fd.get("status") || ""),
          items: S.recLines,
        });
        S.modal = "";
        toast(t("toastRecordSaved", { total: res.formattedTotal }));
        await A.openCustomer(S.c360.customer.id);
      } else if (kind === "void-record" && S.modalData && S.c360) {
        await api("void_business_record", {
          recordId: S.modalData.id,
          reason: String(fd.get("reason") || "").trim(),
        });
        S.modal = "";
        toast(t("toastRecordVoided"));
        await A.openCustomer(S.c360.customer.id);
      } else if (kind === "handoff-task" && S.c360) {
        const dateStr = String(fd.get("dueDate") || "");
        const dueAt = dateStr
          ? Math.floor(new Date(`${dateStr}T17:00:00`).getTime() / 1000)
          : 0;
        await api("handoff_task", {
          customerId: S.c360.customer.id,
          title: String(fd.get("title") || "").trim(),
          handoffNote: String(fd.get("handoffNote") || "").trim(),
          routedToUserId: Number(fd.get("routedToUserId")) || 0,
          routedToTeamId: Number(fd.get("routedToTeamId")) || 0,
          dueAt,
          isEscalated: fd.get("isEscalated") === "on",
        });
        S.modal = "";
        toast(t("toastTaskRouted"));
        await A.openCustomer(S.c360.customer.id);
      } else if (kind === "reassign-task" && S.modalData && S.c360) {
        const res = await api("reassign_task", {
          taskId: S.modalData.id,
          routedToUserId: Number(fd.get("routedToUserId")),
          expectedVersion: S.modalData.version,
        });
        S.modal = "";
        toast(res.conflict ? t("toastTaskChanged") : t("toastTaskReassigned"));
        await A.openCustomer(S.c360.customer.id);
      } else if (kind === "log-interaction" && S.c360) {
        await api("log_interaction", {
          customerId: S.c360.customer.id,
          type: String(fd.get("type") || "NOTE"),
          body: String(fd.get("body") || "").trim(),
        });
        S.modal = "";
        toast(t("toastActivityLogged"));
        await A.openCustomer(S.c360.customer.id);
      } else if (kind === "add-user") {
        await api("create_user", {
          fullName: String(fd.get("fullName") || "").trim(),
          username: String(fd.get("username") || "").trim(),
          password: String(fd.get("password") || ""),
          pin: String(fd.get("pin") || "").trim(),
          role: String(fd.get("role") || "FRONTLINE"),
          teamId: Number(fd.get("teamId")) || 0,
        });
        S.modal = "";
        toast(t("toastEmployeeAdded"));
        await A.loadScreen("users");
      } else if (kind === "edit-role" && S.modalData) {
        await api("update_user_role", {
          userId: S.modalData.id,
          role: String(fd.get("role") || "FRONTLINE"),
          teamId: Number(fd.get("teamId")) || 0,
        });
        S.modal = "";
        toast(t("toastRoleUpdated"));
        await A.loadScreen("users");
      } else if (kind === "reset-creds" && S.modalData) {
        await api("reset_user_credentials", {
          userId: S.modalData.id,
          password: String(fd.get("password") || ""),
          pin: String(fd.get("pin") || "").trim(),
        });
        S.modal = "";
        toast(t("toastCredsUpdated"));
      } else if (kind === "deactivate-user" && S.modalData) {
        await api("deactivate_user", {
          userId: S.modalData.id,
          reassignTasksToUserId: Number(fd.get("reassignTasksToUserId")) || 0,
        });
        S.modal = "";
        toast(t("toastEmployeeDeactivated"));
        await A.loadScreen("users");
      } else if (kind === "restore-backup") {
        const res = await api("restore_backup", {
          backupPath: String(fd.get("backupPath") || "").trim(),
          recoveryKey: String(fd.get("recoveryKey") || "").trim(),
        });
        A.applyBoot(res.boot);
        toast(t("toastBackupRestored"));
        A.expireSession();
      }
    } catch (err) {
      if (kind === "login-pw") {
        S.loginError = err.message;
        A.render();
      } else {
        toast(err.message);
      }
    }
  });

  addEventListener("keydown", (event) => {
    const typing = /INPUT|SELECT|TEXTAREA/.test(event.target.tagName);
    if (event.key === "Escape") {
      if (S.modal && S.modal !== "recovery") {
        S.modal = "";
        A.render();
        return;
      }
      if (S.scr === "work" && S.v === "c360") {
        S.v = S.pv;
        A.refreshHubData().then(() => A.render());
        return;
      }
      S.navOpen = false;
      S.popOpen = false;
      S.bellOpen = false;
      A.render();
      return;
    }

    if (typing || S.scr !== "work") return;
    const key = event.key.toLowerCase();
    if (key === "/") {
      event.preventDefault();
      A.loadScreen("hub").then(() => {
        const box = document.getElementById("hub-search");
        if (box) box.focus();
      });
    } else if (key === "n") {
      S.modal = "new";
      S.dupWarning = null;
      A.render();
    } else if (key === "1" || key === "2" || key === "3") {
      A.loadScreen(["hub", "fu", "dir"][Number(key) - 1]);
    }
  });

  document.addEventListener(
    "error",
    (event) => {
      const img = event.target;
      if (!img || img.tagName !== "IMG" || !img.dataset.fallbackInitials)
        return;
      const size = Number(img.dataset.fallbackSize) || 32;
      const badge = document.createElement("span");
      badge.className = "lg";
      badge.style.width = `${size}px`;
      badge.style.height = `${size}px`;
      badge.style.fontSize = `${Math.round(size * 0.42)}px`;
      badge.textContent = img.dataset.fallbackInitials;
      img.replaceWith(badge);
    },
    true,
  );

  A.setRenderer(renderStage);
  A.boot();
})();
