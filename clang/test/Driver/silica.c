// Check default dynamic PIE link on x86_64-projectsilica-silica.
// RUN: %clang -### %s --target=x86_64-projectsilica-silica --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-X86_64-PIE
// CHECK-X86_64-PIE: "-cc1" "-triple" "x86_64-projectsilica-silica"
// CHECK-X86_64-PIE-SAME: "-mrelocation-model" "pic" "-pic-level" "2" "-pic-is-pie"
// CHECK-X86_64-PIE-SAME: "-target-cpu" "x86-64-v3"
// CHECK-X86_64-PIE-SAME: "-stack-protector" "2"
// CHECK-X86_64-PIE: ld.lld
// CHECK-X86_64-PIE-SAME: "-m" "elf_x86_64"
// CHECK-X86_64-PIE-SAME: "-z" "max-page-size=4096"
// CHECK-X86_64-PIE-SAME: "-z" "separate-loadable-segments"
// CHECK-X86_64-PIE-SAME: "--eh-frame-hdr"
// CHECK-X86_64-PIE-SAME: "-z" "relro"
// CHECK-X86_64-PIE-SAME: "-pie"
// CHECK-X86_64-PIE-SAME: "-z" "now"
// CHECK-X86_64-PIE-SAME: "-dynamic-linker" "ld-silica.so"
// CHECK-X86_64-PIE-SAME: "[[SYSROOT:[^"]+]]/lib/Scrt1.o"
// CHECK-X86_64-PIE-SAME: "[[SYSROOT]]/lib/crti.o"
// CHECK-X86_64-PIE-NOT: "-lm"
// CHECK-X86_64-PIE-NOT: "-lpthread"
// CHECK-X86_64-PIE-SAME: libclang_rt.builtins.a"
// CHECK-X86_64-PIE-SAME: "-lc"
// CHECK-X86_64-PIE-SAME: "[[SYSROOT]]/lib/crtn.o"

// Check Static PIE link (-static-pie).
// RUN: %clang -### %s --target=x86_64-projectsilica-silica -static-pie --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-STATIC-PIE
// CHECK-STATIC-PIE: ld.lld
// CHECK-STATIC-PIE-SAME: "-static" "-pie" "--no-dynamic-linker" "-z" "text"
// CHECK-STATIC-PIE-SAME: "[[SYSROOT:[^"]+]]/lib/rcrt1.o"
// CHECK-STATIC-PIE-SAME: "[[SYSROOT]]/lib/crti.o"
// CHECK-STATIC-PIE-SAME: "-lc"
// CHECK-STATIC-PIE-SAME: "[[SYSROOT]]/lib/crtn.o"

// Check C++ driver links libc++, libc++abi, libunwind, compiler-rt, libc, and accepts -stdlib=platform.
// RUN: %clangxx -### %s --target=x86_64-projectsilica-silica -stdlib=platform --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-CXX
// CHECK-CXX: "-cc1"
// CHECK-CXX-SAME: "-internal-isystem" "[[SYSROOT:[^"]+]]/include/c++/v1"
// CHECK-CXX-SAME: "-internal-externc-isystem" "[[SYSROOT]]/include"
// CHECK-CXX-NOT: "/usr/
// CHECK-CXX: ld.lld
// CHECK-CXX-SAME: "-lc++" "-lc++abi"
// CHECK-CXX-SAME: "-lunwind"
// CHECK-CXX-SAME: "-lc"

// Check aarch64-projectsilica-silica sets emulation, Cortex-A53 erratum flag, and dynamic linker.
// RUN: %clang -### %s --target=aarch64-projectsilica-silica --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-AARCH64
// CHECK-AARCH64: "-cc1" "-triple" "aarch64-projectsilica-silica"
// CHECK-AARCH64: ld.lld
// CHECK-AARCH64-SAME: "-m" "aarch64elf"
// CHECK-AARCH64-SAME: "--fix-cortex-a53-843419"
// CHECK-AARCH64-SAME: "-dynamic-linker" "ld-silica.so"

// Check riscv64-projectsilica-silica sets emulation and forwards --no-relax.
// RUN: %clang -### %s --target=riscv64-projectsilica-silica -mno-relax --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-RISCV64
// CHECK-RISCV64: "-cc1" "-triple" "riscv64-projectsilica-silica"
// CHECK-RISCV64: ld.lld
// CHECK-RISCV64-SAME: "-m" "elf64lriscv"
// CHECK-RISCV64-SAME: "--no-relax"
// CHECK-RISCV64-SAME: "-dynamic-linker" "ld-silica.so"

// Check predefined macros across all Silica architectures (C and C++): __silica__ and __ELF__, never __linux__ or __unix__.
// RUN: %clang -dM -E -x c /dev/null --target=x86_64-projectsilica-silica 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-MACROS
// RUN: %clangxx -dM -E -x c++ /dev/null --target=x86_64-projectsilica-silica 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-MACROS
// RUN: %clang -dM -E -x c /dev/null --target=aarch64-projectsilica-silica 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-MACROS
// RUN: %clang -dM -E -x c /dev/null --target=riscv64-projectsilica-silica 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-MACROS
// CHECK-MACROS: #define __ELF__ 1
// CHECK-MACROS: #define __silica__ 1
// CHECK-MACROS-NOT: __linux__
// CHECK-MACROS-NOT: __unix__
// CHECK-MACROS-NOT: __gnu_linux__
// CHECK-MACROS-NOT: _GNU_SOURCE

// RUN: not %clang --target=x86_64-unknown-silica -fsyntax-only %s 2>&1 | FileCheck %s --check-prefix=BAD-VENDOR
// RUN: not %clang -cc1 -triple x86_64-unknown-silica -fsyntax-only %s 2>&1 | FileCheck %s --check-prefix=BAD-VENDOR
// BAD-VENDOR: error: unknown target triple 'x86_64-unknown-silica'
