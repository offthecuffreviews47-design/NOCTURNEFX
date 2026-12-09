; NOCTURNE FX Windows x64 installer
; Built by Inno Setup in the Windows GitHub Actions workflow.

#define MyAppName "NOCTURNE FX"
#define MyAppVersion "0.1.0"
#define MyAppPublisher "NOCTURNE FX"
#define MyAppURL "https://github.com/offthecuffreviews47-design/NOCTURNEFX"

[Setup]
AppId={{7B9D6E2A-3D42-4A87-9E2A-4C18A3B1F621}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={autopf}\NOCTURNE FX
DefaultGroupName=NOCTURNE FX
DisableProgramGroupPage=yes
OutputDir=..\artifacts
OutputBaseFilename=NOCTURNE-FX-Setup-x64
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
PrivilegesRequired=admin
UninstallDisplayName=NOCTURNE FX

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional shortcuts:"; Flags: unchecked

[Components]
Name: "vst3"; Description: "VST3 plugin"; Types: full compact
Name: "standalone"; Description: "Standalone application"; Types: full

[Files]
Source: "..\artifacts\NOCTURNE FX.vst3\*"; DestDir: "{commoncf}\VST3\NOCTURNE FX.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs; Components: vst3
Source: "..\artifacts\Standalone\NOCTURNE FX.exe"; DestDir: "{app}"; Flags: ignoreversion; Components: standalone

[Icons]
Name: "{group}\NOCTURNE FX"; Filename: "{app}\NOCTURNE FX.exe"; Components: standalone
Name: "{autodesktop}\NOCTURNE FX"; Filename: "{app}\NOCTURNE FX.exe"; Tasks: desktopicon; Components: standalone

[Run]
Filename: "{app}\NOCTURNE FX.exe"; Description: "Launch NOCTURNE FX"; Flags: postinstall nowait skipifsilent; Components: standalone
