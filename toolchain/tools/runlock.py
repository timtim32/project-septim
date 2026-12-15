# The game folder's run lock (viblivion-run.lock), shared by bench.py and vibctl so their runs queue behind each other
# instead of sharing the game and its shader cache. An exclusive OS file lock (flock, or LockFileEx through msvcrt):
# the OS frees it when the holder dies, so a lock is never stale. The file holds who has it, for the waiting side to
# name. The user's own game takes no lock.
import json, os, time

LOCK_NAME = 'viblivion-run.lock'
# Windows locks a byte range, which no other process can then read: lock one byte far past the holder's JSON, so the
# waiting side can still read who holds it.
WIN_LOCK_OFFSET = 1 << 30


class RunLock:
    def __init__(self, game_dir):
        self.path = os.path.join(game_dir, LOCK_NAME)
        self.f = None

    def holder(self):
        """Who holds it, as written by the holder ('' when unknown)."""
        try:
            d = json.loads(open(self.path).read() or '{}')
        except (OSError, ValueError):
            return ''
        if not d:
            return ''
        when = time.strftime('%H:%M:%S', time.localtime(d['started'])) if 'started' in d else '?'
        return f'{d.get("tool", "?")} pid {d.get("pid", "?")} since {when}: {d.get("run", "")}'

    def try_take(self):
        f = open(self.path, 'a+')
        try:
            if os.name == 'nt':
                import msvcrt
                f.seek(WIN_LOCK_OFFSET)
                msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(f.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            f.close()
            return False
        self.f = f
        return True

    def take(self, wait=True, on_wait=None):
        """Takes the lock; with wait, polls until it is free (on_wait(holder) once). False if busy and not waiting."""
        told = False
        while not self.try_take():
            if not wait:
                return False
            if on_wait and not told:
                on_wait(self.holder())
                told = True
            time.sleep(1)
        return True

    def write(self, **info):
        info.setdefault('pid', os.getpid())
        info.setdefault('started', time.time())
        self.f.seek(0)
        self.f.truncate()
        self.f.write(json.dumps(info))
        self.f.flush()

    def release(self):
        if not self.f:
            return
        try:
            self.f.seek(0)
            self.f.truncate()   # no holder to name
            if os.name == 'nt':
                import msvcrt
                self.f.seek(WIN_LOCK_OFFSET)
                msvcrt.locking(self.f.fileno(), msvcrt.LK_UNLCK, 1)
            else:
                import fcntl
                fcntl.flock(self.f.fileno(), fcntl.LOCK_UN)
        finally:
            self.f.close()
            self.f = None
