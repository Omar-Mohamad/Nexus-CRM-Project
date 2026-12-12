[Setup]
AppName=Nexus
AppId=Nexus
AppVersion=1.0.0
DefaultDirName={autopf}\Nexus
DefaultGroupName=Nexus
OutputBaseFilename=NexusSetup
SetupIconFile=..\assets\nexus.ico
UninstallDisplayIcon={app}\Nexus.exe
Compression=lzma2
SolidCompression=yes
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin

[Tasks]
Name: "firewall"; Description: "Allow inbound LAN port 8443 on Private networks (Host PC only)"; Flags: unchecked

[Dirs]
Name: "{commonappdata}\Nexus"; Permissions: users-modify

[Files]
Source: "..\build\Release\Nexus.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\Release\ui\*"; DestDir: "{app}\ui"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Nexus"; Filename: "{app}\Nexus.exe"
Name: "{autodesktop}\Nexus"; Filename: "{app}\Nexus.exe"

[Run]
Filename: "{app}\Nexus.exe"; Description: "Launch Nexus"; Flags: nowait postinstall skipifsilent

[UninstallRun]
Filename: "netsh.exe"; Parameters: "advfirewall firewall delete rule name=""Nexus LAN Host"""; Flags: runhidden; RunOnceId: "DeleteFirewallRule"

[Code]
function HasWebView2Version(RootKey: Integer): Boolean;
var
  Version: String;
begin
  Result :=
    RegQueryStringValue(
      RootKey,
      'SOFTWARE\Microsoft\EdgeUpdate\Clients\{F3017226-FE2A-4295-8BDF-00C3A9A7E4C5}',
      'pv',
      Version
    ) and (Version <> '') and (Version <> '0.0.0.0');
end;

function InitializeSetup(): Boolean;
var
  ErrorCode: Integer;
begin
  if HasWebView2Version(HKLM32) or HasWebView2Version(HKLM64) or HasWebView2Version(HKCU) then
  begin
    Result := True;
    Exit;
  end;

  if MsgBox(
    'Microsoft Edge WebView2 Runtime is required to run Nexus. Open the download page now?',
    mbConfirmation,
    MB_YESNO
  ) = IDYES then
  begin
    ShellExec('open', 'https://go.microsoft.com/fwlink/p/?LinkId=2124703', '', '', SW_SHOW, ewNoWait, ErrorCode);
  end;

  Result := False;
end;

procedure CurStepChanged(CurStep: TSetupStep);
var
  ResultCode: Integer;
begin
  if (CurStep = ssPostInstall) and WizardIsTaskSelected('firewall') then
  begin
    Exec('netsh.exe', 'advfirewall firewall delete rule name="Nexus LAN Host"', '', SW_HIDE, ewWaitUntilTerminated, ResultCode);
    Exec(
      'netsh.exe',
      'advfirewall firewall add rule name="Nexus LAN Host" dir=in action=allow protocol=TCP localport=8443 profile=private',
      '',
      SW_HIDE,
      ewWaitUntilTerminated,
      ResultCode
    );
  end;
end;