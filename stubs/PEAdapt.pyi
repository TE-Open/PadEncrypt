from collections.abc import Callable as Callable
from ctypes import CDLL

class PadEncryptSL:
    SL: CDLL
    encrypt: Callable[[pointUB, pointUB, int, int, int, pointUB, int], None]
    decrypt: Callable[[pointUB, pointUB, int, int, int, int, pointUB, int], None]
    def __init__(self, path: str = '') -> None: ...
