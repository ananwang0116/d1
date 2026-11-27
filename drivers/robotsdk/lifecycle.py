"""Fail-closed control session state machine; backend integration still required.

No commands are sent by importing this file. A backend must identify and stop
all competing sources before returning from prepare(), verify SDK ownership,
and keep enforcing loss/timeout handling throughout the session.
"""

class ControlSession:
    def __init__(self, backend):
        self.backend = backend
        self.connected = False
        self.acquired = False
        self.closed = False

    def start(self):
        if self.connected or self.closed:
            raise RuntimeError('session cannot be reused')
        try:
            # Must fail if any command source cannot be safely stopped/verified.
            self.backend.prepare()
            self.backend.connect()
            self.connected = True
            self.backend.take_control()
            self.acquired = True
            self.backend.verify_ownership()
        except BaseException:
            self.close()
            raise
        return self

    def close(self):
        if self.closed:
            return []
        self.closed = True
        errors = []
        if self.acquired:
            for action in (self.backend.stop, self.backend.release_control):
                try:
                    action()
                except Exception as exc:
                    errors.append(str(exc))
        if self.connected:
            try:
                self.backend.disconnect()
            except Exception as exc:
                errors.append(str(exc))
        return errors

    def __enter__(self):
        return self.start()

    def __exit__(self, typ, value, traceback):
        errors = self.close()
        if errors and typ is None:
            raise RuntimeError('control cleanup failed: ' + '; '.join(errors))
        return False
