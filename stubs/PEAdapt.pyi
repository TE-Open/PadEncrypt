from collections.abc import Callable as Callable
from ctypes import CDLL

class PadEncryptSL:
    SL: CDLL
    encrypt: Callable[[pointUB, pointUB, u_int, u_int64, u_ubyte, pointUB, u_int], None]
    decrypt: Callable[[pointUB, pointUB, u_int, u_int64, u_int64, u_ubyte, pointUB, u_int], None]
    def __init__(self, path: str = '') -> None: ...
