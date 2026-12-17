#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "probe.h"
static int scenario,closed,stopped,opens,sends,reads;static uint32_t clock_ms;static const char *response;static size_t cursor, request_used; static char request_buf[512];
static int stop(void){return stopped;}
static uint32_t ticks(void){return clock_ms;}
static int op(const char *host,uint32_t p,uint32_t f,uint32_t t){assert(!strcmp(host,"webtrx.live")&&p==443&&f==1&&t==5000);opens++;return scenario==1?-11:3;}
static int snd(int h,const void *b,uint32_t n,uint32_t t){assert(h==3&&t==250);sends++;clock_ms+=20;if(scenario==2)return -12;if(scenario==3)return 0;if(scenario==4)stopped=1;uint32_t k=n>7?7:n; assert(request_used+k<sizeof request_buf);memcpy(request_buf+request_used,b,k);request_used+=k;return (int)k;}
static int rcv(int h,void *b,uint32_t n,uint32_t t){assert(h==3&&t==250);reads++;clock_ms+=scenario==5?250:10;if(scenario==5)return -12;if(scenario==6)return 0;if(scenario==7)return -11;size_t remain=strlen(response)-cursor;if(!remain)return 0;size_t k=remain>3?3:remain;if(k>n)k=n;memcpy(b,response+cursor,k);cursor+=k;return (int)k;}
static int cl(int h){assert(h==3);closed++;return scenario==8?-3:0;}
static const struct probe_io io={stop,ticks,op,snd,rcv,cl};
static void run(int s,const char *resp,int expected,int http){scenario=s;closed=stopped=opens=sends=reads=0;clock_ms=0;cursor=0;request_used=0;memset(request_buf,0,sizeof request_buf);response=resp;if(s==9)stopped=1;struct probe_result r=probe_run(&io,1);assert(r.rc==expected&&r.http==http);assert(closed==(s!=1&&s!=9));assert(opens==(s!=9));assert(r.opened==(s!=1&&s!=9));assert(r.close_rc==(s==8?-3:0));if(s==5)assert(reads==16);if(s==0){assert(sends>1);assert(!strcmp(request_buf,"GET /signal HTTP/1.1\r\nHost: webtrx.live\r\nConnection: close\r\nUser-Agent: IC705-WebTRX-Probe/0.1\r\n\r\n"));}}
int main(void){run(0,"HTTP/1.1 401 Unauthorized\r\n",0,401);run(0,"HTTP/1.0 426 Upgrade Required\r\n",0,426);run(0,"HTTP/1.1 200 OK\r\n",0,200);run(0,"NOT HTTP\r\n",PROBE_BAD_HTTP,0);run(0,"HTTP/1.1 999 BAD\r\n",PROBE_BAD_HTTP,0);run(0,"HTTP/1.1 20X Bad\r\n",PROBE_BAD_HTTP,0);run(1,"",-11,0);run(2,"",-12,0);run(3,"",PROBE_SHORT,0);run(4,"",PROBE_STOP,0);run(5,"",PROBE_TIMEOUT,0);run(6,"",PROBE_SHORT,0);run(7,"",-11,0);run(8,"HTTP/1.1 403 Forbidden\r\n",0,403);run(9,"",PROBE_STOP,0);char big[300];memset(big,'X',sizeof big-1);big[sizeof big-1]=0;run(0,big,PROBE_LIMIT,0);puts("PASS: 16 host probe cases");}
