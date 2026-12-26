<div align="center">

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/hero-dark.svg">
  <source media="(prefers-color-scheme: light)" srcset="docs/assets/hero-light.svg">
  <img alt="shellcode-tester — Lightweight Qt desktop runner for Windows shellcode" src="docs/assets/hero-dark.svg" width="100%">
</picture>

<br>

![Qt Widgets](https://img.shields.io/badge/C%2B%2B-Qt%20Widgets-8B5CF6?style=flat-square&logo=qt&logoColor=white)
![Xmake](https://img.shields.io/badge/Build-Xmake-7C3AED?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows-6366F1?style=flat-square)
[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](LICENSE)

<p>
  <strong>A minimal Qt desktop utility to paste, decode, and run raw Windows shellcode</strong><br>
  Normalizes common hex notations, supports custom entry-point offsets, and executes payloads in a <code>VirtualAlloc</code> RWX buffer.
</p>

<p>
  <a href="#features">Features</a> ·
  <a href="#screenshots">Screenshots</a> ·
  <a href="#how-it-works">How It Works</a> ·
  <a href="#quick-start">Quick Start</a> ·
  <a href="#project-structure">Project Structure</a>
</p>

</div>

> [!WARNING]
> `shellcode-tester` executes arbitrary raw machine code directly inside the current process with `PAGE_EXECUTE_READWRITE` memory. Only test payloads you understand inside an isolated virtual machine or sandbox.

---

## Features

- **Flexible Hex Input Parsing**: Strips `0x`, `\x`, whitespace, and commas using `QRegularExpression(R"(0x|\\x|\s|,)")` before decoding with `QByteArray::fromHex`, allowing C byte arrays (`0x90, 0xC3`), escaped strings (`\x90\xC3`), space-separated hex (`90 C3`), or raw hex streams (`90C3`).
- **Configurable Entry Point Offset**: Specify a decimal entry-point offset validated to `0..0xFFFF` (`0..65535`) via `QIntValidator` for payloads whose entry function does not begin at byte `0`.
- **Direct In-Process Execution & Cleanup**: Allocates executable memory with `VirtualAlloc(..., MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE)`, copies decoded bytes, invokes `buffer + ep_offset`, and releases the allocation with `VirtualFree(..., MEM_RELEASE)` on return.

---

## Screenshots

<div align="center">
  <img src="imgs/screenshot1.png" alt="Shellcode Tester main window" width="720">
</div>

---

## How It Works

```mermaid
flowchart LR
    Input["Hex Shellcode + Entry Offset (0..65535)"] --> Clean["shellcodeToHex() Regex Strip (0x, \\x, \\s, ,)"]
    Clean --> Decode["QByteArray::fromHex()"]
    Decode --> Alloc["VirtualAlloc (MEM_COMMIT | MEM_RESERVE, RWX)"]
    Alloc --> Copy["memcpy(buffer, bytes)"]
    Copy --> Exec["Invoke ((void(*)())(buffer + ep_offset))()"]
    Exec --> Free["VirtualFree(buffer, 0, MEM_RELEASE)"]
```

---

## Quick Start

### Prerequisites

- **Windows** (x64 or x86, matching the architecture of your target shellcode)
- **Qt** (Widgets module)
- **[Xmake](https://xmake.io/)** and a Windows C++ toolchain (MSVC / MinGW)

### Build & Run (x64 Release)

```powershell
xmake f -p windows -a x64 -m release --qt=YOUR_QT_PATH_HERE
xmake build
xmake run
```

---

## Project Structure

```text
shellcode-tester/
├── imgs/
│   └── screenshot1.png     # Application UI screenshot
├── src/
│   ├── main.cpp            # QApplication entrypoint
│   ├── mainwindow.h        # MainWindow Qt widget declaration
│   ├── mainwindow.cpp      # Hex parser & VirtualAlloc/VirtualFree execution slot
│   └── mainwindow.ui       # Qt Designer form layout
├── xmake.lua               # Xmake qt.widgetapp build configuration
└── LICENSE                 # MIT License
```

---

## License

Licensed under the [MIT License](LICENSE).
