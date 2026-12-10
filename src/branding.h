/*
 * Heroes Car — سيارة هيروس
 * Central brand identity: names, window title, and the animated UI palette.
 *
 * Branding, UI redesign, and documentation: Copyright (C) 2026 m777m44.
 * Based on the VDrift engine (GPL-3.0). See NOTICE for details.
 */
#ifndef _BRANDING_H
#define _BRANDING_H

#define HEROES_CAR_BRAND_TITLE "Heroes Car — سيارة هيروس"
#define HEROES_CAR_BRAND_NAME_EN "Heroes Car"
#define HEROES_CAR_BRAND_NAME_AR "سيارة هيروس"
#define HEROES_CAR_BRAND_OWNER "m777m44"
#define HEROES_CAR_BRAND_YEAR "2026"
#define HEROES_CAR_BRAND_ABOUT \
	"Heroes Car — سيارة هيروس | © 2026 m777m44 | مبني على VDrift (GPL)"

namespace HeroesCar
{
namespace color
{
// PRIMARY_1 #00E5FF (cyan electric)
static const float primary1[3] = {0.00f, 0.898f, 1.00f};
// PRIMARY_2 #FF2EC4 (magenta neon)
static const float primary2[3] = {1.00f, 0.180f, 0.769f};
// PRIMARY_3 #FFD54A (gold premium)
static const float primary3[3] = {1.00f, 0.835f, 0.290f};
// SURFACE rgba(10, 12, 20, 0.72) — dark glass
static const float surface[4] = {0.039f, 0.047f, 0.078f, 0.72f};
// OUTLINE rgba(255, 255, 255, 0.18) — thin glowing border
static const float outline[4] = {1.00f, 1.00f, 1.00f, 0.18f};
// TEXT_HIGH #FFFFFF
static const float text_high[3] = {1.00f, 1.00f, 1.00f};
// TEXT_MED #B8C2CC
static const float text_med[3] = {0.722f, 0.761f, 0.800f};
// DANGER #FF5470
static const float danger[3] = {1.00f, 0.329f, 0.439f};
// SUCCESS #2BE59B
static const float success[3] = {0.169f, 0.898f, 0.608f};
}
}

#endif
