// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-3.0+

// Shim for the ARM64 EE recompiler ported from ARMSX2: its divergence-trace hooks only exist in
// ARMSX2's test builds, so they are disabled here.

#pragma once

namespace ee_divtrace
{
	inline constexpr bool g_emit_block_hook = false;
} // namespace ee_divtrace

inline void ee_divtrace_jit_block_hook() {}
