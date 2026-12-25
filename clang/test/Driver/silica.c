// Check the dynamic PIE link (-pie, and -rdynamic, which only one has a use for) on amd64-projectsilica-silica.
// RUN: %clang -### %s --target=amd64-projectsilica-silica -pie --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-AMD64-PIE
// RUN: %clang -### %s --target=amd64-projectsilica-silica -rdynamic --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-AMD64-PIE
// CHECK-AMD64-PIE: "-cc1" "-triple" "amd64-projectsilica-silica"
// CHECK-AMD64-PIE-SAME: "-mrelocation-model" "pic" "-pic-level" "2" "-pic-is-pie"
// CHECK-AMD64-PIE-SAME: "-target-cpu" "x86-64-v3"
// CHECK-AMD64-PIE-SAME: "-stack-protector" "2"
// CHECK-AMD64-PIE: ld.lld
// CHECK-AMD64-PIE-SAME: "-m" "elf_x86_64"
// CHECK-AMD64-PIE-SAME: "-z" "max-page-size=4096"
// CHECK-AMD64-PIE-SAME: "-z" "separate-loadable-segments"
// CHECK-AMD64-PIE-SAME: "--eh-frame-hdr"
// CHECK-AMD64-PIE-SAME: "-z" "relro"
// CHECK-AMD64-PIE-SAME: "-pie"
// CHECK-AMD64-PIE-SAME: "-z" "now"
// CHECK-AMD64-PIE-SAME: "-dynamic-linker" "ld-silica.so"
// CHECK-AMD64-PIE-SAME: "[[SYSROOT:[^"]+]]/lib/Scrt1.o"
// CHECK-AMD64-PIE-SAME: "[[SYSROOT]]/lib/crti.o"
// CHECK-AMD64-PIE-NOT: "-lm"
// CHECK-AMD64-PIE-NOT: "-lpthread"
// CHECK-AMD64-PIE-SAME: libclang_rt.builtins.a"
// CHECK-AMD64-PIE-SAME: "-lc"
// CHECK-AMD64-PIE-SAME: "[[SYSROOT]]/lib/crtn.o"

// Check that a program is a static PIE unless it is asked for otherwise:
// Silica has no directory of shared libraries that every program can read.
// RUN: %clang -### %s --target=amd64-projectsilica-silica --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-STATIC-PIE
// RUN: %clang -### %s --target=amd64-projectsilica-silica -static-pie --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-STATIC-PIE
// CHECK-STATIC-PIE: ld.lld
// CHECK-STATIC-PIE-SAME: "-static" "-pie" "--no-dynamic-linker" "-z" "text"
// CHECK-STATIC-PIE-SAME: "[[SYSROOT:[^"]+]]/lib/rcrt1.o"
// CHECK-STATIC-PIE-SAME: "[[SYSROOT]]/lib/crti.o"
// CHECK-STATIC-PIE-SAME: "-lc"
// CHECK-STATIC-PIE-SAME: "[[SYSROOT]]/lib/crtn.o"

// Check C++ driver links libc++, libc++abi, libunwind, compiler-rt, libc, and accepts -stdlib=platform.
// RUN: %clangxx -### %s --target=amd64-projectsilica-silica -stdlib=platform --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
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
// RUN: %clang -### %s --target=aarch64-projectsilica-silica -pie --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-AARCH64
// CHECK-AARCH64: "-cc1" "-triple" "aarch64-projectsilica-silica"
// CHECK-AARCH64: ld.lld
// CHECK-AARCH64-SAME: "-m" "aarch64elf"
// CHECK-AARCH64-SAME: "--fix-cortex-a53-843419"
// CHECK-AARCH64-SAME: "-dynamic-linker" "ld-silica.so"

// Check riscv64-projectsilica-silica sets emulation and forwards --no-relax.
// RUN: %clang -### %s --target=riscv64-projectsilica-silica -mno-relax -pie --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-RISCV64
// CHECK-RISCV64: "-cc1" "-triple" "riscv64-projectsilica-silica"
// CHECK-RISCV64: ld.lld
// CHECK-RISCV64-SAME: "-m" "elf64lriscv"
// CHECK-RISCV64-SAME: "--no-relax"
// CHECK-RISCV64-SAME: "-dynamic-linker" "ld-silica.so"

// Check predefined macros across all Silica architectures (C and C++): __silica__ and __ELF__, never __linux__ or __unix__.
// RUN: %clang -dM -E -x c /dev/null --target=amd64-projectsilica-silica 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-MACROS
// RUN: %clangxx -dM -E -x c++ /dev/null --target=amd64-projectsilica-silica 2>&1 \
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

// RUN: not %clang --target=amd64-unknown-silica -fsyntax-only %s 2>&1 | FileCheck %s --check-prefix=BAD-VENDOR
// RUN: not %clang -cc1 -triple amd64-unknown-silica -fsyntax-only %s 2>&1 | FileCheck %s --check-prefix=BAD-VENDOR
// BAD-VENDOR: error: unknown target triple 'amd64-unknown-silica'

// Silica has only LP64 targets. Check the driver, direct frontend and
// options that would otherwise select a different machine or ABI.
// RUN: not %clang --target=i686-projectsilica-silica -fsyntax-only %s
// RUN: not %clang --target=arm-projectsilica-silica -fsyntax-only %s
// RUN: not %clang --target=riscv32-projectsilica-silica -fsyntax-only %s
// RUN: not %clang --target=amd64-projectsilica-silica -m32 -fsyntax-only %s
// RUN: not %clang --target=amd64-projectsilica-silica -mx32 -fsyntax-only %s
// RUN: not %clang --target=amd64-projectsilica-silica -m16 -fsyntax-only %s
// RUN: not %clang --target=amd64-projectsilica-silica -miamcu -fsyntax-only %s
// RUN: not %clang --target=aarch64-projectsilica-silica -mabi=ilp32 -fsyntax-only %s
// RUN: not %clang --target=riscv64-projectsilica-silica -march=rv32gc -fsyntax-only %s
// RUN: not %clang -cc1 -triple i686-projectsilica-silica -fsyntax-only %s
// RUN: not %clang -cc1 -triple riscv32-projectsilica-silica -fsyntax-only %s
// RUN: not %clang -cc1 -triple amd64-projectsilica-silica-gnux32 -fsyntax-only %s
// RUN: not %clang -cc1as -triple i686-projectsilica-silica -filetype obj -o %t.o %S/Inputs/silica-empty.s
// RUN: not %clang -cc1as -triple riscv32-projectsilica-silica -filetype obj -o %t.o %S/Inputs/silica-empty.s
// RUN: %clang -cc1as -triple amd64-projectsilica-silica -filetype obj -o %t.o %S/Inputs/silica-empty.s
