from collections.abc import Callable as Callable
from ctypes import CDLL, _Pointer, c_int, c_int64, c_ubyte

class PadEncryptSL:
    SL: CDLL
    encrypt: Callable[[_Pointer[c_ubyte], _Pointer[c_ubyte], c_int, c_int64, c_ubyte, _Pointer[c_ubyte], c_int], None]
    decrypt: Callable[[_Pointer[c_ubyte], _Pointer[c_ubyte], c_int, c_int64, c_int64, c_ubyte, _Pointer[c_ubyte], c_int], None]
    def __init__(self, path: str = '') -> None: ...
