# Silica LLVM / Clang / LLD / Runtimes Fork

This repository is Silica's fork of `rust-lang/llvm-project` (LLVM 23.1, pinned
to the exact base commit used by `project-silica/rust`), adding genuine first-class
OS support for `Triple::Silica` (`x86_64-projectsilica-silica`, `aarch64-projectsilica-silica`,
`riscv64-projectsilica-silica`).

## What Is Implemented

- **LLVM TargetParser:** `Triple::Silica`, `Triple::isOSSilica()`, ELF default format.
- **Clang TargetInfo:** `SilicaTargetInfo` defining `__silica__` and `__ELF__`
  (never `__linux__`, `__unix__`, or `_GNU_SOURCE`).
- **Clang Driver (`ToolChains/Silica.{h,cpp}`):**
  - Default `ld.lld`, `compiler-rt`, `libunwind`, `libc++`/`libc++abi`.
  - Default Dynamic PIE (`-pie`, `-z now`, `-z separate-loadable-segments`,
    `-z max-page-size=4096`, `--eh-frame-hdr`, `-dynamic-linker ld-silica.so`,
    `Scrt1.o`/`crti.o`/`crtn.o`).
  - Static PIE (`-static-pie` -> `rcrt1.o`, `--no-dynamic-linker`, `-z text`).
  - Static (`-static` -> `crt1.o`) and shared library (`-shared`) modes.
  - Zero dummy `-lm`/`-lpthread`/`-ldl`/`-lrt` archives.
- **Native Runtimes:** `compiler-rt`, `libunwind`, `libcxxabi`, and `libcxx`
  recognize `__silica__` directly (getentropy CSPRNG, pthread API, rune table,
  POSIX locale base API, `__cxa_thread_atexit`, non-executable stack note).
- **Build-System Support (`silica/`):**
  - `silica/cmake/Platform/Silica.cmake` (`CMAKE_SYSTEM_NAME=Silica`)
  - `silica/meson/silica-{x86_64,aarch64}.ini.in` (`system = 'silica'`)
