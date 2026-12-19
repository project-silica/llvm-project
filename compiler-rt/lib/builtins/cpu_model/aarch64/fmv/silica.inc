extern void __silica_cpu_features(unsigned long long out[4])
    __attribute__((weak));

void __init_cpu_features_resolver(unsigned long hwcap,
                                  const __ifunc_arg_t *arg) {
  (void)hwcap;
  (void)arg;
  if (__atomic_load_n(&__aarch64_cpu_features.features, __ATOMIC_RELAXED))
    return;
  unsigned long long feat = 0;
#define setCPUFeature(F) feat |= 1ULL << F
  if (__silica_cpu_features) {
    unsigned long long f[4] = {0, 0, 0, 0};
    __silica_cpu_features(f);
    unsigned long long isar0 = f[0];
    unsigned long long isar1 = f[1];
    unsigned long long pfr0 = f[2];
    unsigned long long pfr1 = f[3];

    unsigned aes = (unsigned)((isar0 >> 4) & 0xFULL);
    unsigned sha2 = (unsigned)((isar0 >> 12) & 0xFULL);
    unsigned crc32 = (unsigned)((isar0 >> 16) & 0xFULL);
    unsigned atomic = (unsigned)((isar0 >> 20) & 0xFULL);
    unsigned rdm = (unsigned)((isar0 >> 28) & 0xFULL);
    unsigned sha3 = (unsigned)((isar0 >> 32) & 0xFULL);
    unsigned sm4 = (unsigned)((isar0 >> 40) & 0xFULL);
    unsigned dp = (unsigned)((isar0 >> 44) & 0xFULL);
    unsigned fhm = (unsigned)((isar0 >> 48) & 0xFULL);
    unsigned ts = (unsigned)((isar0 >> 52) & 0xFULL);
    unsigned rndr = (unsigned)((isar0 >> 60) & 0xFULL);

    unsigned dpb = (unsigned)(isar1 & 0xFULL);
    unsigned jscvt = (unsigned)((isar1 >> 12) & 0xFULL);
    unsigned fcma = (unsigned)((isar1 >> 16) & 0xFULL);
    unsigned lrcpc = (unsigned)((isar1 >> 20) & 0xFULL);
    unsigned frintts = (unsigned)((isar1 >> 32) & 0xFULL);
    unsigned sb = (unsigned)((isar1 >> 36) & 0xFULL);
    unsigned bf16 = (unsigned)((isar1 >> 44) & 0xFULL);
    unsigned i8mm = (unsigned)((isar1 >> 52) & 0xFULL);

    unsigned fp = (unsigned)((pfr0 >> 16) & 0xFULL);
    unsigned asimd = (unsigned)((pfr0 >> 20) & 0xFULL);
    unsigned sve = (unsigned)((pfr0 >> 32) & 0xFULL);
    unsigned dit = (unsigned)((pfr0 >> 48) & 0xFULL);

    unsigned bti = (unsigned)(pfr1 & 0xFULL);
    unsigned ssbs = (unsigned)((pfr1 >> 4) & 0xFULL);
    unsigned mte = (unsigned)((pfr1 >> 8) & 0xFULL);

    if (fp != 0xFU) {
      setCPUFeature(FEAT_FP);
      if (fp >= 1U)
        setCPUFeature(FEAT_FP16);
    }
    if (asimd != 0xFU)
      setCPUFeature(FEAT_SIMD);
    if (aes >= 2U)
      setCPUFeature(FEAT_PMULL);
    if (sha2 >= 1U)
      setCPUFeature(FEAT_SHA2);
    if (crc32 >= 1U)
      setCPUFeature(FEAT_CRC);
    if (atomic >= 2U)
      setCPUFeature(FEAT_LSE);
    if (rdm >= 1U)
      setCPUFeature(FEAT_RDM);
    if (sha3 >= 1U)
      setCPUFeature(FEAT_SHA3);
    if (sm4 >= 1U)
      setCPUFeature(FEAT_SM4);
    if (dp >= 1U)
      setCPUFeature(FEAT_DOTPROD);
    if (fhm >= 1U)
      setCPUFeature(FEAT_FP16FML);
    if (ts >= 1U) {
      setCPUFeature(FEAT_FLAGM);
      if (ts >= 2U)
        setCPUFeature(FEAT_FLAGM2);
    }
    if (rndr >= 1U)
      setCPUFeature(FEAT_RNG);
    if (dpb >= 1U) {
      setCPUFeature(FEAT_DPB);
      if (dpb >= 2U)
        setCPUFeature(FEAT_DPB2);
    }
    if (jscvt >= 1U)
      setCPUFeature(FEAT_JSCVT);
    if (fcma >= 1U)
      setCPUFeature(FEAT_FCMA);
    if (lrcpc >= 1U) {
      setCPUFeature(FEAT_RCPC);
      if (lrcpc >= 2U)
        setCPUFeature(FEAT_RCPC2);
    }
    if (frintts >= 1U)
      setCPUFeature(FEAT_FRINTTS);
    if (sb >= 1U)
      setCPUFeature(FEAT_SB);
    if (bf16 >= 1U)
      setCPUFeature(FEAT_BF16);
    if (i8mm >= 1U)
      setCPUFeature(FEAT_I8MM);
    if (sve >= 1U)
      setCPUFeature(FEAT_SVE);
    if (dit >= 1U)
      setCPUFeature(FEAT_DIT);
    if (bti >= 1U)
      setCPUFeature(FEAT_BTI);
    if (ssbs >= 2U)
      setCPUFeature(FEAT_SSBS2);
    if (mte >= 2U)
      setCPUFeature(FEAT_MEMTAG2);
  }
  setCPUFeature(FEAT_INIT);
#undef setCPUFeature
  __atomic_store_n(&__aarch64_cpu_features.features, feat, __ATOMIC_RELAXED);
}

void CONSTRUCTOR_ATTRIBUTE __init_cpu_features(void) {
  if (__atomic_load_n(&__aarch64_cpu_features.features, __ATOMIC_RELAXED))
    return;
  __init_cpu_features_resolver(0, 0);
}
