#include "recovery_keys.h"
#include <assert.h>
#include <stdio.h>
#define CHORD 3u
#define RESERVED 12u
static recovery_key_tracker start(uint32_t tick){
    recovery_key_tracker t;
    recovery_keys_begin(&t,CHORD,RESERVED,true,true,CHORD,tick);
    assert(t.state==KEY_HOLDING);return t;
}
static void complete(uint32_t tick){
    recovery_key_tracker t=start(tick);
    for(uint32_t i=50;i<5000;i+=50)
        assert(recovery_keys_sample(&t,true,CHORD,tick+i)==KEY_HOLDING);
    assert(recovery_keys_sample(&t,true,CHORD,tick+5000u)==KEY_QUALIFIED);
}
int main(void){
    complete(0);complete(UINT32_MAX-1000u);
    recovery_key_tracker t=start(0);
    assert(recovery_keys_sample(&t,true,CHORD,101)==KEY_DENIED);
    assert(recovery_keys_sample(&t,true,CHORD,5000)==KEY_DENIED);
    t=start(0);assert(recovery_keys_sample(&t,true,1,50)==KEY_DENIED);
    assert(recovery_keys_sample(&t,true,CHORD,100)==KEY_DENIED);
    t=start(0);assert(recovery_keys_sample(&t,true,7,50)==KEY_DENIED);
    t=start(0);assert(recovery_keys_sample(&t,false,CHORD,50)==KEY_DENIED);
    t=start(100);assert(recovery_keys_sample(&t,true,CHORD,99)==KEY_DENIED);
    recovery_keys_begin(&t,CHORD,RESERVED,true,true,0,0);
    assert(t.state==KEY_IDLE);
    assert(recovery_keys_sample(&t,true,CHORD,5000)==KEY_IDLE);
    recovery_keys_begin(&t,CHORD,RESERVED,false,true,CHORD,0);assert(t.state==KEY_DENIED);
    recovery_keys_begin(&t,CHORD,RESERVED,true,false,CHORD,0);assert(t.state==KEY_DENIED);
    recovery_keys_begin(&t,5,RESERVED,true,true,5,0);assert(t.state==KEY_DENIED);
    recovery_keys_begin(&t,1,RESERVED,true,true,1,0);assert(t.state==KEY_DENIED);
    recovery_keys_begin(&t,19,RESERVED,true,true,19,0);assert(t.state==KEY_DENIED);
    recovery_keys_begin(&t,0,RESERVED,true,true,0,0);assert(t.state==KEY_DENIED);
    recovery_keys_begin(&t,CHORD,RESERVED,true,true,1,0);assert(t.state==KEY_DENIED);
    recovery_keys_begin(&t,CHORD,RESERVED,true,true,7,0);assert(t.state==KEY_DENIED);
    puts("PASS: recovery key timing and fail-closed cases");return 0;
}
