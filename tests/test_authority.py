import unittest
from native.authority import Authority, Mode

class TestAuthority(unittest.TestCase):
    def ready(self):
        a = Authority()
        a.link_up()
        self.assertTrue(a.operator_join("s1"))
        self.assertTrue(a.acquired(a.epoch, True, True))
        return a

    def test_management_only(self):
        a=Authority(); a.link_up()
        self.assertEqual(a.mode, Mode.WAIT)
        self.assertFalse(a.overlay)
        self.assertFalse(a.command_allowed("s1",0,0,True))

    def test_requires_lock_and_sync(self):
        a=Authority(); a.link_up(); a.operator_join("s1")
        self.assertFalse(a.command_allowed("s1",a.epoch,0,True))
        self.assertFalse(a.acquired(a.epoch,True,False))
        self.assertEqual(a.mode,Mode.RELEASE)
        self.assertTrue(a.released(a.epoch,True,True))
        self.assertEqual(a.mode,Mode.LOCAL)
        self.assertTrue(a.monitor)

    def test_local_override_keeps_session(self):
        a=self.ready(); old=a.epoch
        self.assertTrue(a.local_unlock())
        self.assertEqual(a.mode,Mode.RELEASE)
        self.assertFalse(a.command_allowed("s1",old,0,True))
        self.assertTrue(a.released(a.epoch,True,True))
        self.assertEqual(a.mode,Mode.LOCAL)
        self.assertEqual(a.session,"s1")
        self.assertTrue(a.monitor)
        self.assertFalse(a.overlay)

    def test_no_remote_relock(self):
        a=self.ready(); a.local_unlock(); a.released(a.epoch,True,True)
        self.assertFalse(a.operator_join("s2"))
        self.assertFalse(a.command_allowed("s1",a.epoch,100,True))
        self.assertEqual(a.mode,Mode.LOCAL)

    def test_regrant_requires_fresh_epoch(self):
        a=self.ready(); old=a.epoch
        a.local_unlock(); a.released(a.epoch,True,True)
        self.assertTrue(a.local_relock())
        self.assertFalse(a.acquired(old,True,True))
        self.assertTrue(a.acquired(a.epoch,True,True))
        self.assertFalse(a.command_allowed("s1",old,99,True))
        self.assertTrue(a.command_allowed("s1",a.epoch,0,True))

    def test_duplicate_and_wrong_session(self):
        a=self.ready()
        self.assertFalse(a.command_allowed("other",a.epoch,0,True))
        self.assertTrue(a.command_allowed("s1",a.epoch,2,True))
        self.assertFalse(a.command_allowed("s1",a.epoch,2,True))
        self.assertFalse(a.command_allowed("s1",a.epoch,1,True))

    def test_stock_interlock(self):
        a=self.ready()
        self.assertFalse(a.command_allowed("s1",a.epoch,0,False))
        self.assertFalse(a.command_allowed("s1",a.epoch,0,True))
        self.assertTrue(a.command_allowed("s1",a.epoch,1,True))

    def test_release_failure_latches_fault(self):
        a=self.ready(); a.local_unlock()
        self.assertFalse(a.released(a.epoch,False,True))
        self.assertEqual(a.mode,Mode.FAULT)
        self.assertTrue(a.monitor)
        self.assertFalse(a.local_relock())
        self.assertFalse(a.command_allowed("s1",a.epoch,0,True))
        a.link_down(); a.link_up()
        self.assertEqual(a.mode,Mode.FAULT)

    def test_link_loss_and_reconnect(self):
        a=self.ready(); old=a.epoch
        a.link_down()
        self.assertFalse(a.monitor)
        self.assertFalse(a.command_allowed("s1",old,0,True))
        a.link_up()
        self.assertFalse(a.operator_join("s2"))
        self.assertTrue(a.released(a.epoch,True,True))
        self.assertEqual(a.mode,Mode.WAIT)
        self.assertIsNone(a.session)
        self.assertFalse(a.monitor)
        self.assertFalse(a.overlay)

    def test_leave_and_wrong_operator(self):
        a=self.ready()
        self.assertFalse(a.operator_leave("s2"))
        self.assertTrue(a.operator_leave("s1"))
        self.assertFalse(a.monitor)
        self.assertTrue(a.released(a.epoch,True,True))
        self.assertEqual(a.mode,Mode.WAIT)

    def test_late_acquire_callback(self):
        a=Authority(); a.link_up(); a.operator_join("s1"); old=a.epoch
        a.local_unlock()
        self.assertFalse(a.acquired(old,True,True))
        self.assertEqual(a.mode,Mode.RELEASE)

    def test_link_loss_during_release(self):
        a=self.ready(); a.local_unlock(); old=a.epoch
        a.link_down()
        self.assertFalse(a.released(old,True,True))
        self.assertTrue(a.released(a.epoch,True,True))
        self.assertEqual(a.mode,Mode.OFFLINE)

if __name__ == "__main__":
    unittest.main()
