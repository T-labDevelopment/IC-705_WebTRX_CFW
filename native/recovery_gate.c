#include "recovery_gate.h"
recovery_boot recovery_boot_decide(const recovery_boot_facts *f)
{
    if (!f || !f->early_hook_verified || !f->key_sampling_valid)
        return RECOVERY_STOCK_ONLY;
    /* Stock reset gesture retains precedence, never invokes CFW updater. */
    if (f->stock_reset_key_held ||
        (f->safe_key_held && f->recovery_key_held))
        return RECOVERY_STOCK_ONLY;
    if (f->recovery_key_held) {
        if (!f->recovery_mapping_disjoint || !f->recovery_exact_chord ||
            !f->recovery_hold_qualified)
            return RECOVERY_STOCK_ONLY;
        return RECOVERY_PREFLIGHT;
    }
    if (f->safe_key_held || !f->cfw_resources_ok)
        return RECOVERY_STOCK_ONLY;
    return RECOVERY_NORMAL;
}
recovery_action recovery_check(recovery_boot mode, const recovery_preflight *f)
{
    if (mode != RECOVERY_PREFLIGHT || !f) return RECOVERY_HOLD;
    if (!f->explicit_local_request ||
        !f->sd_file_staged_and_immutable ||
        !f->exact_stock_j140_sha256 ||
        !f->correct_radio_region ||
        !f->stock_updater_validated ||
        !f->protected_regions_preserved ||
        !f->activation_path_verified ||
        !f->stable_power ||
        !f->rf_inhibited ||
        !f->services_quiescent ||
        !f->no_update_in_progress)
        return RECOVERY_HOLD;
    return RECOVERY_REQUEST_STOCK_UPDATE;
}
