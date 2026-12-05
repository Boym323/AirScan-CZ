/* Host integration: real pinned app_api.h, fake radio callbacks. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "app_api.h"
extern void app_main(const app_api_t *);
static uint16_t regs[128];
static unsigned writes, reads, audio_on, retunes, key_i, freq_n;
static uint32_t clock_ms, freq_log[128];
static int scenario;
static bool audio;
static void nop(void){}
static void print(const char *v,uint8_t a,uint8_t b,uint8_t l){(void)v;(void)a;(void)b;(void)l;}
static void draw(uint32_t f,uint8_t x,uint8_t y){(void)f;(void)x;(void)y;}
static char *append(char *b,int32_t v){return b+sprintf(b,"%ld",(long)v);}
static void delay(uint32_t ms){clock_ms+=ms;}
static uint32_t ticks(void){return clock_ms;}
static uint16_t rd(uint8_t r){assert(r<128);return regs[r];}
static void wr(uint8_t r,uint16_t v){
    assert(r==0x13 || r==0x7e || r==0x38 || r==0x39);
    regs[r]=v;writes++;
}
static void agc(bool on){regs[0x7e]=(uint16_t)((regs[0x7e]&0x0fff)|(on?0x3000:0xb000));}
static void af(uint8_t m){assert(m==APP_AF_MUTE || m==APP_AF_FM);}
static void path(bool on){audio=on;if(on)audio_on++;}
static void restart(void){
    uint32_t f=(uint32_t)regs[0x38]|((uint32_t)regs[0x39]<<16);
    assert(!audio && f>=11800000u && f<13700000u);
    assert(freq_n<128);freq_log[freq_n++]=f;retunes++;
}
static int16_t rssi(void){return scenario==0?-80:-120;}
static uint32_t rx(void){return 12345000u;}
static void beam(app_beam_channel_t *v){memset(v,0,sizeof(*v));v->rx_frequency=rx();v->modulation=scenario==2?0:1;}
static int mr(uint8_t op,uint16_t i,void *out){
    assert(op==APP_MR_READ);reads++;
    if(scenario==1 || i>=5)return APP_MR_INVALID;
    static const uint32_t f[]={11810000u,11810000u,13700000u,12010500u,11799999u};
    app_mr_channel_t *m=out;memset(m,0,sizeof(*m));m->rx_frequency=f[i];strcpy(m->name,"TEST");
    if(scenario==6){if(i==0 || i==1)return 1;if(i==3)return APP_MR_EVERY;}
    return 1;
}
static int8_t nav(uint8_t k){return k==APP_KEY_UP?1:k==APP_KEY_DOWN?-1:0;}
static uint8_t key(void){
    unsigned n=key_i++;
    assert(n<5000);
    if(scenario==1)return n>=APP_MR_COUNT?APP_KEY_EXIT:APP_KEY_INVALID;
    if(scenario==2)return APP_KEY_EXIT;
    if(scenario==3)return n==0?APP_KEY_EXIT:APP_KEY_INVALID;
    if(n<APP_MR_COUNT)return APP_KEY_INVALID;
    n-=APP_MR_COUNT;
    if(scenario==4)return n>=15?APP_KEY_EXIT:APP_KEY_INVALID;
    if(scenario==7){
        if(n==0)return APP_KEY_6; /* wrap 0 -> 24, which is empty */
        if(n==1027)return APP_KEY_UP; /* ignored while empty */
        if(n==1029)return APP_KEY_5; /* wrap back to 0 */
        if(n==2054)return APP_KEY_EXIT;
        return APP_KEY_INVALID;
    }
    if(scenario==8){if(n==0)return APP_KEY_5;if(n==5)return APP_KEY_EXIT;return APP_KEY_INVALID;}
    if(scenario==6){
        /* Each 5/6 reload polls 1024 keys; mock releases key during load. */
        if(n==0 || n==1026)return APP_KEY_5;
        if(n==2052)return APP_KEY_6;
        if(n==3077)return APP_KEY_EXIT;
        return APP_KEY_INVALID;
    }
    static const uint8_t keys[]={APP_KEY_INVALID,APP_KEY_INVALID,APP_KEY_MENU,APP_KEY_INVALID,APP_KEY_UP,APP_KEY_INVALID,APP_KEY_4,APP_KEY_INVALID,APP_KEY_1,APP_KEY_INVALID,APP_KEY_3,APP_KEY_INVALID,APP_KEY_2,APP_KEY_INVALID,APP_KEY_EXIT};
    return n<sizeof(keys)?keys[n]:APP_KEY_EXIT;
}
int main(int argc,char **argv){
    assert(argc==2);scenario=atoi(argv[1]);
    regs[0x13]=0xa3be;regs[0x7e]=0x3567;regs[0x38]=(uint16_t)rx();regs[0x39]=(uint16_t)(rx()>>16);
    const uint16_t lo=regs[0x38],hi=regs[0x39];
    app_api_t a={.abi_major=APP_ABI_MAJOR,.api_level=APP_API_LEVEL,.api_size=sizeof(a),
       .display_clear=nop,.print_bold=print,.print_normal=print,.draw_frequency=draw,.blit_full=nop,
       .get_key=key,.delay_ms=delay,.ticks_ms=ticks,.append_i32=append,.backlight_on=nop,.backlight_update=nop,
       .bk_read=rd,.bk_write=wr,.set_agc=agc,.set_af=af,.audio_path=path,.tones_off_rx=restart,
       .rssi_dbm=rssi,.rx_freq=rx,.beam_get=beam,.mr=mr,.nav_dir=nav};
    /* No TX or persistent-write callbacks: an accidental call fails this test. */
    if(scenario==5)a.api_level=3;
    app_main(&a);
    assert(!audio);
    assert(regs[0x13]==0xa3be && regs[0x7e]==0x3567 && regs[0x38]==lo && regs[0x39]==hi);
    if(scenario==0){assert(reads==APP_MR_COUNT && audio_on>0 && retunes>=4);assert(freq_log[0]==11810000u);assert(freq_log[1]==12010500u);assert(freq_log[freq_n-1]==rx());}
    else if(scenario==4){assert(reads==APP_MR_COUNT && audio_on==0 && retunes>=4);for(unsigned i=0;i+1<freq_n;i++)assert(freq_log[i]==11810000u||freq_log[i]==12010500u);}
    else if(scenario==6){assert(reads==4*APP_MR_COUNT && retunes>=5 && audio_on==0);assert(freq_log[0]==11810000u);assert(freq_log[1]==11810000u);assert(freq_log[2]==12010500u);assert(freq_log[3]==11810000u);assert(freq_log[freq_n-1]==rx());}
    else if(scenario==7){assert(reads==3*APP_MR_COUNT && retunes==3 && audio_on==0);assert(freq_log[0]==11810000u && freq_log[1]==11810000u && freq_log[2]==rx());}
    else if(scenario==8){assert(reads==APP_MR_COUNT+4 && retunes==2 && audio_on==0);assert(freq_log[0]==11810000u && freq_log[1]==rx());}
    else {assert(writes==0 && retunes==0 && audio_on==0);assert(reads==(scenario==1?APP_MR_COUNT:0));}
    printf("PASS integration scenario %d; reads=%u writes=%u retunes=%u elapsed_ms=%lu\n",scenario,reads,writes,retunes,(unsigned long)clock_ms);
    return 0;
}
