<p align="center">
  <img src=".github/assets/logo.png" alt="hwmonitor" width="160">
</p>

# hwmonitor

Lightweight hardware discovery tool for GNU/Linux systems written in C.

[![CI](https://github.com/th0truth/hwmonitor/actions/workflows/ci.yaml/badge.svg)](https://github.com/th0truth/hwmonitor/actions/workflows/ci.yaml)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
![Language: C11](https://img.shields.io/badge/C-11-blue.svg)
![Platform: Linux](https://img.shields.io/badge/platform-Linux-lightgrey.svg)

## Overview

`hwmonitor` directly inspects Linux `/sys` and `/proc` kernel interfaces to extract hardware specifications without subprocess overhead from utilities like `lspci`, `dmidecode`, or `lshw`. It supports ANSI terminal formatting, structured JSON output, and AI-driven telemetry diagnostics powered by the Groq API.

<p align="center">
  <img src=".github/assets/tui.png" alt="hwmonitor TUI dashboard (demo data)" width="700">
</p>

## Features

- **Direct Kernel Querying**: Direct parsing of `sysfs` and `procfs` for minimal overhead and low latency.
- **Hardware**: CPU, RAM, Multi-GPU configurations, Storage (NVMe, SSD, HDD), Mainboard (DMI/SMBIOS), Network interfaces, Battery, and OS info.
- **Output Modes**: Formatted terminal output with ANSI color styling or structured JSON.
- **TUI Dashboard**: Fullscreen terminal dashboard (`hwmonitor-tui`).
- **Live Watch Mode**: Real-time periodic monitoring (`--watch`).
- **AI Diagnostics**: Natural language telemetry analysis powered by Groq API (`--ai`).

## Requirements and Build

### Dependencies

- C compiler (`gcc` or `clang`)
- C++20 compiler (`g++` or `clang++`)
- `cmake` >= 3.25
- `make` or `ninja`
- `libcurl`

Install dependencies:

```bash
# Debian / Ubuntu
sudo apt install build-essential cmake libcurl4-openssl-dev git

# Arch Linux
sudo pacman -S base-devel cmake curl git

# Fedora / RHEL
sudo dnf install gcc gcc-c++ make cmake git libcurl-devel
```

### Build and Install

```bash
git clone --recursive https://github.com/th0truth/hwmonitor.git
cd hwmonitor

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
sudo cmake --install build
```

### Test Suite

```bash
ctest --test-dir build --output-on-failure
```

## Usage

```
hwmonitor [options]

Options:
  -a, --all               Show all hardware information (default)
  -b, --battery           Show battery status and health
  -c, --cpu               Show CPU topology and frequency
  -g, --gpu               Show GPU details and driver info
  -m, --mainboard         Show mainboard and DMI system info
  -n, --network           Show network interfaces and PCI bus info
  -O, --os                Show operating system and desktop environment
  -r, --ram               Show RAM, cache, and swap statistics
  -s, --storage           Show storage drives and block devices
  -S, --serial <port>     Transmit telemetry over serial port
  -j, --json              Output in JSON format
  -o, --output <file>     Save JSON output to specified file
  -w, --watch             Live refresh every second
  -A, --ai <prompt>       Analyze hardware telemetry using Groq AI
  -h, --help              Show usage information
```

## Examples

### Terminal Overview

```bash
# Show CPU and RAM
hwmonitor --cpu --ram

# Continuous real-time monitoring
hwmonitor --cpu --ram --watch
```

```bash
hwmonitor-tui
```

### JSON Export

```bash
# Print hardware snapshot in JSON format
hwmonitor --all --json

# Save system report to file
hwmonitor --all --output report.json
```

### AI Diagnostics

```bash
export GROQ_API_KEY="gsk_..."

# Ask Groq AI about hardware compatibility or bottlenecks
hwmonitor --gpu -A "What is the recommended Linux driver for this GPU?"
```

### Serial Streaming

```bash
# Stream telemetry to an external display (e.g. ESP32)
hwmonitor --cpu --ram --serial /dev/ttyUSB0 --watch
```

## Output Formats

### Terminal

```text
╭─ Central Processing Unit (CPU) 
| Vendor          : AuthenticAMD
| Model           : AMD Ryzen 7 7800X3D 8-Core Processor
| Arch            : x86_64
| Cores           : 8 Physical / 16 Logical
| Frequency       : 4200.00 MHz - 5050.00 MHz
╰─

╭─ Random Access Memory (RAM) 
| Total           : 31.18 GiB
| Free            : 18.45 GiB
| Used            : 7.22 GiB (23.2%)
| Available       : 22.96 GiB
| Buff/Cache      : 5.51 GiB
| Swap Total      : 8.00 GiB
| Swap Free       : 8.00 GiB
╰─
```

## License

MIT License. See [LICENSE](LICENSE) for details.
