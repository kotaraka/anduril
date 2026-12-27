// candle-mode.h: Candle mode for Anduril.
// Copyright (C) 2017-2023 Selene ToyKeeper
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#ifndef CANDLE_AMPLITUDE
#define CANDLE_AMPLITUDE 25
#endif

#ifdef USE_GENTLE_CANDLE
// Keep the flicker gentle at low levels.
// The flicker is added in ramp steps, and near the floor each ramp step is a
// much bigger change in actual light, so there the same flicker looks a lot
// stronger and faster.  So below CANDLE_STEADY_LEVEL, scale it down.
// At or above that level, nothing changes.
#ifndef CANDLE_STEADY_LEVEL
#define CANDLE_STEADY_LEVEL 60
#endif
// how much to scale it down:
//   0: not at all, same as without USE_GENTLE_CANDLE
//   128: half-way
//   256: fully, for the same relative change in light at all low levels
#ifndef CANDLE_GENTLENESS
#define CANDLE_GENTLENESS 128
#endif
// average of the 3 waves combined, in ramp steps; scaling happens around this,
// to keep the average brightness the same
#ifndef CANDLE_FLICKER_MEAN
#define CANDLE_FLICKER_MEAN ((CANDLE_AMPLITUDE * 18 + 50) / 100)
#endif
// how far below level 0 the ramp's curve would reach zero light
// (output ~= (level + this) ^ 5, for a typical level_calc.py ramp)
#ifndef CANDLE_RAMP_ZERO
#define CANDLE_RAMP_ZERO 31
#endif
// CANDLE_MIN_LEVEL (optional, default none): lowest ramp level to use,
// for lights where the levels below it are spaced much farther apart than
// the rest, like a separate firefly / moon "gear"
#endif

uint8_t candle_mode_state(Event event, uint16_t arg);
// moved to fsm-misc.c because it's also used for tint ramping power correction
//uint8_t triangle_wave(uint8_t phase);

