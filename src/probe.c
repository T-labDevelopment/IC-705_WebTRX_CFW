#include "probe.h"
static const char request[] = "GET /signal HTTP/1.1\r\nHost: " PROBE_HOST "\r\nConnection: close\r\nUser-Agent: IC705-WebTRX-Probe/0.1\r\n\r\n";
static int status_code(const char *s, size_t n) {
    if(n<14 || s[0]!='H'||s[1]!='T'||s[2]!='T'||s[3]!='P'||s[4]!='/'||s[5]!='1'||s[6]!='.'||(s[7]!='0'&&s[7]!='1')||s[8]!=' '||s[12]!=' ') return PROBE_BAD_HTTP;
    for(size_t i=9;i<12;i++) if(s[i]<'0'||s[i]>'9') return PROBE_BAD_HTTP;
    int v=(s[9]-'0')*100+(s[10]-'0')*10+s[11]-'0';
    return v>=100&&v<=599?v:PROBE_BAD_HTTP;
}
struct probe_result probe_run(const struct probe_io *io, uint32_t flags) {
    struct probe_result r={0,0,0,0,0}; uint32_t start=io->ticks(); int h=-1;
    if(io->stop()) {r.rc=PROBE_STOP;goto done;}
    h=io->open(PROBE_HOST,443,flags,5000);
    if(h<0){r.rc=h;goto done;} r.opened=1;
    uint32_t phase=io->ticks(), sent=0;
    while(sent<sizeof(request)-1){
        if(io->stop()){r.rc=PROBE_STOP;goto done;}
        if((uint32_t)(io->ticks()-phase)>=4000){r.rc=PROBE_TIMEOUT;goto done;}
        uint32_t remaining=(uint32_t)sizeof(request)-1-sent;
        int n=io->send(h,request+sent,remaining,250);
        /* Do not retry an ambiguous send timeout: the remote may have received bytes. */
        if(n<=0||(uint32_t)n>remaining){r.rc=n<0?n:PROBE_SHORT;goto done;}
        sent+=(uint32_t)n;
    }
    char line[256]; size_t used=0; phase=io->ticks();
    while(used<sizeof(line)){
        if(io->stop()){r.rc=PROBE_STOP;goto done;}
        if((uint32_t)(io->ticks()-phase)>=4000){r.rc=PROBE_TIMEOUT;goto done;}
        uint32_t cap=(uint32_t)(sizeof(line)-used);
        int n=io->recv(h,line+used,cap,250);
        if(n==PROBE_TIMEOUT)continue;
        if(n<=0||(uint32_t)n>cap){r.rc=n<0?n:PROBE_SHORT;goto done;}
        size_t old=used;used+=(size_t)n;
        for(size_t i=old?old-1:0;i+1<used;i++) if(line[i]=='\r'&&line[i+1]=='\n'){
            int code=status_code(line,i); if(code<0)r.rc=code;else r.http=code;goto done;
        }
    }
    r.rc=PROBE_LIMIT;
done:
    if(h>=0)r.close_rc=io->close(h);
    r.elapsed_ms=io->ticks()-start;
    return r;
}
