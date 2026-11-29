// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-3.0+

// Shim for the ARM64 recompilers ported from ARMSX2. ARMSX2 adapts the EE cycle rate at run time
// (EECycleRateController); upstream has the static EmuConfig.Speedhacks.EECycleRate, so every
// query returns it and the bookkeeping hooks are no-ops. Needs proper testing.

#pragma once

#include "common/Pcsx2Types.h"
#include "Config.h"

namespace EECycleRate
{
	inline s8 GetEffective() { return EmuConfig.Speedhacks.EECycleRate; }
	inline s8 GetConfigured() { return EmuConfig.Speedhacks.EECycleRate; }
	inline s8 GetFloor() { return EmuConfig.Speedhacks.EECycleRate; }
	inline void SyncToConfigured() {}
	inline bool ApplyEffective(s8, const char*) { return false; }

	struct TransitionPath
	{
		bool patched = false;
		u64 ticks = 0;
		u32 sites = 0;
		u32 sites_orphaned = 0;
		u32 blocks_invalidated = 0;
		u32 blocks_unpatchable = 0;
		const char* reason = "";
	};

	inline void NoteEePatchPass(const TransitionPath&) {}
	inline void NoteEeRebuildCost(u64) {}
	inline void NoteEeReset() {}
	inline void NoteIopReset() {}
	inline void NoteVuReset(int) {}
	inline void NoteVifReset() {}
} // namespace EECycleRate
