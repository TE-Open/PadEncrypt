import os
import pathlib
import platform
from ctypes import c_int, c_ubyte, c_int64, POINTER, CDLL

class PadEncryptSL:
	#this class is used to access the functions in the shared library
	def __init__(self, path = None):
		#check the operating system and get the path for the shared library
		system = platform.system()
		if system == "Windows":
			slext = "dll"
		elif system == "Linux":
			slext = "so"
		else:
			print("Must run on windows or Linux system\n")
			self.isValid = False
			return
		libname = "PadEncrypt." + slext
		baseDir = pathlib.Path(__file__).parent.absolute()
		if path is None: path = os.path.join(os.path.join(os.path.join(baseDir, "SL"), "PadEncrypt"), libname)
		path2 = os.path.join(baseDir, libname)
		#try to load the shared library from the either path
		self.isValid = False
		try:
			self.SL = CDLL(path)
			self.isValid = True
		except Exception as e:
			print("Library not found at " + path + "\nLooking in " + path2)
			self.SL = CDLL(path2)
			self.isValid = True
		#if the shared library was successfully loaded, we specify the return types and arguments for the various functions
		if self.isValid:
			#load the encrypt function
			self.encrypt = self.SL.Encrypt
			self.encrypt.argtypes = [POINTER(c_ubyte), POINTER(c_ubyte), c_int, c_int64, c_ubyte, POINTER(c_ubyte), c_int]
			#load the decrypt function
			self.decrypt = self.SL.Decrypt
			self.decrypt.argtypes = [POINTER(c_ubyte), POINTER(c_ubyte), c_int, c_int64, c_int64, c_ubyte, POINTER(c_ubyte), c_int]
