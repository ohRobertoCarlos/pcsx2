// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-3.0+

// Stand-in for ARMSX2's ARM64 FPU (COP1) recompiler, which is not ported: it keeps the EE FPRs in
// ARMSX2's relocated double format (EeFpuFormat.h), which upstream's FPU interpreter does not share.
// COP1 opcodes have no recompile function on ARM64 (R5900OpcodeTables.cpp), so the EE recompiler
// calls upstream's interpreter for them. COP2 (VU0 macro mode) is ARMSX2's iCOP2-arm64.cpp.

#include "arm64/iR5900-arm64.h"

// Generated FPU model stubs (EEFPU_MODEL_CALL trampolines) used only by the FPU recompiler.
void fpuDynGenModelStubs() {}
