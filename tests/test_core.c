#include <assert.h>
#include <stdio.h>
#include "../airscancz/scan_core.h"
int main(void){
    assert(!air_frequency(AIR_MIN-1));assert(air_frequency(AIR_MIN));assert(air_frequency(AIR_END-1));assert(!air_frequency(AIR_END));
    channel_t c={.peak=-160};detect_t d={0};
    assert(detect_sample(&d,&c,-90,-95,0)==DET_NONE);
    assert(detect_sample(&d,&c,-110,-95,20)==DET_NONE);
    assert(detect_sample(&d,&c,-90,-95,40)==DET_NONE);
    assert(detect_sample(&d,&c,-88,-95,60)==DET_START);assert(c.hits==1 && c.peak==-88);
    assert(detect_sample(&d,&c,-98,-95,100)==DET_NONE);
    assert(detect_sample(&d,&c,-110,-95,599)==DET_NONE);
    assert(detect_sample(&d,&c,-110,-95,600)==DET_END);
    assert(detect_sample(&d,&c,-80,-95,620)==DET_NONE);
    assert(detect_sample(&d,&c,-80,-95,640)==DET_START);
    assert(detect_sample(&d,&c,-80,-95,15640)==DET_TIMEOUT && c.blocked);
    assert(detect_sample(&d,&c,-80,-95,15660)==DET_NONE);
    assert(detect_sample(&d,&c,-110,-95,15680)==DET_NONE && !c.blocked);
    d=(detect_t){.active=true,.start=UINT32_MAX-200,.last_high=UINT32_MAX-200};
    assert(detect_sample(&d,&c,-110,-95,300)==DET_END);
    c.hits=UINT16_MAX;d=(detect_t){0};detect_sample(&d,&c,-80,-95,0);detect_sample(&d,&c,-80,-95,20);assert(c.hits==UINT16_MAX);
    puts("PASS: range, confirmation, hysteresis, hang, timeout, rearm, wraparound, saturation");
}
