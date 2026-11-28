#ifndef AIRSCAN_GAIN_PROFILE_H
#define AIRSCAN_GAIN_PROFILE_H
#include <stdint.h>
/* F4HWN v7.0.0 FoxHunt gen_assets.py ATT_REG13 ladder.
 * These are relative gain profiles, NOT calibrated dB attenuation in AM.
 * Keep upper register bits and do not use TX registers. */
#define GAIN_PROFILE_COUNT 4u
static inline uint16_t gain_reg13(uint16_t original, uint8_t profile) {
    if(profile == 0 || profile >= GAIN_PROFILE_COUNT) return original;
    const uint16_t gain[] = {0,0x03D9,0x0379,0x0139};
    return (uint16_t)((original & 0xFC00u) | gain[profile]);
}
/* REG_7E: bit 15 fixed gain, bits 14:12 fixed index (3 -> REG_13).
 * Preserve status/reserved bits from current read. */
static inline uint16_t gain_reg7e(uint16_t current, uint16_t original, uint8_t profile) {
    return (uint16_t)((current & 0x0FFFu) | (profile && profile < GAIN_PROFILE_COUNT ? 0xB000u : original & 0xF000u));
}
#endif
