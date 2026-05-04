//*** PadEncrypt Header ***//

#pragma once
#include <stdint.h>
#ifdef BUILD_DLL
	#define DLL_EXPORT __declspec(dllexport)
#else
	#define DLL_EXPORT
#endif
//***** function prototypes *****//
DLL_EXPORT void Encrypt(char *sourceStr, char *resultStr, int len, int64_t varKey, char keyFlag, char *staticKey, int keyLen);
DLL_EXPORT void Decrypt(char *sourceStr, char *resultStr, int len, int64_t varKey, int64_t varKeyAlter, char keyFlag, char *staticKey, int keyLen);