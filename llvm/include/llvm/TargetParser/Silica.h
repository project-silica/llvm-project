//===--- Silica.h - Silica target selection ---------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_TARGETPARSER_SILICA_H
#define LLVM_TARGETPARSER_SILICA_H

#include "llvm/TargetParser/Triple.h"

namespace llvm {
inline bool isSilicaTarget(const Triple &T) {
  return T.str() == "amd64-projectsilica-silica" ||
         T.str() == "aarch64-projectsilica-silica" ||
         T.str() == "riscv64-projectsilica-silica";
}
}

#endif
