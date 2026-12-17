"""Host-only reference model. No radio IO, sockets, PTT or firmware hooks."""
from dataclasses import dataclass
from enum import Enum, auto

class Mode(Enum):
    OFFLINE = auto()
    WAIT = auto()
    ACQUIRE = auto()
    REMOTE = auto()
    RELEASE = auto()
    LOCAL = auto()
    FAULT = auto()

@dataclass
class Authority:
    mode: Mode = Mode.OFFLINE
    connected: bool = False
    session: str | None = None
    epoch: int = 0
    last_seq: int = -1
    overlay: bool = False  # WebTRX-owned lock, not stock manual lock
    target: Mode = Mode.OFFLINE

    def link_up(self):
        self.connected = True
        if self.mode == Mode.OFFLINE:
            self.mode = Mode.WAIT

    def operator_join(self, session):
        # Caller must authenticate and explicitly establish operator intent.
        if not session or not self.connected or self.mode != Mode.WAIT or self.session:
            return False
        self.session = session
        self.mode = Mode.ACQUIRE
        self.epoch += 1
        self.last_seq = -1
        return True

    def acquired(self, epoch, lock_ok, synced):
        if self.mode != Mode.ACQUIRE or epoch != self.epoch:
            return False
        # Adapter reports verified lock state and fresh state synchronization.
        self.overlay = bool(lock_ok)
        if lock_ok and synced:
            self.mode = Mode.REMOTE
            return True
        self._release(Mode.LOCAL)
        return False

    def _release(self, target):
        # Stop granting new commands BEFORE adapter attempts TX stop / unlock.
        self.epoch += 1
        self.last_seq = -1
        self.target = target
        self.mode = Mode.RELEASE

    def local_unlock(self):
        # Invoked only for genuine local stock unlock event, never a remote command.
        if self.mode not in (Mode.REMOTE, Mode.ACQUIRE):
            return False
        self._release(Mode.LOCAL)
        return True

    def released(self, epoch, tx_stopped, overlay_removed):
        if self.mode != Mode.RELEASE or epoch != self.epoch:
            return False
        if not tx_stopped or not overlay_removed:
            self.mode = Mode.FAULT
            return False
        self.overlay = False
        self.mode = Mode.WAIT if self.target == Mode.OFFLINE and self.connected else self.target
        return True

    def local_relock(self):
        # Tentative explicit regrant gesture; not a network event.
        if self.mode != Mode.LOCAL or not self.connected or not self.session:
            return False
        self.mode = Mode.ACQUIRE
        self.epoch += 1
        self.last_seq = -1
        return True

    def operator_leave(self, session):
        if self.session != session or session is None:
            return False
        self.session = None
        target = Mode.WAIT if self.connected else Mode.OFFLINE
        if self.mode == Mode.FAULT:
            return True
        if self.mode in (Mode.REMOTE, Mode.ACQUIRE, Mode.RELEASE):
            self._release(target)
        else:
            self.mode = target
        return True

    def link_down(self):
        self.connected = False
        self.session = None
        if self.mode == Mode.FAULT:
            return
        if self.mode in (Mode.REMOTE, Mode.ACQUIRE, Mode.RELEASE):
            self._release(Mode.OFFLINE)
        else:
            self.mode = Mode.OFFLINE

    def command_allowed(self, session, epoch, seq, stock_permits):
        # Serialized event loop only. Real adapter must check atomically with
        # the actual operation and use its own stock interlocks.
        if (self.mode != Mode.REMOTE or not self.connected or not self.overlay
                or not self.session or session != self.session or epoch != self.epoch
                or seq < 0 or seq <= self.last_seq):
            return False
        self.last_seq = seq
        return bool(stock_permits)

    @property
    def monitor(self):
        return self.connected and self.session is not None
