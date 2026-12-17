#include "p2p_session.h"
static bool eq(const char *a,const char *b){
    while(*a && *a==*b){++a;++b;}
    return *a==*b;
}
static bool valid(const char *id){
    if(!id||!*id)return false;
    for(unsigned i=0;i<=WTRX_ID_MAX;i++){
        unsigned char c=(unsigned char)id[i];
        if(!c)return true;
        if(c<33 || c>126)return false;
    }
    return false;
}
static void copy_id(char *d,const char *src){
    unsigned i=0;
    for(;src[i];++i)d[i]=src[i];
    d[i]=0;
}
void wtrx_init(wtrx_session *s){
    s->phase=WTRX_OFFLINE;s->authenticated=false;s->generation=0;
    s->session[0]=0;s->retired[0]=0;
}
static bool matches(const wtrx_session *s,const char *id){
    return s->session[0] && valid(id) && eq(s->session,id);
}
static bool active(const wtrx_session *s){
    return s->phase==WTRX_OFFER || s->phase==WTRX_NEGOTIATE || s->phase==WTRX_CONNECTED;
}
void wtrx_management(wtrx_session *s,bool accepted){
    s->authenticated=accepted;
    if(s->phase==WTRX_FAULT || s->phase==WTRX_CLOSING)return;
    if(!accepted)s->phase=active(s)?WTRX_CLOSING:WTRX_OFFLINE;
    else if(s->phase==WTRX_OFFLINE)s->phase=WTRX_WAIT;
}
wtrx_result wtrx_start(wtrx_session *s,const char *id,const char *transport){
    if(!s->authenticated || !valid(id) || (transport && !eq(transport,"p2p")))
        return WTRX_REJECT;
    if(active(s)&&matches(s,id))return WTRX_DUPLICATE;
    if(s->phase!=WTRX_WAIT || eq(s->retired,id))return WTRX_REJECT;
    if(s->generation==UINT32_MAX){s->phase=WTRX_FAULT;return WTRX_REJECT;}
    ++s->generation;copy_id(s->session,id);s->phase=WTRX_OFFER;
    return WTRX_ACCEPT;
}
wtrx_result wtrx_offer(wtrx_session *s,const char *id){
    if(!s->authenticated||!matches(s,id)||s->phase!=WTRX_OFFER)return WTRX_REJECT;
    s->phase=WTRX_NEGOTIATE;return WTRX_ACCEPT;
}
wtrx_result wtrx_ice(wtrx_session *s,const char *id){
    if(!s->authenticated||!matches(s,id))return WTRX_REJECT;
    if(s->phase==WTRX_OFFER)return WTRX_DEFER;
    return s->phase==WTRX_NEGOTIATE||s->phase==WTRX_CONNECTED?WTRX_ACCEPT:WTRX_REJECT;
}
bool wtrx_peer_ready(wtrx_session *s,uint32_t generation){
    if(!s->authenticated||generation!=s->generation||s->phase!=WTRX_NEGOTIATE)return false;
    s->phase=WTRX_CONNECTED;return true;
}
bool wtrx_end(wtrx_session *s,const char *id){
    if(!active(s)||!matches(s,id))return false;
    s->phase=WTRX_CLOSING;return true;
}
bool wtrx_peer_closed(wtrx_session *s,uint32_t generation,bool success){
    if(s->phase!=WTRX_CLOSING||generation!=s->generation)return false;
    if(!success){s->phase=WTRX_FAULT;return false;}
    copy_id(s->retired,s->session);s->session[0]=0;
    s->phase=s->authenticated?WTRX_WAIT:WTRX_OFFLINE;
    return true;
}
bool wtrx_monitor(const wtrx_session *s){
    return s->authenticated&&s->phase==WTRX_CONNECTED;
}
