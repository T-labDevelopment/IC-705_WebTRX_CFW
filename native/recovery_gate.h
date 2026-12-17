#ifndef WTRX_RECOVERY_GATE_H
#define WTRX_RECOVERY_GATE_H
#include <stdbool.h>
#include <stdint.h>
/* Host-testable policy only. No I/O, key scanning or flash writes.
 * The future privileged stock adapter must establish each fact independently.
 * Unknown facts remain false; do not derive trust from SD metadata alone. */
typedef enum {
    RECOVERY_NORMAL = 0,
    RECOVERY_STOCK_ONLY,
    RECOVERY_PREFLIGHT
} recovery_boot;
typedef enum {
    RECOVERY_HOLD = 0,
    RECOVERY_REQUEST_STOCK_UPDATE
} recovery_action;
typedef struct {
    bool early_hook_verified;
    bool key_sampling_valid;
    bool safe_key_held;
    bool recovery_key_held;
    bool stock_reset_key_held;
    bool cfw_resources_ok;
    bool recovery_mapping_disjoint; /* independently verified against all stock boot gestures */
    bool recovery_exact_chord; /* only intended keys; no extras or PTT */
    bool recovery_hold_qualified; /* continuous debounced hold, not just a sample */
} recovery_boot_facts;
typedef struct {
    bool explicit_local_request;
    bool sd_file_staged_and_immutable;
    bool exact_stock_j140_sha256;
    bool correct_radio_region;
    bool stock_updater_validated;
    bool protected_regions_preserved;
    bool activation_path_verified;
    bool stable_power;
    bool rf_inhibited;
    bool services_quiescent;
    bool no_update_in_progress;
} recovery_preflight;
recovery_boot recovery_boot_decide(const recovery_boot_facts *f);
recovery_action recovery_check(recovery_boot mode, const recovery_preflight *f);
#endif
