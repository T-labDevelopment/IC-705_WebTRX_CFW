#include "recovery_keys.h"
void recovery_keys_begin(recovery_key_tracker *t, uint32_t chord,
    uint32_t forbidden, bool mapping_verified, bool boot_snapshot_valid,
    uint32_t pressed, uint32_t now_ms)
{
    t->state=KEY_DENIED;
    t->first_ms=now_ms;t->last_ms=now_ms;t->chord=chord;
    if (!mapping_verified || !boot_snapshot_valid || (chord & forbidden))
        return;
    /* Exactly two distinct bits. */
    if (!chord) return;
    uint32_t rest=chord & (chord-1u);
    if (!rest || (rest & (rest-1u))) return;
    if (pressed==chord) t->state=KEY_HOLDING;
    else if (!pressed) t->state=KEY_IDLE;
}
recovery_key_state recovery_keys_sample(recovery_key_tracker *t,
    bool valid, uint32_t pressed, uint32_t now_ms)
{
    /* No re-arming later in the same boot; qualification is a one-shot result.
     * Adapter consumes it only during verified early boot, then discards tracker. */
    if (t->state!=KEY_HOLDING) return t->state;
    uint32_t gap=now_ms-t->last_ms;
    if (!valid || pressed!=t->chord || gap>RECOVERY_MAX_SAMPLE_GAP_MS) {
        t->state=KEY_DENIED;return t->state;
    }
    t->last_ms=now_ms;
    if (now_ms-t->first_ms>=RECOVERY_HOLD_MS) t->state=KEY_QUALIFIED;
    return t->state;
}
