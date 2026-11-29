// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-3.0+

// Minimal shim for the ARM64 IOP recompiler ported from ARMSX2. ARMSX2 can run the IOP on its
// own thread and routes EE-side requests through EeBridge; upstream runs the IOP on the EE (CPU)
// thread, so the requests map directly to VMManager. Needs proper testing.

#pragma once

#include "VMManager.h"

namespace EeBridge
{
	/// Called by the IOP recompiler after a fatal guest error (unmapped page, unaligned jump).
	inline void RequestPause()
	{
		VMManager::SetPaused(true);
	}
} // namespace EeBridge
