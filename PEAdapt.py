import os
import pathlib
import platform
from collections.abc import Callable
from ctypes import CDLL, POINTER, Array, _Pointer, c_int, c_int64, c_ubyte
from typing import TYPE_CHECKING


class PadEncryptSL:
	#this class is used to access the functions in the shared library
	def __init__(self, path: str = ""):
		#check the operating system and get the path for the shared library
		system = platform.system()
		if system == "Windows":
			slext = "dll"
		elif system == "Linux":
			slext = "so"
		else:
			raise RuntimeError("Must run on windows or Linux system")
		libname = "PadEncrypt." + slext
		baseDir = pathlib.Path(__file__).parent.absolute()
		if path == "": path = os.path.join(os.path.join(os.path.join(baseDir, "SL"), "PadEncrypt"), libname)
		#try to load the shared library from the either path
		try:
			self.SL: CDLL = CDLL(path)
		except FileNotFoundError, OSError:
			self.SL = CDLL(os.path.join(baseDir, libname))
		#if the shared library was successfully loaded, we specify the return types and arguments for the various functions
		if TYPE_CHECKING:
			pointUB = _Pointer[c_ubyte] | Array[c_ubyte]
		#load the encrypt function
		self.encrypt: Callable[[pointUB, pointUB, int, int, int, pointUB, int], None] = self.SL.Encrypt
		self.encrypt.argtypes = [POINTER(c_ubyte), POINTER(c_ubyte), c_int, c_int64, c_ubyte, POINTER(c_ubyte), c_int]
		self.encrypt.restype = None
		#load the decrypt function
		self.decrypt: Callable[[pointUB, pointUB, int, int, int, int, pointUB, int], None] = self.SL.Decrypt
		self.decrypt.argtypes = [POINTER(c_ubyte), POINTER(c_ubyte), c_int, c_int64, c_int64, c_ubyte, POINTER(c_ubyte), c_int]
		self.decrypt.restype = None