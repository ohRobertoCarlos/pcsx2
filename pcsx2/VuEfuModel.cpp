// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-3.0+

// The VU EFU in bits (VuEfuModel.h) and the multiplier's out-of-line deficit band (VuMulBand.h),
// which the ARM64 microVU calls.
//
// EmberSX port: extracted from ARMSX2's VUops.cpp (GPL-3.0), where it sits beside the VU
// interpreter; the upstream VU interpreter is left unchanged.
// Needs proper testing against the interpreter (differential harness).

#include "common/Pcsx2Defs.h"
#include "EeFpuModel.h"
#include "VuEfuModel.h"
#include "VuMulBand.h"

namespace EeFpuModelDetail
{
EEFPU_MODEL_CALL bool eeMulOneUlpLow(u32 fs, u32 ft);
}

VuMulBandSlot g_vuMulBand[2];

// Applies eeMulRound's guards and then the multiply array, lane by lane.
//
// A lane is skipped when the emitted model has already decided it correctly:
// that is when the product's biased exponent is at least 48 and the exact
// 48-bit mantissa product has no bits below the result's last bit, because the
// predicate over ft's mantissa agrees with the array exactly there. Every other
// lane is one of the two cases VuMulBand.h describes.
EEFPU_MODEL_CALL void vuMulShortTailBandLanes(const u32* fs, const u32* ft, u32* product)
{
	for (int lane = 0; lane < 4; lane++)
	{
		const u32 a = fs[lane];
		const u32 b = ft[lane];
		const u32 w = product[lane];
		const u32 exp = w & 0x7F800000u;
		if ((a & 0x7F800000u) == 0 || (b & 0x7F800000u) == 0)
			continue;
		if (exp == 0 || exp == 0x7F800000u || (w & 0x7FFFFFFFu) == 0x00800000u)
			continue;
		const u64 ma = 0x800000u | (a & 0x7FFFFFu);
		const u64 mb = 0x800000u | (b & 0x7FFFFFu);
		const u64 exact = ma * mb;
		const int k = (exact >> 47) ? 24 : 23;
		if ((exp >> 23) >= 48u && (exact & ((1ull << k) - 1u)) == 0)
			continue;
		if (EeFpuModelDetail::eeMulOneUlpLow(a, b))
			product[lane] = w - 1u;
	}
}

EEFPU_MODEL_CALL void vuMulShortTailBandVu0()
{
	vuMulShortTailBandLanes(g_vuMulBand[0].fs, g_vuMulBand[0].ft, g_vuMulBand[0].product);
}

EEFPU_MODEL_CALL void vuMulShortTailBandVu1()
{
	vuMulShortTailBandLanes(g_vuMulBand[1].fs, g_vuMulBand[1].ft, g_vuMulBand[1].product);
}


/*	The EFU's divide and square root are the same unit, so the sums the length
	ops root are built from the FMAC model rather than from host floats.

	A zero divisor never reaches the recurrence. Only ERCPR can see a negative
	one: a root and a sum of squares are never below zero. */
static __fi u32 _vuEfuDiv(u32 a, u32 b)
{
	if ((b & 0x7F800000) == 0)
		return ((a ^ b) & 0x80000000) | 0x7FFFFFFF;

	return EeFpuModel::Divide(a, b);
}

static __fi u32 _vuEfuRecip(u32 d) { return _vuEfuDiv(0x3F800000, d); }
static __fi u32 _vuEfuMul(u32 a, u32 b) { return EeFpuModel::Mul(a, b).bits; }
static __fi u32 _vuEfuAdd(u32 a, u32 b) { return EeFpuModel::AddSub(a, b, false).bits; }
static __fi u32 _vuEfuSub(u32 a, u32 b) { return EeFpuModel::AddSub(a, b, true).bits; }

// x*x + y*y + z*z, accumulated left to right.
static __fi u32 _vuEfuSquareSum(u32 x, u32 y, u32 z)
{
	return _vuEfuAdd(_vuEfuAdd(_vuEfuMul(x, x), _vuEfuMul(y, y)), _vuEfuMul(z, z));
}

/*	The EFU's three series, in the order the recompilers emit them: single
	precision multiplies and adds through the FMAC model, each power reached by
	multiplying rather than by a pow() call in double. The coefficients are
	mVU_Globals' own words (microVU_Misc-arm64.h), so the two engines evaluate
	the same numbers. T1..T8 there are c1, c3, c5 ... c15 in ascending order.

	Three details of the accumulation are worth a ULP each:

	  - The constant term is not the last addend. It goes one slot earlier,
	    between the second-to-last power and the last.
	  - Operand order matters. The multiplier is not commutative: its deficit
	    depends on ft's mantissa, so c * x^n and x^n * c differ. The power
	    leads every term except EATAN's first, where the coefficient does.
	  - Each power comes from one multiply by x*x, not two by x. The square
	    leads that multiply the first time round and trails it afterwards.

	EEXP puts its 1.0 in the constant term's slot. ESIN has no constant term:
	its x is the first-order term and goes first. */
static constexpr u32 kEatanC[8] = {
	0x3F7FFFF5, 0xBEAAA61C, 0x3E4C40A6, 0xBE0E6C63,
	0x3DC577DF, 0xBD6501C4, 0x3CB31652, 0xBB84D7E7};
static constexpr u32 kEatanPi4 = 0x3F490FDA;
static constexpr u32 kEsinC[4] = {0xBE2AAAA4, 0x3C08873E, 0xB94FB21F, 0x362E9C14};
static constexpr u32 kEexpC[6] = {
	0x3E7FFFA8, 0x3D0007F4, 0x3B29D3FF, 0x3933E553, 0x36B63510, 0x353961AC};
static constexpr u32 kEfuOne = 0x3F800000;

static EEFPU_MODEL_CALL __ri u32 _vuCalculateEATAN(u32 x)
{
	const u32 xx = _vuEfuMul(x, x);

	u32 xn = _vuEfuMul(xx, x);
	u32 p = _vuEfuAdd(_vuEfuMul(kEatanC[0], x), _vuEfuMul(xn, kEatanC[1]));

	for (int i = 2; i < 8; ++i)
	{
		xn = _vuEfuMul(xn, xx);
		if (i == 7)
			p = _vuEfuAdd(p, kEatanPi4);
		p = _vuEfuAdd(p, _vuEfuMul(xn, kEatanC[i]));
	}

	return p;
}

namespace VuEfuModel
{
EEFPU_MODEL_CALL u32 Sum(u32 x, u32 y, u32 z, u32 w)
{
	return _vuEfuAdd(_vuEfuAdd(_vuEfuAdd(x, y), z), w);
}

EEFPU_MODEL_CALL u32 SquareSum(u32 x, u32 y, u32 z)
{
	return _vuEfuSquareSum(x, y, z);
}

EEFPU_MODEL_CALL u32 RecipSquareSum(u32 x, u32 y, u32 z)
{
	return _vuEfuRecip(_vuEfuSquareSum(x, y, z));
}

EEFPU_MODEL_CALL u32 Length(u32 x, u32 y, u32 z)
{
	return EeFpuModel::SqrtBits(_vuEfuSquareSum(x, y, z));
}

EEFPU_MODEL_CALL u32 RecipLength(u32 x, u32 y, u32 z)
{
	return _vuEfuRecip(EeFpuModel::SqrtBits(_vuEfuSquareSum(x, y, z)));
}

EEFPU_MODEL_CALL u32 Recip(u32 fs)
{
	return _vuEfuRecip(fs);
}

/*	The EFU square root takes the operand's magnitude: a negative input is
	rooted as if positive, not passed through unchanged. The recompilers' host
	path ands the raw bits with absclip ahead of FSQRT; here the same mask is
	the recurrence's argument. */
EEFPU_MODEL_CALL u32 Sqrt(u32 fs)
{
	return EeFpuModel::SqrtBits(fs & 0x7FFFFFFF);
}

EEFPU_MODEL_CALL u32 RecipSqrt(u32 fs)
{
	return _vuEfuRecip(EeFpuModel::SqrtBits(fs & 0x7FFFFFFF));
}

// x + s2*x^3 + s3*x^5 + s4*x^7 + s5*x^9, the odd powers reached by squaring
// once and multiplying up.
EEFPU_MODEL_CALL u32 Sin(u32 fs)
{
	const u32 xx = _vuEfuMul(fs, fs);

	u32 xn = _vuEfuMul(xx, fs);
	u32 p = _vuEfuAdd(fs, _vuEfuMul(xn, kEsinC[0]));

	for (int i = 1; i < 4; ++i)
	{
		xn = _vuEfuMul(xn, xx);
		p = _vuEfuAdd(p, _vuEfuMul(xn, kEsinC[i]));
	}

	return p;
}

// The reciprocal of a sixth-order series raised to the fourth: 1 + e1*x +
// e2*x^2 + ... + e6*x^6, squared twice, then divided into one.
EEFPU_MODEL_CALL u32 Exp(u32 fs)
{
	u32 p = _vuEfuMul(fs, kEexpC[0]);
	u32 xn = fs;

	for (int i = 1; i < 6; ++i)
	{
		xn = _vuEfuMul(xn, fs);
		if (i == 5)
			p = _vuEfuAdd(p, kEfuOne);
		p = _vuEfuAdd(p, _vuEfuMul(xn, kEexpC[i]));
	}

	p = _vuEfuMul(p, p);
	p = _vuEfuMul(p, p);

	return _vuEfuRecip(p);
}

/*	The pi/4 the series carries is only correct as the second half of the
	range-reduction identity

	    atan(x) = pi/4 + atan((x - 1) / (x + 1))

	so the polynomial is fed the reduced argument. The xy/xz forms reduce the
	same identity for atan(b/a), where (b/a - 1) / (b/a + 1) == (b - a) / (b + a).
	The quotient is the divide unit's, so a zero denominator saturates into the
	series rather than reaching it as a host infinity. */
EEFPU_MODEL_CALL u32 Atan(u32 fs)
{
	return _vuCalculateEATAN(
		_vuEfuDiv(_vuEfuSub(fs, kEfuOne), _vuEfuAdd(fs, kEfuOne)));
}

EEFPU_MODEL_CALL u32 AtanRatio(u32 a, u32 b)
{
	return _vuCalculateEATAN(_vuEfuDiv(_vuEfuSub(b, a), _vuEfuAdd(a, b)));
}
} // namespace VuEfuModel
