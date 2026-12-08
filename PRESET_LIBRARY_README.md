# NOCTURNE FX Preset Library

The preset browser is shared by the macOS Intel, macOS Apple Silicon, and Windows builds. The same source is compiled into every supported plugin/app format: macOS VST3, AU and Standalone; Windows VST3 and Standalone.

## User preset folder

The plugin creates this structure the first time its editor opens:

```text
Presets/
├── Bass/
├── Heavy/
├── Expansion Packs/
│   ├── THE DREAM COLLECTION/
│   ├── THE ABYSS COLLECTION/
│   ├── THE DRACULA COLLECTION/
│   └── THE DOOM COLLECTION/
└── <your saved XML presets>
```

Platform root locations:

- macOS (Intel and Apple Silicon): `~/Library/Audio/Presets/Nocturne/`
- Windows: `%USERPROFILE%\Program Data\NOCTURNEFX\Presets\`

## Installing presets

- Bass presets: put XML files directly in `Presets/Bass/`.
- Heavy / doomgaze presets: put XML files directly in `Presets/Heavy/`.
- Expansion packs: make one folder per collection inside `Presets/Expansion Packs/`, then put that pack's XML files directly inside its collection folder.
- User presets saved with the plugin continue to live directly in `Presets/` and remain visible under USER PRESETS.

The browser lists the nine original factory presets first, then five built-in post-punk bass presets, installed Bass and Heavy presets, named Expansion Packs, and legacy/root User Presets. Expansion collections are discovered automatically when the preset list is refreshed by reopening the plugin.

## Preset compatibility

Presets are XML parameter-state files. Use presets made for a compatible NOCTURNE FX version. The included bass factory presets use the plugin's built-in processing and do not enable external NAM captures or user cabinet IR files.
