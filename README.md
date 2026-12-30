# Bigma

![Blood](./assets/blood-badge.svg)

[![Bigma Demo](./assets/bigma_guide.webp)](https://z3n3x.github.io/Bigma/)

Figma-style visual full-stack `.blood` builder styled in the `blood-lang.org` palette, with multi-target export and lossless round-trip serialization.

- **Live WebAssembly Demo**: [z3n3x.github.io/Bigma](https://z3n3x.github.io/Bigma/)
- **Windows Desktop Binary**: [Latest Release (`.exe`)](https://github.com/z3n3x/Bigma/releases)

## Features

- **Visual Auto Layout Canvas**: Build and inspect `pkg/ui` layout trees (`frame`, `row`, `col`, `card`, `text`, `badge`, `field`, `button`) with live properties and layer hierarchy.
- **Full-Stack Backend Modeling**: Define `@derive(std.Json, sql.Row)` `bsqlite` data models and `@derive(http.Api)` routes directly in the editor and bind UI buttons to backend endpoints.
- **Lossless Round-Trip & Import**: Drag and drop `.blood` files onto the window (Windows FFI drop handler in `win_drop.c`) to open both Bigma-tagged (`// @bigma:...`) documents and arbitrary hand-written `.blood` UI sources.
- **Multi-Target Export**:
  - Single-file full-stack `.blood` source (`pkg/ui` + `@derive(std.Json, sql.Row)` + `@derive(http.Api)`)
  - Native desktop `.exe`
  - Web bundle (`Wasm + HTML`)
  - Vector `SVG`
  - Raster images (`PNG`, `WebP`, `JPG`, `BMP`) with selectable scale

## Samples

Two example `.blood` files are included under [`samples/`](./samples/):

- [`samples/telemetry_console.blood`](./samples/telemetry_console.blood) — Full-stack document with `@bigma:*` metadata tags, `bsqlite` model, and HTTP routes.
- [`samples/release_checklist.blood`](./samples/release_checklist.blood) — Hand-written `.blood` UI file without `@bigma` tags for testing heuristic import.

## Build & Run

Bigma depends on the Blood toolchain and standard UI packages (`ui`, `ui.desktop`, `ui.tokens`, `motion`, `image`).

Set the toolchain environment variables before invoking build or export actions:

- `BLOOD_EXE` — path to the `blood` compiler executable.
- `BLOOD_REPO` — path to the Blood workspace repository containing `workspace.blood` and packages.

Alternatively, placing Bigma inside a Blood workspace with a sibling `../toolchain/bin/blood.exe` is automatically detected.

## Project Structure

- `package.blood` — Package manifest and Windows FFI link configuration.
- `main.blood` — Application entry point, window lifecycle, and drag-and-drop integration.
- `model.blood` — Document, node, schema, route, and export target models.
- `codec.blood` — Lossless `.blood` serializer, `@bigma:*` parser, and heuristic importer.
- `editor.blood` — Visual canvas, layers panel, inspector, and export modal UI.
- `exporter.blood` — Export pipelines for `.blood`, `.exe`, Web (`Wasm + HTML`), `SVG`, and raster formats.
- `win_drop.c` — Windows native drag-and-drop FFI helper.
- `bigma_tests.blood` — Unit and headless UI tests.

## Author

Created by [z3n3x](https://github.com/z3n3x).

## License

[MIT](./LICENSE)
