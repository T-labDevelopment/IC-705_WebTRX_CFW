import copy
import unittest
from tools.audit_patch import audit, audit_ops, no_duplicates, STOCK_MD5

def fixture():
    return {"input":{"file":"705J141.dat","md5":STOCK_MD5},
            "load_address":0x20005000,"image_size":32,
            "ops":[{"at":"0x20005000","hex":"0102"},
                   {"at":"0x20005004","copy_from":"0x20005008","len":3}]}

class AuditTest(unittest.TestCase):
    def test_main_hold(self):
        r=audit(fixture())
        self.assertEqual(r["main"]["requested_bytes"],5)
        self.assertEqual(r["policy"],"HOLD_UNVERIFIED")
        self.assertFalse(r["deployment_authorized"])
    def test_boot_block(self):
        p=fixture();p["bootstrap"]={"ops":[{"at":"0x88","hex":"0102"}]}
        self.assertEqual(audit(p)["policy"],"BLOCK_BOOTSTRAP_SECTION")
    def test_empty_boot_block(self):
        p=fixture();p["bootstrap"]={"ops":[]}
        self.assertEqual(audit(p)["policy"],"BLOCK_BOOTSTRAP_SECTION")
    def test_overlap(self):
        r=audit_ops([{"at":"0x0","hex":"010203"},{"at":"0x2","hex":"0405"}],0,10)
        self.assertEqual((r["requested_bytes"],r["unique_target_bytes"],r["overlapping_ops"]),(5,4,1))
    def test_bounds(self):
        for op in [{"at":"0x20004fff","hex":"01"},{"at":"0x20005020","hex":"01"},
                   {"at":"0x20005000","copy_from":"0x20005020","len":1},
                   {"at":"0x20005000","copy_from":"0x20005000","len":0}]:
            p=fixture();p["ops"]=[op]
            with self.assertRaises(ValueError): audit(p)
    def test_schema(self):
        for op in [{"at":"0x20005000","hex":"0"},{"at":"0x20005000","hex":" 01"},
                   {"at":"0x20005000","hex":"01","len":1},
                   {"at":"0x20005000","copy_from":"0x20005000","len":True}]:
            p=fixture();p["ops"]=[op]
            with self.assertRaises(ValueError): audit(p)
    def test_wrong_target(self):
        p=fixture();p["input"]["md5"]="0"*32
        with self.assertRaises(ValueError): audit(p)
    def test_duplicate(self):
        with self.assertRaises(ValueError): no_duplicates([("ops",[]),("ops",[])])

if __name__=="__main__":
    unittest.main()
