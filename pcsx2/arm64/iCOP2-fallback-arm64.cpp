// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-3.0+

// Stand-ins for ARMSX2's ARM64 COP2 (VU0 macro mode) and FPU recompilers, which are not ported yet:
// both depend on ARMSX2's EE FPU model (EeFpuModel), which upstream's interpreters do not share.
// COP1 opcodes have no recompile function (R5900OpcodeTables.cpp), and the COP2 entry points below
// fall back to upstream's interpreter, so the EE recompiler never keeps a VF register in a host
// register: the VF residency cache is always empty. Needs proper testing.

#include "arm64/iR5900-arm64.h"
#include "MTVU.h"
#include "SaveState.h"

#include <array>

// ---- COP2 VF residency cache: always empty ----
void cop2VfCacheReset() {}
void cop2VfCacheFlush() {}
Cop2VfCacheState cop2VfCacheGetState()
{
	Cop2VfCacheState state{};
	for (auto& slot : state.slot)
		slot.vf = -1;
	return state;
}
void cop2VfCacheSetState(const Cop2VfCacheState&) {}
bool cop2OpPreservesVfCache(u32) { return false; }

// ---- COP2 clamp constants: never materialized ----
bool cop2ClampConstsValid() { return false; }
void cop2ClampConstsSetValid(bool) {}
void cop2ClampConstsInvalidate() {}

// ---- Generated helper stubs used only by the COP2/FPU recompilers ----
void cop2DynGenModelStubs() {}
void cop2DynGenSyncStubs() {}
void cop2RecWritePackConstants() {}
void fpuDynGenModelStubs() {}

// ---- Instructions whose recompilers live in iCOP2: upstream interpreter fallbacks ----
// Same shape as upstream x86 INTERPRETATE_COP2_FUNC (microVU_Macro.inl): recCall flushes the
// EE state and cycles, then calls the interpreter. VU0 macro functions are global (VUops.cpp).
void VABS();
void VADD();
void VADDA();
void VADDAi();
void VADDAq();
void VADDAw();
void VADDAx();
void VADDAy();
void VADDAz();
void VADDi();
void VADDq();
void VADDw();
void VADDx();
void VADDy();
void VADDz();
void VCLIPw();
void VDIV();
void VFTOI0();
void VFTOI12();
void VFTOI15();
void VFTOI4();
void VIADD();
void VIADDI();
void VIAND();
void VIOR();
void VISUB();
void VITOF0();
void VITOF12();
void VITOF15();
void VITOF4();
void VMADD();
void VMADDA();
void VMADDAi();
void VMADDAq();
void VMADDAw();
void VMADDAx();
void VMADDAy();
void VMADDAz();
void VMADDi();
void VMADDq();
void VMADDw();
void VMADDx();
void VMADDy();
void VMADDz();
void VMAX();
void VMAXi();
void VMAXw();
void VMAXx();
void VMAXy();
void VMAXz();
void VMINI();
void VMINIi();
void VMINIw();
void VMINIx();
void VMINIy();
void VMINIz();
void VMOVE();
void VMR32();
void VMSUB();
void VMSUBA();
void VMSUBAi();
void VMSUBAq();
void VMSUBAw();
void VMSUBAx();
void VMSUBAy();
void VMSUBAz();
void VMSUBi();
void VMSUBq();
void VMSUBw();
void VMSUBx();
void VMSUBy();
void VMSUBz();
void VMUL();
void VMULA();
void VMULAi();
void VMULAq();
void VMULAw();
void VMULAx();
void VMULAy();
void VMULAz();
void VMULi();
void VMULq();
void VMULw();
void VMULx();
void VMULy();
void VMULz();
void VNOP();
void VOPMSUB();
void VOPMULA();
void VRSQRT();
void VSQRT();
void VSUB();
void VSUBA();
void VSUBAi();
void VSUBAq();
void VSUBAw();
void VSUBAx();
void VSUBAy();
void VSUBAz();
void VSUBi();
void VSUBq();
void VSUBw();
void VSUBx();
void VSUBy();
void VSUBz();
void VWAITQ();
void VILWR();
void VISWR();
void VLQD();
void VLQI();
void VMFIR();
void VMTIR();
void VRGET();
void VRINIT();
void VRNEXT();
void VRXOR();
void VSQD();
void VSQI();

namespace R5900::Dynarec::OpcodeImpl
{
	namespace Interp = R5900::Interpreter::OpcodeImpl;

	void recCOP2_QMFC2() { recCall(::QMFC2); }
	void recCOP2_QMTC2() { recCall(::QMTC2); }
	void recCOP2_CFC2() { recCall(::CFC2); }
	void recCOP2_CTC2() { recCall(::CTC2); }

	// LQC2/SQC2: ARMSX2's versions (recVTLB-arm64.cpp) need its conditional VU0 sync from iCOP2;
	// upstream's interpreter syncs VU0 itself.
	void recLQC2() { recCall(Interp::LQC2); }
	void recSQC2() { recCall(Interp::SQC2); }

	void recCOP2_VABS() { recCall(VABS); }
	void recCOP2_VADD() { recCall(VADD); }
	void recCOP2_VADDA() { recCall(VADDA); }
	void recCOP2_VADDAi() { recCall(VADDAi); }
	void recCOP2_VADDAq() { recCall(VADDAq); }
	void recCOP2_VADDAw() { recCall(VADDAw); }
	void recCOP2_VADDAx() { recCall(VADDAx); }
	void recCOP2_VADDAy() { recCall(VADDAy); }
	void recCOP2_VADDAz() { recCall(VADDAz); }
	void recCOP2_VADDi() { recCall(VADDi); }
	void recCOP2_VADDq() { recCall(VADDq); }
	void recCOP2_VADDw() { recCall(VADDw); }
	void recCOP2_VADDx() { recCall(VADDx); }
	void recCOP2_VADDy() { recCall(VADDy); }
	void recCOP2_VADDz() { recCall(VADDz); }
	void recCOP2_VCLIP() { recCall(VCLIPw); }
	void recCOP2_VDIV() { recCall(VDIV); }
	void recCOP2_VFTOI0() { recCall(VFTOI0); }
	void recCOP2_VFTOI12() { recCall(VFTOI12); }
	void recCOP2_VFTOI15() { recCall(VFTOI15); }
	void recCOP2_VFTOI4() { recCall(VFTOI4); }
	void recCOP2_VIADD() { recCall(VIADD); }
	void recCOP2_VIADDI() { recCall(VIADDI); }
	void recCOP2_VIAND() { recCall(VIAND); }
	void recCOP2_VIOR() { recCall(VIOR); }
	void recCOP2_VISUB() { recCall(VISUB); }
	void recCOP2_VITOF0() { recCall(VITOF0); }
	void recCOP2_VITOF12() { recCall(VITOF12); }
	void recCOP2_VITOF15() { recCall(VITOF15); }
	void recCOP2_VITOF4() { recCall(VITOF4); }
	void recCOP2_VMADD() { recCall(VMADD); }
	void recCOP2_VMADDA() { recCall(VMADDA); }
	void recCOP2_VMADDAi() { recCall(VMADDAi); }
	void recCOP2_VMADDAq() { recCall(VMADDAq); }
	void recCOP2_VMADDAw() { recCall(VMADDAw); }
	void recCOP2_VMADDAx() { recCall(VMADDAx); }
	void recCOP2_VMADDAy() { recCall(VMADDAy); }
	void recCOP2_VMADDAz() { recCall(VMADDAz); }
	void recCOP2_VMADDi() { recCall(VMADDi); }
	void recCOP2_VMADDq() { recCall(VMADDq); }
	void recCOP2_VMADDw() { recCall(VMADDw); }
	void recCOP2_VMADDx() { recCall(VMADDx); }
	void recCOP2_VMADDy() { recCall(VMADDy); }
	void recCOP2_VMADDz() { recCall(VMADDz); }
	void recCOP2_VMAX() { recCall(VMAX); }
	void recCOP2_VMAXi() { recCall(VMAXi); }
	void recCOP2_VMAXw() { recCall(VMAXw); }
	void recCOP2_VMAXx() { recCall(VMAXx); }
	void recCOP2_VMAXy() { recCall(VMAXy); }
	void recCOP2_VMAXz() { recCall(VMAXz); }
	void recCOP2_VMINI() { recCall(VMINI); }
	void recCOP2_VMINIi() { recCall(VMINIi); }
	void recCOP2_VMINIw() { recCall(VMINIw); }
	void recCOP2_VMINIx() { recCall(VMINIx); }
	void recCOP2_VMINIy() { recCall(VMINIy); }
	void recCOP2_VMINIz() { recCall(VMINIz); }
	void recCOP2_VMOVE() { recCall(VMOVE); }
	void recCOP2_VMR32() { recCall(VMR32); }
	void recCOP2_VMSUB() { recCall(VMSUB); }
	void recCOP2_VMSUBA() { recCall(VMSUBA); }
	void recCOP2_VMSUBAi() { recCall(VMSUBAi); }
	void recCOP2_VMSUBAq() { recCall(VMSUBAq); }
	void recCOP2_VMSUBAw() { recCall(VMSUBAw); }
	void recCOP2_VMSUBAx() { recCall(VMSUBAx); }
	void recCOP2_VMSUBAy() { recCall(VMSUBAy); }
	void recCOP2_VMSUBAz() { recCall(VMSUBAz); }
	void recCOP2_VMSUBi() { recCall(VMSUBi); }
	void recCOP2_VMSUBq() { recCall(VMSUBq); }
	void recCOP2_VMSUBw() { recCall(VMSUBw); }
	void recCOP2_VMSUBx() { recCall(VMSUBx); }
	void recCOP2_VMSUBy() { recCall(VMSUBy); }
	void recCOP2_VMSUBz() { recCall(VMSUBz); }
	void recCOP2_VMUL() { recCall(VMUL); }
	void recCOP2_VMULA() { recCall(VMULA); }
	void recCOP2_VMULAi() { recCall(VMULAi); }
	void recCOP2_VMULAq() { recCall(VMULAq); }
	void recCOP2_VMULAw() { recCall(VMULAw); }
	void recCOP2_VMULAx() { recCall(VMULAx); }
	void recCOP2_VMULAy() { recCall(VMULAy); }
	void recCOP2_VMULAz() { recCall(VMULAz); }
	void recCOP2_VMULi() { recCall(VMULi); }
	void recCOP2_VMULq() { recCall(VMULq); }
	void recCOP2_VMULw() { recCall(VMULw); }
	void recCOP2_VMULx() { recCall(VMULx); }
	void recCOP2_VMULy() { recCall(VMULy); }
	void recCOP2_VMULz() { recCall(VMULz); }
	void recCOP2_VNOP() { recCall(VNOP); }
	void recCOP2_VOPMSUB() { recCall(VOPMSUB); }
	void recCOP2_VOPMULA() { recCall(VOPMULA); }
	void recCOP2_VRSQRT() { recCall(VRSQRT); }
	void recCOP2_VSQRT() { recCall(VSQRT); }
	void recCOP2_VSUB() { recCall(VSUB); }
	void recCOP2_VSUBA() { recCall(VSUBA); }
	void recCOP2_VSUBAi() { recCall(VSUBAi); }
	void recCOP2_VSUBAq() { recCall(VSUBAq); }
	void recCOP2_VSUBAw() { recCall(VSUBAw); }
	void recCOP2_VSUBAx() { recCall(VSUBAx); }
	void recCOP2_VSUBAy() { recCall(VSUBAy); }
	void recCOP2_VSUBAz() { recCall(VSUBAz); }
	void recCOP2_VSUBi() { recCall(VSUBi); }
	void recCOP2_VSUBq() { recCall(VSUBq); }
	void recCOP2_VSUBw() { recCall(VSUBw); }
	void recCOP2_VSUBx() { recCall(VSUBx); }
	void recCOP2_VSUBy() { recCall(VSUBy); }
	void recCOP2_VSUBz() { recCall(VSUBz); }
	void recCOP2_VWAITQ() { recCall(VWAITQ); }
} // namespace R5900::Dynarec::OpcodeImpl

// Adapters iR5900Misc-arm64.cpp uses to drive the microVU emitter for some macro ops (microVU is
// not ported): plain interpreter calls, with no setup/teardown needed.
void setupMacroOp_arm64(int) {}
void endMacroOp_arm64(int) {}
void mVUmacroEmit_ILWR(int) { recCall(VILWR); }
void mVUmacroEmit_ISWR(int) { recCall(VISWR); }
void mVUmacroEmit_LQD(int) { recCall(VLQD); }
void mVUmacroEmit_LQI(int) { recCall(VLQI); }
void mVUmacroEmit_MFIR(int) { recCall(VMFIR); }
void mVUmacroEmit_MTIR(int) { recCall(VMTIR); }
void mVUmacroEmit_RGET(int) { recCall(VRGET); }
void mVUmacroEmit_RINIT(int) { recCall(VRINIT); }
void mVUmacroEmit_RNEXT(int) { recCall(VRNEXT); }
void mVUmacroEmit_RXOR(int) { recCall(VRXOR); }
void mVUmacroEmit_SQD(int) { recCall(VSQD); }
void mVUmacroEmit_SQI(int) { recCall(VSQI); }

// COP2 flag analysis for COP2FlagHackPass (x86/iR5900Analysis.cpp); architecture-independent,
// copied from upstream x86/ix86-32/iR5900.cpp.
int cop2flags(u32 code)
{
	if (code >> 26 != 022)
		return 0; // not COP2
	if ((code >> 25 & 1) == 0)
		return 0; // a branch or transfer instruction

	switch (code >> 2 & 15)
	{
		case 15:
			switch (code >> 6 & 0x1f)
			{
				case 4: // ITOF*
				case 5: // FTOI*
				case 12: // MOVE MR32
				case 13: // LQI SQI LQD SQD
				case 15: // MTIR MFIR ILWR ISWR
				case 16: // RNEXT RGET RINIT RXOR
					return 0;
				case 7: // MULAq, ABS, MULAi, CLIP
					if ((code & 3) == 1) // ABS
						return 0;
					if ((code & 3) == 3) // CLIP
						return 4;
					return 3;
				case 11: // SUBA, MSUBA, OPMULA, NOP
					if ((code & 3) == 3) // NOP
						return 0;
					return 3;
				case 14: // DIV, SQRT, RSQRT, WAITQ
					if ((code & 3) == 3) // WAITQ
						return 0;
					return 1; // but different timing, ugh
				default:
					break;
			}
			break;
		case 4: // MAXbc
		case 5: // MINbc
		case 12: // IADD, ISUB, IADDI
		case 13: // IAND, IOR
		case 14: // VCALLMS, VCALLMSR
			return 0;
		case 7:
			if ((code & 1) == 1) // MAXi, MINIi
				return 0;
			return 3;
		case 10:
			if ((code & 3) == 3) // MAX
				return 0;
			return 3;
		case 11:
			if ((code & 3) == 3) // MINI
				return 0;
			return 3;
		default:
			break;
	}
	return 3;
}

// Savestate block of the VU JIT state (upstream ARM64 RecStubs): no microVU programs to save.
bool SaveStateBase::vuJITFreeze()
{
	if (IsSaving())
		vu1Thread.WaitVU();

	// Size of two microRegInfo structures (microVU0/1 lpState), so states stay compatible.
	std::array<u8, 96> empty_data{};
	Freeze(empty_data);
	Freeze(empty_data);
	return true;
}
