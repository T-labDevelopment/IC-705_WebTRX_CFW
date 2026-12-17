#include "recovery_gate.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    recovery_boot_facts b = {true,true,false,false,false,true,true,true,true};
    assert(recovery_boot_decide(&b)==RECOVERY_NORMAL);
    b.safe_key_held=true;
    assert(recovery_boot_decide(&b)==RECOVERY_STOCK_ONLY);
    b.recovery_key_held=true;
    assert(recovery_boot_decide(&b)==RECOVERY_STOCK_ONLY);
    b.safe_key_held=false;
    assert(recovery_boot_decide(&b)==RECOVERY_PREFLIGHT);
    b.recovery_mapping_disjoint=false;
    assert(recovery_boot_decide(&b)==RECOVERY_STOCK_ONLY);
    b.recovery_mapping_disjoint=true;b.recovery_exact_chord=false;
    assert(recovery_boot_decide(&b)==RECOVERY_STOCK_ONLY);
    b.recovery_exact_chord=true;b.recovery_hold_qualified=false;
    assert(recovery_boot_decide(&b)==RECOVERY_STOCK_ONLY);
    b.recovery_hold_qualified=true;
    assert(recovery_boot_decide(&b)==RECOVERY_PREFLIGHT);
    b.stock_reset_key_held=true;
    assert(recovery_boot_decide(&b)==RECOVERY_STOCK_ONLY);
    b.stock_reset_key_held=false;b.key_sampling_valid=false;
    assert(recovery_boot_decide(&b)==RECOVERY_STOCK_ONLY);
    b.key_sampling_valid=true;b.early_hook_verified=false;
    assert(recovery_boot_decide(&b)==RECOVERY_STOCK_ONLY);
    b.early_hook_verified=true;b.recovery_key_held=false;b.cfw_resources_ok=false;
    assert(recovery_boot_decide(&b)==RECOVERY_STOCK_ONLY);
    assert(recovery_boot_decide(0)==RECOVERY_STOCK_ONLY);
    recovery_preflight f={true,true,true,true,true,true,true,true,true,true,true};
    assert(recovery_check(RECOVERY_PREFLIGHT,&f)==RECOVERY_REQUEST_STOCK_UPDATE);
    assert(recovery_check(RECOVERY_NORMAL,&f)==RECOVERY_HOLD);
    assert(recovery_check(RECOVERY_STOCK_ONLY,&f)==RECOVERY_HOLD);
    assert(recovery_check(RECOVERY_PREFLIGHT,0)==RECOVERY_HOLD);
    bool *conditions[]={&f.explicit_local_request,&f.sd_file_staged_and_immutable,
      &f.exact_stock_j140_sha256,&f.correct_radio_region,&f.stock_updater_validated,
      &f.protected_regions_preserved,&f.activation_path_verified,&f.stable_power,
      &f.rf_inhibited,&f.services_quiescent,&f.no_update_in_progress};
    for (unsigned i=0;i<sizeof conditions/sizeof conditions[0];++i) {
        *conditions[i]=false;
        assert(recovery_check(RECOVERY_PREFLIGHT,&f)==RECOVERY_HOLD);
        *conditions[i]=true;
    }
    puts("PASS: 28 recovery policy assertions");
    return 0;
}
