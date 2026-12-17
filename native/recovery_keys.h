#ifndef WTRX_RECOVERY_KEYS_H
#define WTRX_RECOVERY_KEYS_H
#include <stdint.h>
#include <stdbool.h>
#define RECOVERY_HOLD_MS 5000u
#define RECOVERY_MAX_SAMPLE_GAP_MS 100u
typedef enum { KEY_IDLE, KEY_HOLDING, KEY_DENIED, KEY_QUALIFIED } recovery_key_state;
typedef struct {
    recovery_key_state state;
    uint32_t first_ms, last_ms, chord;
} recovery_key_tracker;
/* Logical bit masks only, not actual IC-705 GPIO/scan codes. One tracker per boot.
 * Mapping must be validated independently, including stock service gestures.
 * first sample must be a trustworthy boot-time snapshot, not a later key event.
 * Caller must include ALL keys, PTT and stock-reserved states; POWER excluded
 * only after independently verifying the ordinary power-on gesture. */
void recovery_keys_begin(recovery_key_tracker *t, uint32_t chord,
    uint32_t forbidden, bool mapping_verified, bool boot_snapshot_valid,
    uint32_t pressed, uint32_t now_ms);
recovery_key_state recovery_keys_sample(recovery_key_tracker *t,
    bool valid, uint32_t pressed, uint32_t now_ms);
#endif
