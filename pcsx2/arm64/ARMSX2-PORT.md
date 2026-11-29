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
