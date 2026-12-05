#include <assert.h>
#include <stdio.h>
#include "../airscancz/scan_core.h"
#include "../airscancz/gain_profile.h"
int main(void){
    assert(!air_frequency(AIR_MIN-1));assert(air_frequency(AIR_MIN));assert(air_frequency(AIR_END-1));assert(!air_frequency(AIR_END));
    channel_t c={.peak=-160};detect_t d={0};
    assert(detect_sample(&d,&c,-90,-95,0,true)==DET_NONE);
    assert(detect_sample(&d,&c,-110,-95,20,true)==DET_NONE);
    assert(detect_sample(&d,&c,-90,-95,40,true)==DET_NONE);
    assert(detect_sample(&d,&c,-88,-95,60,true)==DET_START);assert(c.hits==1 && c.peak==-88);
    assert(detect_sample(&d,&c,-98,-95,100,true)==DET_NONE);
    assert(detect_sample(&d,&c,-110,-95,599,true)==DET_NONE);
    assert(detect_sample(&d,&c,-110,-95,600,true)==DET_END);
    assert(detect_sample(&d,&c,-80,-95,620,true)==DET_NONE);
    assert(detect_sample(&d,&c,-80,-95,640,true)==DET_START);
    assert(detect_sample(&d,&c,-80,-95,15640,true)==DET_TIMEOUT && c.blocked);
    assert(detect_sample(&d,&c,-80,-95,15660,true)==DET_NONE);
    assert(detect_sample(&d,&c,-110,-95,15680,true)==DET_NONE && !c.blocked);
    d=(detect_t){.active=true,.start=UINT32_MAX-200,.last_high=UINT32_MAX-200};
    assert(detect_sample(&d,&c,-110,-95,300,true)==DET_END);
    c.hits=UINT16_MAX;d=(detect_t){0};detect_sample(&d,&c,-80,-95,0,true);detect_sample(&d,&c,-80,-95,20,true);assert(c.hits==UINT16_MAX);
    d=(detect_t){.active=true,.start=0,.last_high=15000};c.blocked=false;
    assert(detect_sample(&d,&c,-80,-95,16000,false)==DET_NONE && d.active && !c.blocked);
    /* A timed-out channel remains excluded from AUTO, but HOLD can listen. */
    c=(channel_t){.peak=-160,.blocked=true};d=(detect_t){0};
    assert(detect_sample(&d,&c,-80,-95,0,true)==DET_NONE && d.confirm==0);
    assert(detect_sample(&d,&c,-80,-95,20,false)==DET_NONE);
    assert(detect_sample(&d,&c,-80,-95,40,false)==DET_START && c.blocked);
    assert(detect_sample(&d,&c,-80,-95,20000,false)==DET_NONE && d.active);
    resume_auto(&d,20000);
    assert(detect_sample(&d,&c,-80,-95,34999,true)==DET_NONE);
    assert(detect_sample(&d,&c,-80,-95,35000,true)==DET_TIMEOUT && c.blocked);
    assert(detect_sample(&d,&c,-110,-95,35020,true)==DET_NONE && !c.blocked);
    d=(detect_t){.active=true,.start=100,.last_high=UINT32_MAX-10};
    resume_auto(&d,UINT32_MAX-10);
    assert(detect_sample(&d,&c,-80,-95,10,true)==DET_NONE && d.active);
    assert(gain_reg13(0xA3BE,0)==0xA3BE);
    assert(gain_reg13(0xA3BE,1)==0xA3D9);
    assert(gain_reg13(0xA3BE,2)==0xA379);
    assert(gain_reg13(0xA3BE,3)==0xA139);
    assert(gain_reg13(0xA3BE,4)==0xA3BE);
    assert(gain_reg7e(0x1234,0x4567,1)==0xB234);
    assert(gain_reg7e(0xB987,0x4567,0)==0x4987);
    assert(gain_reg7e(0xB987,0x4567,4)==0x4987);
    puts("PASS: HOLD, gain masks/restoration; range, confirmation, hysteresis, hang, timeout, rearm, wraparound, saturation");
}
