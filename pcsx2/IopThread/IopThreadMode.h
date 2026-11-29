// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-3.0+

// Shim for the ARM64 recompilers ported from ARMSX2. ARMSX2 can run the IOP on its own thread;
// upstream always runs it inside the EE's event test, which is ARMSX2's IopThreadMode::Off.

#pragma once

#include "common/Pcsx2Types.h"

enum class IopThreadMode : u8
{
	Off, // the IOP runs inside the EE's event test (the only mode upstream has)
	Lockstep,
	Threaded,
};

namespace IopThread
{
	inline IopThreadMode GetMode() { return IopThreadMode::Off; }

	/// Bits of eeFastForwardKind: what jumped the EE's clock because the guest was idle.
	namespace FastForward
	{
		inline constexpr u8 WaitLoop = 1 << 0;
		inline constexpr u8 TimeoutLoop = 1 << 1;
		inline constexpr u8 Interpreter = 1 << 2;
	} // namespace FastForward
} // namespace IopThread

/// Set by the recompiler when it fast-forwards an idle loop (diagnostic only upstream).
extern u8 eeFastForwardKind;
