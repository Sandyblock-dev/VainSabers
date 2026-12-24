# VainSabers Quest

Native Quest port for Beat Saber `1.40.8_7379`.

This project is separate from the existing PC/.NET IPA project. It uses
Scotland2, QPM, beatsaber-hook, bs-cordl, config-utils, and BSML.

## Build

Requirements:

- Linux or Windows with PowerShell 7
- QPM 1.5.12+
- Android NDK 27.3.13750724
- CMake 3.22+
- Ninja

```sh
cd quest/VainSabersQuest
qpm restore
qpm s qmod
```

The output is `VainSabers.qmod`.

The PC project's Unity AssetBundle is Windows-only and cannot be loaded
directly by Quest. An Android/IL2CPP AssetBundle must be built separately
and installed as `fileCopies` in `mod.template.json`.

To build it, open the Unity project with Unity 2021.3.16f1 and run
`Tools > Build Quest AssetBundle`. The generated Android bundle is written to
`quest/VainSabersQuest/assets/vs_assets`.
