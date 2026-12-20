# REQUIRES: x86-registered-target, riscv-registered-target
# RUN: not llvm-mc -triple=i686-projectsilica-silica -filetype=obj %s -o %t.o 2>&1 | FileCheck %s
# RUN: not llvm-mc -triple=riscv32-projectsilica-silica -filetype=obj %s -o %t.o 2>&1 | FileCheck %s
# RUN: not llvm-mc -triple=amd64-projectsilica-silica -arch=riscv32 -filetype=obj %s -o %t.o 2>&1 | FileCheck %s --check-prefix=OVERRIDE
# RUN: llvm-mc -triple=amd64-projectsilica-silica -filetype=obj %s -o %t.o
# CHECK: unable to get target
# OVERRIDE: incompatible with Silica
.text
