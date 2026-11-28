/* AirScan CZ, experimental RX-only overlay, F4HWN Fusion v7 API 4. */
#include "../app_api.h"
#include "scan_core.h"
static struct {
    const app_api_t *a;
    channel_t c[MAX_CHANNELS];
    detect_t d;
    uint8_t n, i, samples, last_key;
    int16_t threshold, r;
    bool hold, overflow, stats;
} s;
static void line(const char *p, uint8_t n) { s.a->print_normal(p,0,127,n); }
static void msg(const char *p) {
    s.a->display_clear(); line("AIRSCAN CZ 0.1",0); line(p,2); line("EXIT = quit",5); s.a->blit_full();
    while(s.a->get_key()!=APP_KEY_EXIT){s.a->backlight_update();s.a->delay_ms(30);}
}
static void number(char *b,const char *prefix,int32_t v){while(*prefix)*b++=*prefix++; *s.a->append_i32(b,v)=0;}
static void mute(void){s.a->audio_path(false);s.a->set_af(APP_AF_MUTE);}
static void tune(void){
    uint32_t f=s.c[s.i].f; mute();
    s.a->bk_write(0x38,(uint16_t)f); s.a->bk_write(0x39,(uint16_t)(f>>16));
    s.a->tones_off_rx(); s.a->delay_ms(20);
    s.d.active=false; s.d.confirm=0; s.samples=0; s.r=-160;
}
static void next(int dir){
    if(s.d.active)s.c[s.i].blocked=true;
    if(dir<0)s.i=s.i? s.i-1:s.n-1; else if(++s.i>=s.n)s.i=0;
    tune();
}
static void screen(void){
    char b[24]; channel_t *c=&s.c[s.i];
    s.a->display_clear();
    s.a->print_bold(s.hold?"AIRSCAN HOLD":"AIRSCAN CZ",0,127,0);
    line(c->name,1);
    s.a->draw_frequency(c->f,0,2);
    if(s.stats){number(b,"Hits: ",c->hits);line(b,4);if(c->hits){number(b,"Peak dBm: ",c->peak);line(b,5);}else line("Peak: --",5);}
    else {if(s.r!=-160){number(b,"RSSI dBm: ",s.r);line(b,4);}else line("RSSI: --",4);number(b,"SQL dBm: ",s.threshold);line(b,5);}
    line(s.overflow?"32 max | EXIT":"M Hold  1/3 SQL",6);
    s.a->blit_full();
}
__attribute__((section(".text.entry"),used))
void app_main(const app_api_t *api){
    s.a=api;
    if(api->abi_major!=1 || api->api_level<4 || !api->mr || !api->beam_get) return;
    api->backlight_on();
    app_beam_channel_t v;
    api->beam_get(&v);
    if(!air_frequency(v.rx_frequency) || v.modulation!=1 || !air_frequency(api->rx_freq())){msg("Set AIR VFO AM");return;}
    for(uint16_t j=0;j<APP_MR_COUNT;j++){
        if(api->get_key()==APP_KEY_EXIT)return;
        app_mr_channel_t m;
        if(api->mr(APP_MR_READ,j,&m)<0 || !air_frequency(m.rx_frequency))continue;
        bool duplicate=false;
        for(uint8_t k=0;k<s.n;k++)if(s.c[k].f==m.rx_frequency){duplicate=true;break;}
        if(duplicate)continue;
        if(s.n==MAX_CHANNELS){s.overflow=true;break;}
        channel_t *c=&s.c[s.n++];c->f=m.rx_frequency;c->peak=-160;
        for(uint8_t k=0;k<10;k++) c->name[k]=m.name[k];
        c->name[10]=0;
    }
    if(!s.n){msg("No AIR memories");return;}
    uint16_t lo=api->bk_read(0x38),hi=api->bk_read(0x39);
    s.threshold=-95;s.last_key=APP_KEY_INVALID;tune();
    uint32_t draw=api->ticks_ms()-200;
    for(;;){
        uint8_t k=api->get_key();
        if(k==APP_KEY_EXIT)break;
        if(k!=s.last_key){
            int dir=api->nav_dir(k);
            if(dir)next(dir);
            else if(k==APP_KEY_MENU){s.hold=!s.hold;}
            else if(k==APP_KEY_1 && s.threshold>-125)s.threshold-=2;
            else if(k==APP_KEY_3 && s.threshold<-55)s.threshold+=2;
            else if(k==APP_KEY_2)s.stats=!s.stats;
            draw=api->ticks_ms()-200;
        }
        s.last_key=k;
        s.r=api->rssi_dbm();uint32_t now=api->ticks_ms();
        uint8_t event=detect_sample(&s.d,&s.c[s.i],s.r,s.threshold,now);
        if(event==DET_START){api->set_af(APP_AF_AM);api->audio_path(true);}
        else if(event==DET_END || event==DET_TIMEOUT){mute();s.samples=0;if(!s.hold)next(1);}
        else if(!s.d.active && !s.hold && ++s.samples>=3)next(1);
        if(now-draw>=200){screen();draw=now;}
        api->backlight_update();api->delay_ms(20);
    }
    mute();api->bk_write(0x38,lo);api->bk_write(0x39,hi);api->tones_off_rx();
    /* Resident loader should restore VFO/audio on return; verify on hardware. */
}
