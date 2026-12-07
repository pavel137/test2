#pragma once

#define CRC32_INIT_VALUE 0xFFFFFFFFUL
#define CRC32_XOR_VALUE  0xFFFFFFFFUL

#define NUM_BYTES 256

typedef unsigned int CRC32_t;

void CRC32_Init(CRC32_t *pulCRC);
void CRC32_ProcessBuffer(CRC32_t *pulCRC, const void *p, int len);
void CRC32_Final(CRC32_t *pulCRC);

CRC32_t CRC32_GetTableEntry(unsigned int slot);

inline CRC32_t CRC32_ProcessSingleBuffer(const void *p, int len)
{
	CRC32_t crc;

	CRC32_Init(&crc);
	CRC32_ProcessBuffer(&crc, p, len);
	CRC32_Final(&crc);

	return crc;
}

template <typename T>
inline T DWordSwapC(T dw)
{
	unsigned int temp;

	temp = *((unsigned int*)&dw) >> 24;
	temp |= ((*((unsigned int*)&dw) & 0x00FF0000) >> 8);
	temp |= ((*((unsigned int*)&dw) & 0x0000FF00) << 8);
	temp |= ((*((unsigned int*)&dw) & 0x000000FF) << 24);

	return *((T*)&temp);
}

inline long LittleLong(long val)
{
	int test = 1;
	return (*(char*)&test == 1) ? val : DWordSwapC(val);
}

