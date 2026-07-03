# Schwimmflugel Store — Firmware

This repository holds firmware, schematics, and BOMs for hardware
products sold on
[Schwimmflugel Designs](https://schwimmflugel.local/store/) under the
**Electronics** filter.

Every folder here is a standalone product. Releases are tagged per
product (`<slug>-v<MAJOR>.<MINOR>.<PATCH>`), so the URL on each store
card points at the exact commit a buyer can verify before flashing.

## What you'll find here

- Arduino sketches and ESP-IDF / FreeRTOS projects (`.ino`, `.cpp`, `.h`)
- Pin definitions and wiring notes
- Bill of Materials (BOM) per product
- Schematics as KiCad project files (and exported PDFs/SVGs)

## What's NOT here

- 3D CAD files (those live in
  [schwimmflugel-store-3d-files](https://github.com/schwimmbot-create/schwimmflugel-store-3d-files))
- Rendered product images (those live on the store product cards,
  generated from MiniMax editorial-style product photography)

## License

All firmware in this repository is released under **MIT**
([LICENSE](./LICENSE)). You can:

- Use the code in personal and commercial products
- Modify and re-distribute
- Sell products containing the code

The only requirement is the copyright notice travels with the code.

## Releases and tags

Each product gets its own semver tag, e.g. `esp32-sensor-board-kit-v1.0.0`.
The store card URL points at the release page, not the latest commit, so
buyers always know which version they flashed.

If a release breaks something (bad pin assignment, FreeRTOS config
issue, etc.), the fix lands as `<slug>-v1.0.1` — v1.0.0 stays
available because someone may already have units in the field.

## Repo layout

```
schwimmflugel-store-firmware/
├── LICENSE
├── README.md
├── esp32-sensor-board-kit/
│   ├── README.md
│   ├── firmware.ino
│   ├── pin-assignments.h
│   └── BOM.md
└── bench-test-enclosure/
    ├── README.md
    ├── firmware.ino
    ├── pin-assignments.h
    └── BOM.md
```

## Questions or issues with the firmware?

Open an issue on this repo, or use the contact form on
[schwimmflugel.local](https://schwimmflugel.local/contact/). Include
the release tag you're working from.