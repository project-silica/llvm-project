# Building for aarch64-projectsilica-silica with the compiler and the C library that
# os/tools/toolchain.sh makes. Given as CMAKE_TOOLCHAIN_FILE.
#
# What a check asks for is linked as any program is: a function or library
# that is not there is not found.
get_filename_component(_WS "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)
list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}")

set(CMAKE_SYSTEM_NAME Silica)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

foreach(_LANG C CXX ASM)
  set(CMAKE_${_LANG}_COMPILER_TARGET aarch64-projectsilica-silica)
  set(CMAKE_${_LANG}_FLAGS_INIT "-march=armv8-a -fPIC")
endforeach()
set(SILICA_LLVM_BIN "${_WS}/target/llvm-silica/bin" CACHE PATH "Silica LLVM executables")
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES SILICA_LLVM_BIN)
set(CMAKE_C_COMPILER "${SILICA_LLVM_BIN}/clang")
set(CMAKE_CXX_COMPILER "${SILICA_LLVM_BIN}/clang++")
set(CMAKE_ASM_COMPILER "${SILICA_LLVM_BIN}/clang")
set(CMAKE_AR "${SILICA_LLVM_BIN}/llvm-ar" CACHE FILEPATH "" FORCE)
set(CMAKE_RANLIB "${SILICA_LLVM_BIN}/llvm-ranlib" CACHE FILEPATH "" FORCE)
set(CMAKE_SYSROOT "${_WS}/target/sysroot-aarch64-projectsilica-silica")
