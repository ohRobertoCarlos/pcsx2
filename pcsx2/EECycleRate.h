// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-3.0+

// Minimal shim for the ARM64 IOP recompiler ported from ARMSX2: ARMSX2's adaptive EE cycle-rate
// model is not part of upstream, so its hooks are no-ops here.

#pragma once

namespace EECycleRate
{
	inline void NoteIopReset() {}
} // namespace EECycleRate
