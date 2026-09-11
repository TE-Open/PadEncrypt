#include "padEncrypt.h"
#include <stdlib.h>
//function prototypes
static void Hash(UBYTE *sourceStr, UBYTE *resultStr, int len, UBYTE keyFlag, uint64_t baseHash, UBYTE *staticKey, int keyLen);

void Encrypt(UBYTE *sourceStr, UBYTE *resultStr, int len, int64_t varKey, UBYTE keyFlag, UBYTE *staticKey, int keyLen){
	//this function encrypts the source string by combining a static and variable key to create a hash for xoring with the source string
	//get a random number
	srand((unsigned int) varKey);
	uint16_t randFactor = (uint16_t) ((rand() % 1024) + 1);
	//make sure the key flag is a 0 or 1
	UBYTE keyFlagAdj = keyFlag % 2;
	//build the hash info word and copy it into the result string
	uint8_t randStart = ((rand() % 2) << 1) | keyFlagAdj; //this is the place where the random factor starts in the hash info word
	uint16_t hashInfoWord = ((uint16_t) rand() << 1) ^ ((uint16_t) rand()); // start with random 16 bit unsigned integer
	hashInfoWord = hashInfoWord & 0xFFFC & (0xFFFF ^ (0x03FF << (randStart + 2))); //zero the first two UBYTEacters, as well as the 10 UBYTEacters required to store the random factor
	hashInfoWord = hashInfoWord | ((randFactor - 1) << (randStart + 2)) | randStart; //add the random start and the random factor (moved at the random start)
	UBYTE *hashInfoChar = (UBYTE *) &hashInfoWord;
	uint16_t infoKeyBase = 0xFFFF;
	UBYTE *infoKey = (keyLen > 2)? staticKey : (UBYTE *) &infoKeyBase;
    for (int i = 0; i < 2; i++){
		resultStr[i] = hashInfoChar[i] ^ infoKey[i];
    }
	//hash the source string and store the result in the result string
	Hash(sourceStr, resultStr + 2, len, keyFlagAdj, (uint64_t)(varKey * randFactor), staticKey, keyLen);
}

void Decrypt(UBYTE *sourceStr, UBYTE *resultStr, int len, int64_t varKey, int64_t varKeyAlter, UBYTE keyFlag, UBYTE *staticKey, int keyLen){
	//this function decrypts the source string by combining a static and variable key to create a hash for xoring with the source string
	//first get the hash info word form the beginning of the source string
	uint16_t hashInfoWord;
	UBYTE *hashInfoChar = (UBYTE *) &hashInfoWord;
	uint16_t infoKeyBase = 0xFFFF;
	UBYTE *infoKey = (keyLen > 2)? staticKey : (UBYTE *) &infoKeyBase;
    for (int i = 0; i < 2; i++){
		hashInfoChar[i] = sourceStr[i] ^ infoKey[i];
    }
	//get sent key flag from the hash info word
	UBYTE keyFlagSent = hashInfoWord & 1;
    //the choice between the two variables keys is made by checking whether the sent key flag and provided key flag match
    int64_t varKeyTrue = (keyFlagSent ^ keyFlag)? varKeyAlter : varKey;
    //retrieve the random factor as the ten bytes from the hash info word
	uint16_t randFactor = (0x3FF & (hashInfoWord >> ((hashInfoWord & 3) + 2))) + 1;
	//hash the source string and store the result in the result string
	Hash(sourceStr + 2, resultStr, len - 2, keyFlagSent, (uint64_t)(varKeyTrue * randFactor), staticKey, keyLen);
}

void Hash(UBYTE *sourceStr, UBYTE *resultStr, int len, UBYTE keyFlag, uint64_t baseHash, UBYTE *staticKey, int keyLen){
	//this function puts the result of the hash of the source string with the base hash in the result string
	uint64_t currentHash, encBuff, keyLenU;
	uint64_t encDef[] = {0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF};
	uint64_t *encPt;
	int hashPos, encPos, encLeft, encMiss;
	int i, j;
	uint8_t shift, antiShift;
	UBYTE *UBYTEHash = (UBYTE *) &currentHash;
	//check that the encyption key exists and that it is of length greater than 8, and replace it by the default otherwise
	if ((!staticKey) || (keyLen < 8)){
		staticKey = (UBYTE *) encDef;
		keyLen = 24;
	}
	//remix the base hash
	baseHash = baseHash ^ ((baseHash << 7) | (baseHash >> 57)) ^ ((baseHash << 15) | (baseHash >> 49)) ^ ((baseHash << 22) | (baseHash >> 42)) ^ ((baseHash << 31) | (baseHash >> 33)) ^ ((baseHash << 41) | (baseHash >> 23)) ^ ((baseHash << 47) | (baseHash >> 17)) ^ ((baseHash << 55) | (baseHash >> 9));
	//get an encryption sample
	keyLenU = (uint64_t) keyLen;
	encPos = (int)((baseHash + (uint64_t) len) % keyLenU);
	encLeft = keyLen - encPos;
	if (encLeft >= 8){
		//if the encryption position allows to take a 64 bit sample from the encryption key, do so
		encPt = (uint64_t *) &staticKey[encPos];
	}
	else {
		//otherwise, build the sample from the last bits of the key and get the rest from the beginning
		encBuff = 0;
		for (i = 0; i < encLeft; i++){
			encBuff |= ((uint64_t) staticKey[encPos + i]);
			encBuff = encBuff << 8;
		}
		encMiss = 8 - encLeft;
		for (i = 0; i < encMiss; i++){
			encBuff |= ((uint64_t) staticKey[i]);
			encBuff = encBuff << 8;
		}
		encPt = &encBuff;
	}
	//mix the hash with the current encryption sample
	currentHash = baseHash ^ *encPt;
	//set the first shift and antishift value
	shift = (currentHash % 7) + 1;
	antiShift = 64 - shift;
	//go through the source string and fill the result string with each UBYTEacter hashed with the current hash
	hashPos = 8;
	for (i = 0; i < len; i++){
		//check that the hash position is 8
		if (hashPos == 8){
			//if it is, we reset it to 0 and change the current hash
			hashPos = 0;
			//get an encryption sample
			encPos = (int)(((*encPt << shift) | (*encPt >> antiShift)) % keyLenU);
			encLeft = keyLen - encPos;
			if (encLeft >= 8){
				//if the encryption position allows to take a 64 bit sample from the encryption key, do so
				encPt = (uint64_t *) &staticKey[encPos];
			}
			else {
				//otherwise, build the sample from the last bits of the key and get the rest from the beginning
				encBuff = 0;
				for (j = 0; j < encLeft; j++){
					encBuff |= ((uint64_t) staticKey[encPos + j]);
					encBuff = encBuff << 8;
				}
				encMiss = 8 - encLeft;
				for (j = 0; j < encMiss; j++){
					encBuff |= ((uint64_t) staticKey[j]);
					encBuff = encBuff << 8;
				}
				encPt = &encBuff;
			}
			//calculate a new shift and apply it to the current hash
			shift = ((shift + 1) % 7) + 1;
			currentHash = currentHash << shift;
			//then we calculate the new shift and antishift, then rotate the base hash by that shift and xor it to the current hash
			shift = ((shift + 1) % 7) + 1;
			antiShift = 64 - shift;
			if (keyFlag){
				//if the key flag is on, we rotate to the left
				currentHash = currentHash ^ ((baseHash << shift) | (baseHash >> antiShift));
				currentHash ^= *encPt; //mix in the encryption sample
				currentHash = (currentHash << (shift + 7)) | (currentHash >> (antiShift - 7));
			}
			else {
				//otherwise, we rotate to the right
				currentHash = currentHash ^ ((baseHash >> shift) | (baseHash << antiShift));
				currentHash ^= *encPt; //mix in the encryption sample
				currentHash = (currentHash >> (shift + 7)) | (currentHash << (antiShift - 7));
			}
		}
		//encrypt the source string UBYTEatcer with the hash and put it in the reuslt string
		resultStr[i] = sourceStr[i] ^ UBYTEHash[hashPos++];
	}
}