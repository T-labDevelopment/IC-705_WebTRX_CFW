#include "p2p_session.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void waiting(wtrx_session *s){wtrx_init(s);wtrx_management(s,true);}
static void connected(wtrx_session *s){
    waiting(s);assert(wtrx_start(s,"a","p2p")==WTRX_ACCEPT);
    assert(wtrx_offer(s,"a")==WTRX_ACCEPT);
    assert(wtrx_peer_ready(s,s->generation));
}
static void auth(void){wtrx_session s;wtrx_init(&s);assert(wtrx_start(&s,"a","p2p")==WTRX_REJECT);wtrx_management(&s,true);assert(s.phase==WTRX_WAIT&&!wtrx_monitor(&s));}
static void transport(void){wtrx_session s;waiting(&s);assert(wtrx_start(&s,"a","cloudflare_sfu")==WTRX_REJECT);assert(wtrx_start(&s,"a","")==WTRX_REJECT);assert(wtrx_start(&s,"a",NULL)==WTRX_ACCEPT);}
static void ids(void){wtrx_session s;waiting(&s);char longid[130];memset(longid,'x',129);longid[129]=0;assert(wtrx_start(&s,longid,"p2p")==WTRX_REJECT);longid[128]=0;assert(wtrx_start(&s,"","p2p")==WTRX_REJECT);assert(wtrx_start(&s,"a b","p2p")==WTRX_REJECT);assert(wtrx_start(&s,longid,"p2p")==WTRX_ACCEPT);}
static void ordering(void){wtrx_session s;waiting(&s);assert(wtrx_offer(&s,"a")==WTRX_REJECT);assert(wtrx_start(&s,"a","p2p")==WTRX_ACCEPT);assert(wtrx_ice(&s,"a")==WTRX_DEFER);assert(!wtrx_peer_ready(&s,s.generation));assert(wtrx_offer(&s,"b")==WTRX_REJECT);assert(wtrx_offer(&s,"a")==WTRX_ACCEPT);assert(wtrx_ice(&s,"a")==WTRX_ACCEPT);assert(wtrx_offer(&s,"a")==WTRX_REJECT);assert(!wtrx_monitor(&s));assert(wtrx_peer_ready(&s,s.generation));assert(wtrx_monitor(&s));}
static void single_peer(void){wtrx_session s;connected(&s);assert(wtrx_start(&s,"a","p2p")==WTRX_DUPLICATE);assert(wtrx_start(&s,"b","p2p")==WTRX_REJECT);assert(!wtrx_end(&s,"b"));assert(wtrx_ice(&s,"b")==WTRX_REJECT);assert(wtrx_monitor(&s));}
static void close_barrier(void){wtrx_session s;connected(&s);uint32_t g=s.generation;assert(wtrx_end(&s,"a"));assert(!wtrx_monitor(&s));assert(wtrx_start(&s,"b","p2p")==WTRX_REJECT);assert(!wtrx_peer_closed(&s,g+1,true));assert(wtrx_peer_closed(&s,g,true));assert(s.phase==WTRX_WAIT);assert(wtrx_start(&s,"a","p2p")==WTRX_REJECT);assert(wtrx_start(&s,"b","p2p")==WTRX_ACCEPT);assert(wtrx_offer(&s,"b")==WTRX_ACCEPT);assert(!wtrx_peer_ready(&s,g));}
static void link_loss(void){wtrx_session s;connected(&s);uint32_t g=s.generation;wtrx_management(&s,false);assert(s.phase==WTRX_CLOSING&&!wtrx_monitor(&s));wtrx_management(&s,true);assert(s.phase==WTRX_CLOSING);assert(!wtrx_peer_ready(&s,g));assert(wtrx_peer_closed(&s,g,true));assert(s.phase==WTRX_WAIT);}
static void link_stays_down(void){wtrx_session s;connected(&s);wtrx_management(&s,false);assert(wtrx_peer_closed(&s,s.generation,true));assert(s.phase==WTRX_OFFLINE);}
static void fault(void){wtrx_session s;connected(&s);assert(wtrx_end(&s,"a"));assert(!wtrx_peer_closed(&s,s.generation,false));assert(s.phase==WTRX_FAULT);wtrx_management(&s,false);wtrx_management(&s,true);assert(wtrx_start(&s,"b","p2p")==WTRX_REJECT);}
static void exhausted(void){wtrx_session s;waiting(&s);s.generation=UINT32_MAX;assert(wtrx_start(&s,"a","p2p")==WTRX_REJECT);assert(s.phase==WTRX_FAULT);}
int main(void){auth();transport();ids();ordering();single_peer();close_barrier();link_loss();link_stays_down();fault();exhausted();puts("PASS: 10 P2P session cases");return 0;}
