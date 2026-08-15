//*** PadEncrypt Header ***//

#pragma once
#include <stdint.h>
//***** function prototypes *****//
void Encrypt(char *sourceStr, char *resultStr, int len, int64_t varKey, char keyFlag, char *staticKey, int keyLen);
void Decrypt(char *sourceStr, char *resultStr, int len, int64_t varKey, int64_t varKeyAlter, char keyFlag, char *staticKey, int keyLen);