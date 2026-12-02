# Contributing to hwmonitor

First off, thank you for considering contributing to **hwmonitor**! It's people like you that make open source tools great.

This document provides a set of guidelines for contributing to the repository.

---

## 1. Code of Conduct

By participating in this project, you agree to maintain a respectful, inclusive, and harassment-free environment for everyone. Please be kind and professional in all interactions.

## 2. Getting Started

### Prerequisites
*   A Linux environment (the tool relies heavily on Linux-specific filesystems like `sysfs` and `procfs`).
*   `gcc` (or `clang`) and `make` installed.
*   `libcurl` development headers (`libcurl4-openssl-dev` on Debian/Ubuntu, `curl` on Arch, `libcurl-devel` on Fedora/RHEL).
*   Familiarity with C11.

### Setup
1. Fork the repository on GitHub.
2. Clone the repository (or your fork) locally **with submodules**:
   ```bash
   git clone --recursive https://github.com/th0truth/hwmonitor.git
   ```
   If you already cloned without `--recursive`, initialize the `cJSON` submodule with:
   ```bash
   git submodule update --init --recursive
   ```
3. Create a new branch for your feature or bug fix:
   ```bash
   git checkout -b feature/my-new-feature
   ```

## 3. Development Guidelines

**hwmonitor** is built with extreme performance, modularity, and memory safety in mind. Please adhere to the following when writing code:

### Architecture
*   **No Shell Commands:** Do not use `system()`, `popen()`, or execute external binaries (like `lspci` or `dmidecode`). All hardware discovery must be done by parsing standard Linux interfaces (`/sys/`, `/proc/`, etc.).
*   **Modularity:** Keep hardware logic separated under `src/linux/hardware/` (e.g., `cpu.c`, `storage.c`) with corresponding headers in `include/`. New hardware modules should not tightly couple with other hardware modules.
*   **Minimal Dependencies:** We aim to keep dependencies to an absolute minimum to maintain a tiny footprint. We currently use `cJSON` (via git submodule in `vendor/cJSON`) for serialization, and `libcurl` for AI network requests. Please discuss before adding any new system-wide dependencies.
*   **Separation of Concerns:** Keep hardware discovery logic in `src/linux/` separate from external API integrations in `src/api/`.

### Code Style
Please match the formatting used throughout `src/` and `include/`:
*   **Indentation:** Use 4 spaces for indentation (no tabs).
*   **Braces:** Always use braces on `if`/`for`/`while` blocks, including single-statement blocks.
    ```c
    // Bad
    if (ptr == NULL)
        return -1;

    // Good
    if (ptr == NULL) {
        return -1;
    }
    ```
*   **Functions:** Place the return type on its own line above the function name.
*   **Null Checks:** Prefer explicit `ptr == NULL` / `ptr != NULL` checks for pointers.
*   **Pointers:** Bind the asterisk to the variable, not the type (e.g., `char *str`, not `char* str`).

### Memory Safety
*   This project has a zero-leak policy.
*   Every allocated struct must have a corresponding deep-free function (e.g., `free_cpu()`, `free_battery()`).
*   Ensure all dynamically allocated strings inside structs are freed before the struct itself is freed.

## 4. Submitting Changes

1.  **Build and test your changes:** Run `make clean && make && make test` and ensure the binary and unit tests under `tests/` build and pass without errors or compiler warnings. Add or update unit tests when changing shared utilities or parsing logic.
2.  **Verify memory:** Use tools like `valgrind` to ensure your new features do not introduce memory leaks (test both standard and API paths):
    ```bash
    valgrind ./build/hwmonitor --all
    # and if testing AI features (requires GROQ_API_KEY):
    GROQ_API_KEY="gsk_..." valgrind ./build/hwmonitor --cpu --ai "Test prompt"
    ```
3.  **Commit:** Write clear, concise commit messages.
4.  **Push:** Push your branch to your fork.
5.  **Pull Request:** Open a Pull Request against the `master` branch. Provide a detailed description of what your PR does and why it is necessary.

We look forward to reviewing your contributions!
