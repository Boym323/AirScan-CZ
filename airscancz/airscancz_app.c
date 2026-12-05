/* AirScan CZ, experimental RX-only overlay, F4HWN Fusion v7 API 4. */
#include "../app_api.h"
#include "scan_core.h"
#include "gain_profile.h"
static struct {
    const app_api_t *a;
    channel_t c[MAX_CHANNELS];
    detect_t d;
    uint8_t n, i, samples, last_key, gain, list, priority, seq, stats, export_state;
    uint16_t hops, timeouts;
    uint32_t tuned_at, hop_ms;
    uint16_t base13, base7e;
    int16_t threshold, r;
    bool hold, overflow, extra, serial_claimed;
} s;
static void line(const char *p, uint8_t n) { s.a->print_normal(p,0,127,n); }
static void msg(const char *p) {
    s.a->display_clear(); line("AIRSCAN CZ 1.0",0); line(p,2); line("EXIT = quit",5); s.a->blit_full();
    while(s.a->get_key()!=APP_KEY_EXIT){s.a->backlight_update();s.a->delay_ms(30);}
}
static char *number(char *b,const char *prefix,int32_t v){while(*prefix)*b++=*prefix++; b=s.a->append_i32(b,v);*b=0;return b;}
static void mute(void){s.a->audio_path(false);s.a->set_af(APP_AF_MUTE);}
static void apply_gain(void){
    mute();
    /* In fixed mode force index 3; in normal mode restore the saved AGC mode.
     * RADIO_SetupAGC caches its last mode, so explicit restoration is necessary. */
    if(s.gain) {
        s.a->bk_write(APP_BK_REG_13,gain_reg13(s.base13,s.gain));
        s.a->set_agc(false);
    } else {
        s.a->bk_write(APP_BK_REG_13,s.base13);
        s.a->set_agc((s.base7e & 0x8000u)==0);
    }
    s.a->bk_write(0x7E,gain_reg7e(s.a->bk_read(0x7E),s.base7e,s.gain));
}
static void tune(void){
    s.tuned_at=s.a->ticks_ms();
    uint32_t f=s.c[s.i].f; mute();
    s.a->bk_write(0x38,(uint16_t)f); s.a->bk_write(0x39,(uint16_t)(f>>16));
    s.a->tones_off_rx(); s.a->delay_ms(40);
    s.d.active=false; s.d.confirm=0; s.samples=0; s.r=-160;
}
static void next(int dir){
    /* Manual navigation must not blacklist a genuine active channel. */
    if(dir<0)s.i=s.i? s.i-1:s.n-1; else if(++s.i>=s.n)s.i=0;
    s.seq=s.i;s.extra=false;tune();
}
/* Priority is an extra hop between regular channels, never an interruption. */
static void auto_next(void){
    uint32_t elapsed=s.a->ticks_ms()-s.tuned_at;
    s.hop_ms=elapsed>999999u?999999u:elapsed;
    if(s.hops!=UINT16_MAX)s.hops++;
    if(s.priority<s.n && s.n>1 && s.i!=s.priority && !s.extra){s.i=s.priority;s.extra=true;}
    else{
        s.extra=false;
        if(++s.seq>=s.n)s.seq=0;
        if(s.priority<s.n && s.n>1 && s.seq==s.priority){if(++s.seq>=s.n)s.seq=0;}
        s.i=s.seq;
    }
    tune();
}
/* APP_MR_READ reports the assigned list; APP_MR_EVERY belongs to every list. */
static bool load_channels(void){
    const app_api_t *api=s.a;
    s.n=0;s.i=0;s.seq=0;s.priority=UINT8_MAX;s.extra=false;s.overflow=false;s.hops=0;s.timeouts=0;s.hop_ms=0;
    for(uint16_t j=0;j<APP_MR_COUNT;j++){
        if(api->get_key()==APP_KEY_EXIT)return false;
        app_mr_channel_t m;
        int list=api->mr(APP_MR_READ,j,&m);
        if(list<0 || !air_frequency(m.rx_frequency))continue;
        if(s.list && list!=s.list && list!=(int)APP_MR_EVERY)continue;
        bool duplicate=false;
        for(uint8_t k=0;k<s.n;k++)if(s.c[k].f==m.rx_frequency){duplicate=true;break;}
        if(duplicate)continue;
        if(s.n==MAX_CHANNELS){s.overflow=true;break;}
        channel_t *c=&s.c[s.n++];c->f=m.rx_frequency;c->peak=-160;c->hits=0;c->blocked=false;
        for(uint8_t k=0;k<10;k++) c->name[k]=m.name[k];
        c->name[10]=0;
    }
    return true;
}
/* Explicit, one-shot aggregate snapshot. USB ownership lasts until EXIT. */
static void export_snapshot(void){
    const app_api_t *a=s.a;
    s.export_state=2;
    if(!a->serial_ctl || !a->serial_write || !a->blit_page)return;
    uint8_t st=a->serial_ctl(APP_SERIAL_USB,0);
    if(!(st&APP_SERIAL_OK))return;
    s.serial_claimed=true;
    if(!(st&APP_SERIAL_HOST))return;
    char b[64];char *e=number(b,"AIRSCAN1,",s.n);
    e=number(e,",",s.hops);e=number(e,",",(int32_t)s.hop_ms);
    e=number(e,",",s.timeouts);e=number(e,",",s.gain);e=number(e,",",s.list);
    *e++='\n';
    if(a->serial_write(APP_SERIAL_USB,b,(uint16_t)(e-b)))s.export_state=1;
}
static void screen(void){
    char b[24]; channel_t *c=&s.c[s.i];
    s.a->display_clear();
    s.a->print_bold(s.hold?"AIRSCAN HOLD":"AIRSCAN CZ",0,127,0);
    if(s.n){
    if(s.i==s.priority){char name[13];name[0]='*';for(uint8_t j=0;j<11;j++)name[j+1]=c->name[j];line(name,1);}else line(c->name,1);
    s.a->draw_frequency(c->f,0,2);
    if(s.stats==2){number(b,"Hops: ",s.hops);line(b,4);number(b,"Hop ms: ",(int32_t)s.hop_ms);line(b,5);}
    else if(s.stats==1){number(b,"Hits: ",c->hits);line(b,4);if(c->hits){number(b,"Peak dBm: ",c->peak);line(b,5);}else line("Peak: --",5);}
    else {if(s.r!=-160){number(b,"RSSI dBm: ",s.r);line(b,4);}else line("RSSI: --",4);number(b,"SQL dBm: ",s.threshold);line(b,5);}
    }else line("No AIR memories",2);
    char *end=number(b,"G4: ",s.gain);end=number(end," L: ",s.list);
    if(s.overflow)*end++='+';
    if(s.export_state){*end++=' ';*end++=s.export_state==1?'Y':'!';}
    *end=0;line(b,6);
    if(s.serial_claimed)s.a->blit_page(8);else s.a->blit_full();
}
__attribute__((section(".text.entry"),used))
void app_main(const app_api_t *api){
    if(!api)return;
    s.a=api;
    if(api->abi_major!=1 || api->api_level<4 || api->api_size < offsetof(app_api_t,mr)+sizeof(api->mr) || !api->mr || !api->beam_get) return;
    if(!api->backlight_on || !api->backlight_update || !api->get_key || !api->delay_ms ||
       !api->display_clear || !api->print_normal || !api->print_bold || !api->draw_frequency ||
       !api->blit_full || !api->append_i32 || !api->rx_freq || !api->bk_read || !api->bk_write ||
       !api->set_agc || !api->set_af || !api->audio_path || !api->tones_off_rx || !api->rssi_dbm ||
       !api->ticks_ms || !api->nav_dir)return;
    api->backlight_on();
    app_beam_channel_t v;
    api->beam_get(&v);
    if(!air_frequency(v.rx_frequency) || v.modulation!=1 || !air_frequency(api->rx_freq())){msg("Set AIR VFO AM");return;}
    if(!load_channels())return;
    if(!s.n){msg("No AIR memories");return;}
    uint16_t lo=api->bk_read(0x38),hi=api->bk_read(0x39);
    s.base13=api->bk_read(APP_BK_REG_13);s.base7e=api->bk_read(0x7E);
    s.threshold=-95;s.last_key=APP_KEY_INVALID;tune();
    uint32_t draw=api->ticks_ms()-200;
    for(;;){
        uint8_t k=api->get_key();
        if(k==APP_KEY_EXIT)break;
        if(k!=s.last_key){
            int dir=api->nav_dir(k);
            if(dir && s.n)next(dir);
            else if(k==APP_KEY_MENU){s.hold=!s.hold;if(!s.hold){uint32_t t=api->ticks_ms();resume_auto(&s.d,t);s.tuned_at=t;}}
            else if(k==APP_KEY_1 && s.threshold>-125)s.threshold-=2;
            else if(k==APP_KEY_3 && s.threshold<-55)s.threshold+=2;
            else if(k==APP_KEY_2){if(++s.stats==3)s.stats=0;}
            else if(k==APP_KEY_7 && s.n){s.priority=s.priority==s.i?UINT8_MAX:s.i;s.seq=s.i;s.extra=false;}
            else if(k==APP_KEY_0)export_snapshot();
            else if(k==APP_KEY_4){
                if(++s.gain>=GAIN_PROFILE_COUNT)s.gain=0;
                apply_gain();
                /* Reported RSSI is not gain compensated; never mix profile statistics. */
                for(uint8_t j=0;j<s.n;j++){s.c[j].hits=0;s.c[j].peak=-160;s.c[j].blocked=false;}
                s.hops=0;s.timeouts=0;s.hop_ms=0;
                if(s.n)tune();
            }
            else if(k==APP_KEY_5 || k==APP_KEY_6){
                mute();
                if(k==APP_KEY_5)s.list=s.list==APP_MR_LISTS?0:s.list+1;
                else s.list=s.list?(uint8_t)(s.list-1u):(uint8_t)APP_MR_LISTS;
                if(!load_channels())break;
                s.d.active=false;s.d.confirm=0;s.samples=0;s.r=-160;
                if(s.n)tune();
            }
            draw=api->ticks_ms()-200;
        }
        s.last_key=k;
        uint32_t now=api->ticks_ms();
        if(s.n){
        s.r=api->rssi_dbm();
        uint8_t event=detect_sample(&s.d,&s.c[s.i],s.r,s.threshold,now,!s.hold);
        if(event==DET_START){api->set_af(APP_AF_FM) /* UV-K1 AM uses REG31 demod + FM AF path */;api->audio_path(true);}
        else if(event==DET_END || event==DET_TIMEOUT){if(event==DET_TIMEOUT && s.timeouts!=UINT16_MAX)s.timeouts++;mute();s.samples=0;if(!s.hold)auto_next();}
        else if(!s.d.active && !s.d.confirm && !s.hold && ++s.samples>=3)auto_next();
        }
        if(now-draw>=200){screen();draw=now;}
        api->backlight_update();api->delay_ms(20);
    }
    s.gain=0;apply_gain();api->bk_write(0x38,lo);api->bk_write(0x39,hi);api->tones_off_rx();
    /* v7 loader calls RADIO_SetupRegisters(true) on return; verify on hardware. */
}
