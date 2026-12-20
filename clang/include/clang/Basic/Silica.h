//===--- Silica.h - Silica target selection ---------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_CLANG_BASIC_SILICA_H
#define LLVM_CLANG_BASIC_SILICA_H

#include "llvm/TargetParser/Triple.h"

namespace clang {
// Check the spelling as well as the machine. An ISA alias or an environment
// suffix can select a different ABI or a different runtime directory.
inline bool isSilicaTarget(const llvm::Triple &T) {
  return T.str() == "amd64-projectsilica-silica" ||
         T.str() == "aarch64-projectsilica-silica" ||
         T.str() == "riscv64-projectsilica-silica";
}
} // namespace clang

#endif
