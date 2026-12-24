# Quest rewrite status

The native port currently implements:

- `1.40.8_7379` QMOD metadata
- Scotland2 setup and late-load lifecycle
- Saber width and length overrides
- Saber trail duration, opacity, width, and left/right colors
- BSML settings-page controls
- A QPM build and QMOD packaging project

Not yet ported:

- The PC-only Unity AssetBundle
- Custom mesh and ring components
- Preset import/export
- Menu pointer and laser replacement
- Motion-history-based blur/ribbon trails
- Inverse, lit, texture, gradient, and atlas features

These areas require Quest/IL2CPP API signatures and Android-built assets.
