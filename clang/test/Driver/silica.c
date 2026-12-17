// Check default dynamic PIE link on x86_64-unknown-silica.
// RUN: %clang -### %s --target=x86_64-unknown-silica --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-X86_64-PIE
// CHECK-X86_64-PIE: "-cc1" "-triple" "x86_64-unknown-silica"
// CHECK-X86_64-PIE: "-mrelocation-model" "pic" "-pic-level" "2" "-pic-is-pie"
// CHECK-X86_64-PIE: ld.lld
// CHECK-X86_64-PIE: "-z" "max-page-size=4096"
// CHECK-X86_64-PIE: "-z" "separate-loadable-segments"
// CHECK-X86_64-PIE: "--eh-frame-hdr"
// CHECK-X86_64-PIE: "-pie"
// CHECK-X86_64-PIE: "-z" "now"
// CHECK-X86_64-PIE: "-dynamic-linker" "ld-silica.so"
// CHECK-X86_64-PIE: "[[SYSROOT:[^"]+]]/lib/Scrt1.o"
// CHECK-X86_64-PIE: "[[SYSROOT]]/lib/crti.o"
// CHECK-X86_64-PIE-NOT: "-lm"
// CHECK-X86_64-PIE-NOT: "-lpthread"
// CHECK-X86_64-PIE: libclang_rt.builtins.a"
// CHECK-X86_64-PIE: "-lc"
// CHECK-X86_64-PIE: "[[SYSROOT]]/lib/crtn.o"

// Check Static PIE link (-static-pie).
// RUN: %clang -### %s --target=x86_64-unknown-silica -static-pie --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-STATIC-PIE
// CHECK-STATIC-PIE: "-static" "-pie" "--no-dynamic-linker" "-z" "text"
// CHECK-STATIC-PIE: "[[SYSROOT:[^"]+]]/lib/rcrt1.o"
// CHECK-STATIC-PIE: "[[SYSROOT]]/lib/crti.o"
// CHECK-STATIC-PIE: "-lc"
// CHECK-STATIC-PIE: "[[SYSROOT]]/lib/crtn.o"

// Check C++ driver links libc++, libc++abi, libunwind, compiler-rt, libc.
// RUN: %clangxx -### %s --target=x86_64-unknown-silica --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-CXX
// CHECK-CXX: "-internal-isystem" "[[SYSROOT:[^"]+]]/include/c++/v1"
// CHECK-CXX: "-internal-externc-isystem" "[[SYSROOT]]/include"
// CHECK-CXX-NOT: "/usr/
// CHECK-CXX: "-lc++" "-lc++abi"
// CHECK-CXX: "-lunwind"
// CHECK-CXX: "-lc"

// Check aarch64-unknown-silica adds Cortex-A53 erratum flag and defines __silica__.
// RUN: %clang -### %s --target=aarch64-unknown-silica --sysroot=%S/Inputs/basic_silica_tree 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-AARCH64
// CHECK-AARCH64: "-cc1" "-triple" "aarch64-unknown-silica"
// CHECK-AARCH64: "--fix-cortex-a53-843419"
// CHECK-AARCH64: "-dynamic-linker" "ld-silica.so"

// Check predefined macros: __silica__ and __ELF__, never __linux__ or __unix__.
// RUN: %clang -dM -E -x c /dev/null --target=x86_64-unknown-silica 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CHECK-MACROS
// CHECK-MACROS: #define __ELF__ 1
// CHECK-MACROS: #define __silica__ 1
// CHECK-MACROS-NOT: __linux__
// CHECK-MACROS-NOT: __unix__
// CHECK-MACROS-NOT: _GNU_SOURCE
