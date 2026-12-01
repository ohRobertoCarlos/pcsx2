# ARM64 recompilers ported from ARMSX2

Origin: https://github.com/ARMSX2/ARMSX2 (GPL-3.0, same license as PCSX2), commit c727c2d1
(2026-11-28). Copyright stays with the PCSX2 Dev Team and the ARMSX2 contributors.

Ported so far (IOP recompiler pilot):
- arm64/iR3000A-arm64.{cpp,h}, arm64/iR3000Atables-arm64.cpp
- arm64/iCore-arm64.{cpp,h} (register allocator shared with the EE recompiler)
- arm64/AsmHelpers.{cpp,h} (superset of upstream's), arm64/iR5900-arm64.h (declarations used by iCore)
- arm64/BaseblockEx-arm64.h, arm64/BlockLut-arm64.{cpp,h}, arm64/BlockPageIndex-arm64.h
- arm64/RecCrashReport-arm64.{cpp,h}, arm64/RecErrorReport-arm64.{cpp,h}, common/ModuleMap.{cpp,h}

Shims (upstream has no equivalent subsystem): IopThread/EeBridge.h, EECycleRate.h.
Integration: VMManager reserves psxRec and selects it when EmuCore/CPU/Recompiler/EnableIOP is set.

EE recompiler (second step):
- arm64/iR5900*-arm64.cpp, iR5900Analysis.h, iCOP0-arm64.cpp, iMMI-arm64.cpp, recVTLB-arm64.cpp,
  arm64/RecStubs.cpp (fastmem backpatch), R5900IssueModel.{h,cpp}, EeFpuFormat.h (constants)
- At this step iFPU/iFPUd and iCOP2 were left out; iCOP2 and FPU-divunit came later (patches 0013 and
  0014, below). iFPU/iFPUd are still not ported: COP1 has no recompile function on ARM64 and runs on
  upstream's interpreter (arm64/iFPU-fallback-arm64.cpp); they need ARMSX2's relocated FPR format.
- Shims/adaptations: EECycleRate (static EmuConfig.Speedhacks.EECycleRate), IopThread/IopThreadMode.h
  (always Off), ee_divtrace.h (disabled), cpuRegistersPack call-ret/byteRamp fields,
  vtlb_IsUnmappedHandlerID, SyscallReadsOnlyCallNumber (same case labels as upstream's SYSCALL),
  HostSys::DiscardMemory, x86/iR5900Analysis.cpp also built on ARM64, R5900OpcodeTables recompile
  pointers enabled on ARM64.
- Note: ARMSX2's interpreter charges cycles with the same issue model as its recompiler; upstream's
  interpreter does not, so interpreted fallbacks can time differently from ARMSX2.

## microVU (patch 0013)
- Files: `microVU*-arm64.*`, `vuaot/` (built, hooks null), `FPU-divunit-arm64.*`, `VuFmacFlags-arm64.h`,
  `EeFpuModelCall-arm64.h`; headers `EeFpuModel.h`, `VuEfuModel.h`, `VuMulBand.h`, `VU1Trace.h`,
  `vu_capture.h`, `microVU_Divtrace.*` as in ARMSX2.
- `EeFpuModel.cpp` / `VuEfuModel.cpp`: numeric part of ARMSX2's FPU.cpp / VUops.cpp, outside the
  interpreters (helpers in namespace `EeFpuModelDetail`).
- Implicit contracts: `EEFPU_MODEL_CALL` (preserve_all) on every model entry point; VU1 data memory
  at a fixed distance after `vuRegs` (`VuStateStore`, `kVU1MemFromState`).
- Not taken: ARMSX2's MTVU.cpp/Gif_Unit.h changes (perf/tests only), VIWrites (interpreter only),
  exact mode, vu-aot and the on-disk program cache (config shims return off).
- COP2 macro mode: at this step still interpreter calls; ported with iCOP2 in patch 0014 (below).

## iCOP2 (patch 0014)
- `iCOP2-arm64.cpp` from ARMSX2: COP2 macro mode (VU0 ops issued by the EE), QMFC2/QMTC2/CFC2/CTC2,
  with the microVU emitters (`mVUmacroEmit_*` now enabled) and ARMSX2's LQC2/SQC2 in recVTLB.
- Implicit contract: `EeCop2RecState cop2Rec` inside `cpuRegistersPack` (between the call-ret ring and
  `byteRamp`), reached from emitted code as `[RSTATE, #imm]`.
- `iFPU-fallback-arm64.cpp` keeps only the FPU stub: COP1 stays on upstream's interpreter.
- `recEeExecuteBlock` (harness entry) also built on Android (`EMBERSX_EE_HARNESS_HOOK`): one bool test
  in recEventTest. Used by the differential harness (tests/arm64 in the app repo).
