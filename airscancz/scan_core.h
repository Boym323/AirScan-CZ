#ifndef AIRSCAN_CORE_H
#define AIRSCAN_CORE_H
#include <stdint.h>
#include <stdbool.h>
#define AIR_MIN 11800000u
#define AIR_END 13700000u
#define MAX_CHANNELS 32u
#define HANG_MS 500u
#define MAX_DWELL_MS 15000u
#define HYST_DB 4
static inline bool air_frequency(uint32_t f) { return f >= AIR_MIN && f < AIR_END; }
typedef struct { uint32_t f; uint16_t hits; int16_t peak; bool blocked; char name[11]; } channel_t;
typedef struct { uint32_t start, last_high; uint8_t confirm; bool active; } detect_t;
enum { DET_NONE, DET_START, DET_END, DET_TIMEOUT };
/* Resume AUTO with a fresh dwell window after an unlimited manual HOLD. */
static inline void resume_auto(detect_t *d, uint32_t now) { if (d->active) d->start=now; }
static inline uint8_t detect_sample(detect_t *d, channel_t *c, int16_t r, int16_t threshold, uint32_t now, bool auto_scan) {
    if (r < threshold-HYST_DB) c->blocked=false;
    if (!d->active) {
        if ((auto_scan && c->blocked) || r < threshold) { d->confirm=0; return DET_NONE; }
        if (++d->confirm < 2) return DET_NONE;
        d->active=true; d->start=d->last_high=now;
        if (c->hits != UINT16_MAX) c->hits++;
        if (r > c->peak) c->peak=r;
        return DET_START;
    }
    if (r >= threshold-HYST_DB) d->last_high=now;
    if (r > c->peak) c->peak=r;
    if (now-d->last_high >= HANG_MS) { d->active=false; d->confirm=0; return DET_END; }
    if (auto_scan && now-d->start >= MAX_DWELL_MS) { d->active=false; d->confirm=0; c->blocked=true; return DET_TIMEOUT; }
    return DET_NONE;
}
#endif
