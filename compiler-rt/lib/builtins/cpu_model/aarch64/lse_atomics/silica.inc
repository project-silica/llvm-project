extern void __silica_cpu_features(unsigned long long out[4])
    __attribute__((weak));

static void CONSTRUCTOR_ATTRIBUTE init_have_lse_atomics(void) {
  if (!__silica_cpu_features)
    return;
  unsigned long long f[4] = {0, 0, 0, 0};
  __silica_cpu_features(f);
  __aarch64_have_lse_atomics = ((f[0] >> 20) & 0xFULL) >= 2ULL;
}
