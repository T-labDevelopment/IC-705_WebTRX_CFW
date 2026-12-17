#ifndef WTRX_P2P_SESSION_H
#define WTRX_P2P_SESSION_H
#include <stdint.h>
#include <stdbool.h>
/* Normalized events, not wire JSON. All calls serialized by the future adapter.
 * IDs are validated NUL-terminated strings by the caller; no network I/O here. */
#define WTRX_ID_MAX 128u
typedef enum { WTRX_OFFLINE, WTRX_WAIT, WTRX_OFFER, WTRX_NEGOTIATE,
               WTRX_CONNECTED, WTRX_CLOSING, WTRX_FAULT } wtrx_phase;
typedef enum { WTRX_REJECT, WTRX_ACCEPT, WTRX_DEFER, WTRX_DUPLICATE } wtrx_result;
typedef struct {
    wtrx_phase phase;
    bool authenticated;
    uint32_t generation;
    char session[WTRX_ID_MAX+1];
    char retired[WTRX_ID_MAX+1];
} wtrx_session;
void wtrx_init(wtrx_session *s);
void wtrx_management(wtrx_session *s, bool accepted);
wtrx_result wtrx_start(wtrx_session *s, const char *id, const char *transport);
wtrx_result wtrx_offer(wtrx_session *s, const char *id);
wtrx_result wtrx_ice(wtrx_session *s, const char *id);
bool wtrx_peer_ready(wtrx_session *s, uint32_t generation);
bool wtrx_end(wtrx_session *s, const char *id);
bool wtrx_peer_closed(wtrx_session *s, uint32_t generation, bool success);
bool wtrx_monitor(const wtrx_session *s);
/* Local override is handled by authority; it MUST NOT call wtrx_end.
 * monitor() is not a permission to change radio state or transmit. */
#endif
