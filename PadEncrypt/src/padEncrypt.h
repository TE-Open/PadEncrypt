//*** PadEncrypt Header ***//

#pragma once
#include <stdint.h>
#define UBYTE unsigned char
//***** function prototypes *****//
void Encrypt(UBYTE *sourceStr, UBYTE *resultStr, int len, int64_t varKey, UBYTE keyFlag, UBYTE *staticKey, int keyLen);
void Decrypt(UBYTE *sourceStr, UBYTE *resultStr, int len, int64_t varKey, int64_t varKeyAlter, UBYTE keyFlag, UBYTE *staticKey, int keyLen);