#include "icap.h"
#include "probe.h"
static unsigned length(const char *s){unsigned n=0;while(s[n])n++;return n;}
/* Hex avoids libc/printf and variable integer division. */
static void show(int row,const char *label,uint32_t val){
    char line[48]; unsigned i=0;while(label[i]&&i<36){line[i]=label[i];i++;}
    line[i++]='0';line[i++]='x';for(int k=28;k>=0;k-=4)line[i++]="0123456789ABCDEF"[(val>>k)&15u];line[i]=0;icap_set_line(row,line);
}
static int write_num(int fd,const char *label,uint32_t val){
    char s[48];unsigned i=0;while(label[i]&&i<33){s[i]=label[i];i++;}
    s[i++]='0';s[i++]='x';for(int k=28;k>=0;k-=4)s[i++]="0123456789ABCDEF"[(val>>k)&15u];s[i++]='\n';
    return icap_write(fd,s,i)==(int)i;
}
static const struct probe_io net={icap_should_stop,icap_ticks,icap_net_open,icap_net_send,icap_net_recv,icap_net_close};
int app_main(const struct icap_svc *svc){
    icap_use(svc);icap_clear();icap_set_line(0,"WTRX PROBE v0.1 NO TX");
    if(!icap_is_ic705()){icap_set_line(1,"IC-705 only");return 1;}
    struct icap_meminfo m; int mr=icap_mem_info(&m); uint32_t gap=0;
    if(mr==0&&m.free_hi>=m.free_lo)gap=m.free_hi-m.free_lo;
    show(1,"FREE ",gap);show(2,"HEAP ",icap_heap_size());
    int wlan=icap_net_status();show(3,"WLAN ",(uint32_t)wlan);
    struct probe_result r={0,0,0,wlan,0};
    if(wlan==0){icap_set_line(4,"TLS: UNVERIFIED");r=probe_run(&net,ICAP_NET_TLS);}
    show(4,"TLS OPEN ",(uint32_t)r.opened);show(5,"HTTP ",(uint32_t)r.http);show(6,"RESULT ",(uint32_t)r.rc);
    if(!icap_should_stop()){
        int fd=icap_open("WTRXPROB.LOG",ICAP_O_WRITE);
        if(fd>=0){const char *intro="WTRX PROBE 0.1; unverified TLS; no credentials\n";int ok=icap_write(fd,intro,length(intro))==(int)length(intro);
            ok &= write_num(fd,"fw_build=",icap_fw_build());ok &= write_num(fd,"mem_rc=",(uint32_t)mr);
            ok &= write_num(fd,"free_bytes=",gap);ok &= write_num(fd,"heap_bytes=",icap_heap_size());ok &= write_num(fd,"wlan_rc=",(uint32_t)wlan);
            ok &= write_num(fd,"tls_open=",(uint32_t)r.opened);ok &= write_num(fd,"http_status=",(uint32_t)r.http);ok &= write_num(fd,"result=",(uint32_t)r.rc);
            ok &= write_num(fd,"close_rc=",(uint32_t)r.close_rc);ok &= write_num(fd,"elapsed_ms=",r.elapsed_ms);
            int cl=icap_close(fd);icap_set_line(7,ok&&cl==0?"LOG written (check SD)":"LOG error");
        }else icap_set_line(7,"LOG open failed");
    }
    while(!icap_should_stop())icap_sleep_ms(100);
    return 0;
}
