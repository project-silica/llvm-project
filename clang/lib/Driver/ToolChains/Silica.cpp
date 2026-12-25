//===--- Silica.cpp - Silica ToolChain Implementations ----------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "Silica.h"
#include "clang/Config/config.h"
#include "clang/Driver/CommonArgs.h"
#include "clang/Driver/Compilation.h"
#include "clang/Driver/Driver.h"
#include "clang/Options/Options.h"
#include "llvm/Option/ArgList.h"
#include "llvm/Support/Path.h"
#include "llvm/Support/VirtualFileSystem.h"
#include <string>

using namespace clang::driver;
using namespace clang::driver::toolchains;
using namespace clang::driver::tools;
using namespace clang;
using namespace llvm::opt;

void tools::silica::Linker::ConstructJob(Compilation &C, const JobAction &JA,
                                         const InputInfo &Output,
                                         const InputInfoList &Inputs,
                                         const ArgList &Args,
                                         const char *LinkingOutput) const {
  const auto &TC = static_cast<const Silica &>(getToolChain());
  const Driver &D = TC.getDriver();
  const llvm::Triple &Triple = TC.getEffectiveTriple();

  const bool IsRelocatable = Args.hasArg(options::OPT_r);
  const bool IsShared = Args.hasArg(options::OPT_shared);
  const bool HasStatic = Args.hasArg(options::OPT_static);
  const bool HasStaticPIE = Args.hasArg(options::OPT_static_pie);
  const bool HasPieArg = Args.hasArg(options::OPT_pie);
  const bool HasNoPieArg = Args.hasArg(options::OPT_no_pie, options::OPT_nopie);
  // A program carries what it needs unless it is asked to be linked against
  // shared libraries: there is no directory of them that every program can
  // read, so such a program starts only where its parent hands them to it.
  const bool AsksForDynamic =
      HasPieArg || HasNoPieArg || Args.hasArg(options::OPT_rdynamic);
  const bool IsStaticPIE =
      HasStaticPIE || (HasStatic && HasPieArg) ||
      (!HasStatic && !IsShared && !IsRelocatable && !AsksForDynamic);
  const bool IsStatic = HasStatic && !IsStaticPIE;
  const bool IsPIE =
      !IsShared && !IsRelocatable && !IsStatic &&
      (IsStaticPIE || HasPieArg || (!HasNoPieArg && TC.isPIEDefault(Args)));

  ArgStringList CmdArgs;

  Args.ClaimAllArgs(options::OPT_g_Group);
  Args.ClaimAllArgs(options::OPT_emit_llvm);
  Args.ClaimAllArgs(options::OPT_w);

  switch (Triple.getArch()) {
  case llvm::Triple::x86_64:
    CmdArgs.push_back("-m");
    CmdArgs.push_back("elf_x86_64");
    break;
  case llvm::Triple::aarch64:
    CmdArgs.push_back("-m");
    CmdArgs.push_back("aarch64elf");
    break;
  case llvm::Triple::riscv64:
    CmdArgs.push_back("-m");
    CmdArgs.push_back("elf64lriscv");
    break;
  default:
    break;
  }

  CmdArgs.push_back("-z");
  CmdArgs.push_back("max-page-size=4096");
  CmdArgs.push_back("-z");
  CmdArgs.push_back("separate-loadable-segments");

  if (!IsRelocatable) {
    CmdArgs.push_back("--eh-frame-hdr");
    CmdArgs.push_back("--build-id");
    CmdArgs.push_back("--hash-style=gnu");
    CmdArgs.push_back("-z");
    CmdArgs.push_back("relro");
  }

  if (Triple.isAArch64()) {
    std::string CPU = getCPUName(D, Args, Triple);
    if (Args.hasFlag(options::OPT_mfix_cortex_a53_843419,
                     options::OPT_mno_fix_cortex_a53_843419, true) &&
        (CPU.empty() || CPU == "generic" || CPU == "cortex-a53"))
      CmdArgs.push_back("--fix-cortex-a53-843419");
  }

  if (Triple.isRISCV64() &&
      !Args.hasFlag(options::OPT_mrelax, options::OPT_mno_relax, true))
    CmdArgs.push_back("--no-relax");

  std::string SysRoot = TC.computeSysRoot();
  if (!SysRoot.empty())
    CmdArgs.push_back(Args.MakeArgString("--sysroot=" + SysRoot));

  if (IsRelocatable) {
    CmdArgs.push_back("-r");
  } else if (IsShared) {
    CmdArgs.push_back("-shared");
    CmdArgs.push_back("-z");
    CmdArgs.push_back("now");
  } else if (IsStaticPIE) {
    CmdArgs.push_back("-static");
    CmdArgs.push_back("-pie");
    CmdArgs.push_back("--no-dynamic-linker");
    CmdArgs.push_back("-z");
    CmdArgs.push_back("text");
  } else if (IsStatic) {
    CmdArgs.push_back("-static");
  } else {
    if (IsPIE)
      CmdArgs.push_back("-pie");
    CmdArgs.push_back("-z");
    CmdArgs.push_back("now");
    if (Args.hasArg(options::OPT_rdynamic))
      CmdArgs.push_back("-export-dynamic");
    CmdArgs.push_back("-dynamic-linker");
    CmdArgs.push_back(Args.MakeArgString(TC.getDynamicLinker(Args)));
  }

  assert((Output.isFilename() || Output.isNothing()) && "Invalid output.");
  if (Output.isFilename()) {
    CmdArgs.push_back("-o");
    CmdArgs.push_back(Output.getFilename());
  }

  const bool HasNoStdLib = Args.hasArg(options::OPT_nostdlib, options::OPT_r);
  const bool HasNoStartFiles = Args.hasArg(options::OPT_nostartfiles);
  const bool HasNoDefaultLibs = Args.hasArg(options::OPT_nodefaultlibs);
  const bool HasNoLibC = Args.hasArg(options::OPT_nolibc);
  const bool HasNoStdLibXX = Args.hasArg(options::OPT_nostdlibxx);

  const bool ShouldLinkStartFiles = !HasNoStartFiles && !HasNoStdLib;
  const bool ShouldLinkDefaultLibs = !HasNoDefaultLibs && !HasNoStdLib;

  if (ShouldLinkStartFiles) {
    if (!IsShared) {
      const char *Crt1 = IsStaticPIE ? "rcrt1.o"
                         : IsPIE     ? "Scrt1.o"
                                     : "crt1.o";
      CmdArgs.push_back(Args.MakeArgString(TC.GetFilePath(Crt1)));
    }
    CmdArgs.push_back(Args.MakeArgString(TC.GetFilePath("crti.o")));
  }

  Args.addAllArgs(CmdArgs, {options::OPT_L, options::OPT_u});
  TC.AddFilePathLibArgs(Args, CmdArgs);

  if (auto LTO = TC.getLTOMode(Args); LTO != LTOK_None)
    addLTOOptions(TC, Args, CmdArgs, Output, Inputs, LTO == LTOK_Thin);

  Args.addAllArgs(CmdArgs, {options::OPT_T_Group, options::OPT_s,
                            options::OPT_t});
  addLinkerCompressDebugSectionsOption(TC, Args, CmdArgs);
  AddLinkerInputs(TC, Inputs, Args, CmdArgs, JA);

  // Claim -stdlib= and -pthread so Clang does not warn on C links.
  Args.ClaimAllArgs(options::OPT_stdlib_EQ);
  Args.ClaimAllArgs(options::OPT_pthread);
  Args.ClaimAllArgs(options::OPT_pthreads);

  if (ShouldLinkDefaultLibs) {
    if (D.CCCIsCXX() && !HasNoStdLibXX && TC.ShouldLinkCXXStdlib(Args)) {
      bool OnlyLibcxxStatic = Args.hasArg(options::OPT_static_libstdcxx) &&
                              !IsStatic && !IsStaticPIE;
      CmdArgs.push_back("--push-state");
      CmdArgs.push_back("--as-needed");
      if (OnlyLibcxxStatic)
        CmdArgs.push_back("-Bstatic");
      TC.AddCXXStdlibLibArgs(Args, CmdArgs);
      if (OnlyLibcxxStatic)
        CmdArgs.push_back("-Bdynamic");
      CmdArgs.push_back("--pop-state");
    }

    // compiler-rt builtins + libunwind
    AddRunTimeLibs(TC, D, CmdArgs, Args);

    if (!HasNoLibC)
      CmdArgs.push_back("-lc");
  }

  if (ShouldLinkStartFiles)
    CmdArgs.push_back(Args.MakeArgString(TC.GetFilePath("crtn.o")));

  const char *Exec = Args.MakeArgString(TC.GetLinkerPath());
  C.addCommand(std::make_unique<Command>(JA, *this,
                                         ResponseFileSupport::AtFileCurCP(),
                                         Exec, CmdArgs, Inputs, Output));
}

Silica::Silica(const Driver &D, const llvm::Triple &Triple, const ArgList &Args)
    : Generic_ELF(D, Triple, Args) {
  std::string SysRoot = computeSysRoot();
  if (!SysRoot.empty()) {
    SmallString<128> LibPath(SysRoot);
    llvm::sys::path::append(LibPath, "lib");
    getFilePaths().push_back(std::string(LibPath));
  }
}

std::string Silica::computeSysRoot() const {
  const Driver &D = getDriver();
  if (!D.SysRoot.empty())
    return D.SysRoot;

  SmallString<128> DefaultSysRoot(D.Dir);
  llvm::sys::path::append(DefaultSysRoot, "..", "sysroot", getTripleString());
  if (getVFS().exists(DefaultSysRoot))
    return std::string(DefaultSysRoot);

  return std::string();
}

Tool *Silica::buildLinker() const { return new tools::silica::Linker(*this); }

ToolChain::RuntimeLibType Silica::GetRuntimeLibType(const ArgList &Args) const {
  if (Arg *A = Args.getLastArg(options::OPT_rtlib_EQ)) {
    StringRef Value = A->getValue();
    if (Value != "compiler-rt" && Value != "platform")
      getDriver().Diag(clang::diag::err_drv_unsupported_rtlib_for_platform)
          << Value << "Silica";
  }
  return ToolChain::RLT_CompilerRT;
}

ToolChain::CXXStdlibType Silica::GetCXXStdlibType(const ArgList &Args) const {
  if (Arg *A = Args.getLastArg(options::OPT_stdlib_EQ)) {
    StringRef Value = A->getValue();
    if (Value != "libc++" && Value != "platform")
      getDriver().Diag(diag::err_drv_invalid_stdlib_name)
          << A->getAsString(Args);
  }
  return ToolChain::CST_Libcxx;
}

ToolChain::UnwindLibType Silica::GetUnwindLibType(const ArgList &Args) const {
  if (Arg *A = Args.getLastArg(options::OPT_unwindlib_EQ)) {
    StringRef Value = A->getValue();
    if (Value == "none")
      return ToolChain::UNW_None;
    if (Value != "libunwind" && Value != "platform")
      getDriver().Diag(diag::err_drv_unsupported_unwind_for_platform)
          << Value << "Silica";
  }
  return ToolChain::UNW_CompilerRT;
}

void Silica::AddClangSystemIncludeArgs(const ArgList &DriverArgs,
                                       ArgStringList &CC1Args) const {
  const Driver &D = getDriver();
  if (DriverArgs.hasArg(options::OPT_nostdinc))
    return;

  if (!DriverArgs.hasArg(options::OPT_nobuiltininc)) {
    SmallString<128> P(D.ResourceDir);
    llvm::sys::path::append(P, "include");
    addSystemInclude(DriverArgs, CC1Args, P);
  }

  if (DriverArgs.hasArg(options::OPT_nostdlibinc))
    return;

  std::string SysRoot = computeSysRoot();
  if (!SysRoot.empty()) {
    SmallString<128> P(SysRoot);
    llvm::sys::path::append(P, "include");
    addExternCSystemInclude(DriverArgs, CC1Args, P.str());
  }
}

void Silica::AddClangCXXStdlibIncludeArgs(const ArgList &DriverArgs,
                                          ArgStringList &CC1Args) const {
  if (DriverArgs.hasArg(options::OPT_nostdinc, options::OPT_nostdlibinc,
                        options::OPT_nostdincxx))
    return;

  auto TryAddLibcxx = [&](StringRef IncludeRoot) -> bool {
    std::string Version = detectLibcxxVersion(IncludeRoot);
    if (Version.empty())
      return false;

    SmallString<128> TargetDir(IncludeRoot);
    llvm::sys::path::append(TargetDir, getTripleString(), "c++", Version);
    if (getVFS().exists(TargetDir))
      addSystemInclude(DriverArgs, CC1Args, TargetDir);

    SmallString<128> GenericDir(IncludeRoot);
    llvm::sys::path::append(GenericDir, "c++", Version);
    addSystemInclude(DriverArgs, CC1Args, GenericDir);
    return true;
  };

  std::string SysRoot = computeSysRoot();
  if (!SysRoot.empty()) {
    SmallString<128> P(SysRoot);
    llvm::sys::path::append(P, "include");
    TryAddLibcxx(P);
  }
}

void Silica::AddCXXStdlibLibArgs(const ArgList &Args,
                                 ArgStringList &CmdArgs) const {
  CmdArgs.push_back("-lc++");
  CmdArgs.push_back("-lc++abi");
  if (Args.hasArg(options::OPT_fexperimental_library))
    CmdArgs.push_back("-lc++experimental");
}
