# Contributing to hwmonitor

Thanks for helping out! This guide covers how to build the project, how the code is written, and how to submit a change. Please be respectful in issues and reviews.

## Getting Started

You need Linux, a C11 compiler, a C++20 compiler (for the TUI), `cmake` >= 3.25 and the `libcurl` headers. See the [README](README.md#requirements-and-build) for install commands.

```bash
git clone --recursive https://github.com/th0truth/hwmonitor.git
cd hwmonitor

cmake -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

If you cloned without `--recursive`, run `git submodule update --init --recursive`.

Binaries are placed in `build/build/`. To skip the TUI and its FTXUI download, configure with `-DENABLE_TUI=OFF`.

## Project Layout

| Path | Purpose |
|---|---|
| `src/linux/hardware/` | Hardware discovery, one file per component |
| `src/linux/file.c`, `src/linux/io.c` | File reading, sysfs and string parsing helpers |
| `src/display.c`, `src/theme.c` | Terminal output |
| `src/json.c` | JSON output |
| `src/api/` | HTTP and Groq API |
| `src/tui/` | FTXUI dashboard (C++) |
| `include/` | Headers |
| `tests/` | Unit tests |

## Design Rules

- **No external commands.** Don't use `system()` or `popen()`, or run tools like `lspci`. Read `/sys`, `/proc` and similar interfaces directly.
- **Keep layers separate.** Code in `src/linux/hardware/` collects data. It doesn't print, build JSON or make network requests.
- **Keep components independent.** One hardware module shouldn't depend on another.
- **Ask before adding a dependency.** Open an issue first.

## Code Style

### Formatting

- Indent with 4 spaces, never tabs.
- Put a function's opening brace on its own line. For everything else, keep it on the same line.
- Always use braces, even for a single statement.
- Bind `*` to the name: `char *str`, not `char* str`.
- Use `/* ... */` for comments in C code. Explain why, not what.

### Functions

Put `static` on its own line, with the return type and name on the next. Public functions start with the return type. Write `(void)` when there are no parameters.

```c
static
float cpu_get_usage(void)
{
    ...
}

CPU *cpu_get_info(void)
{
    ...
}
```

### Naming

| What | Style | Example |
|---|---|---|
| Functions | `snake_case`, component first | `battery_get_info()` |
| Free functions | `free_` + component | `free_battery()` |
| Variables and fields | `snake_case` | `energy_full` |
| Macros and constants | `UPPER_SNAKE_CASE` | `MAX_GPUS` |
| Hardware structs | Component name | `CPU`, `BATTERY`, `Network` |
| Other types | `PascalCase` | `SystemHardware` |

### Pointers and Errors

- Compare pointers explicitly: `ptr == NULL`, not `!ptr`. Booleans are used directly: `if (!found)`.
- Check every allocation, and return early on failure.
- Return `NULL` when hardware is missing. Leave a field `NULL` when its value is missing, and print it with `STR_OR_UNK()`.
- Print errors to `stderr` as `error: ...`.

### Headers

- Start with `#pragma once`.
- If the TUI includes the header, wrap its declarations in `extern "C"` behind `#ifdef __cplusplus`, as in `include/cpu.h`.

### Example

```c
RAM *ram_get_info(void)
{
    RAM *ram = calloc(1, sizeof(*ram));
    if (ram == NULL) {
        return NULL;
    }

    char *info = file_read_stripped("/proc/meminfo", NULL, false);
    if (info == NULL) {
        free(ram);
        return NULL;
    }

    ram->total = str_parse_value(info, "MemTotal", "kB");

    free(info);
    return ram;
}
```

## Memory

The project has a zero-leak policy:

- Each hardware struct has a `free_*()` function that frees every string it owns, then the struct. When you add a `char *` field, free it there.
- Use `DEFINE_FREE_ARRAY` for lists of structs.
- Strings returned by `file_read_stripped()`, `sysfs_read_attr_fmt()` and `str_find_value()` belong to the caller.

## Adding a Hardware Component

1. Add `include/<name>.h` with the struct, `<name>_get_info()` and `free_<name>()`. For components with several devices, use `<name>_get_all()` and `sysfs_enumerate()`.
2. Implement it in `src/linux/hardware/<name>.c`, and add the file to `CMakeLists.txt`.
3. Add it to `SystemHardware` and `Config` in `include/util.h`, then to fetching, freeing, plain-text output and option parsing in `src/util.c`.
4. Add `display_<name>()` in `src/display.c` and `<name>_to_json_obj()` in `src/json.c`.
5. Add stubs to `tests/test_support.c`, and the new option to the README.

## Submitting Changes

1. Branch from `master`, using a name like `feat/cpu-times`, `fix/ram-usage` or `refactor/clean`.
2. Build without new warnings, and run the tests. Add tests when you change parsing or shared helpers.
3. Check for memory errors and leaks:

   ```bash
   cmake -B build/asan -DCMAKE_BUILD_TYPE=Debug -DENABLE_TUI=OFF \
       -DCMAKE_C_FLAGS="-Wall -Wextra -fsanitize=address,undefined"
   cmake --build build/asan -j
   ./build/asan/build/hwmonitor --all
   ```

   Or use `valgrind --leak-check=full ./build/build/hwmonitor --all` with the normal build.
4. Write commit messages as `type(scope): summary`, for example `feat(tui): add battery panel`. Common types are `feat`, `fix`, `refactor`, `docs` and `chore`. The scope is optional.
5. Open a pull request against `master` that says what changed and why.
