; NOCTURNE FX Windows x64 plugin-only installer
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
UninstallDisplayName=NOCTURNE FX VST3

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Files]
; The VST3 bundle is staged in plugin-zip-root and also archived from there.
Source: "..\plugin-zip-root\NOCTURNE FX.vst3\*"; DestDir: "{commoncf}\VST3\NOCTURNE FX.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf}\VST3\NOCTURNE FX.vst3"
