#ifndef PROBE_H
#define PROBE_H
#include <stdint.h>
#include <stddef.h>
#define PROBE_TIMEOUT (-12)
#define PROBE_STOP (-100)
#define PROBE_SHORT (-101)
#define PROBE_BAD_HTTP (-102)
#define PROBE_LIMIT (-103)
#define PROBE_HOST "webtrx.live"
struct probe_io {
    int (*stop)(void);
    uint32_t (*ticks)(void);
    int (*open)(const char *,uint32_t,uint32_t,uint32_t);
    int (*send)(int,const void *,uint32_t,uint32_t);
    int (*recv)(int,void *,uint32_t,uint32_t);
    int (*close)(int);
};
struct probe_result { int opened, http, close_rc, rc; uint32_t elapsed_ms; };
/* No credentials, no WebSocket upgrade, no app registration. TLS flag supplied by caller. */
struct probe_result probe_run(const struct probe_io *io, uint32_t flags);
#endif
