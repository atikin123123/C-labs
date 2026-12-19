#include<stdint.h>
#include<stdlib.h>
#include<time.h>

#define SEARCH_ROM        0xF0
#define READ_ROM          0x33
#define MATCH_ROM         0x55
#define SKIP_ROM          0xCC
#define ALARM_SEARCH      0xEC

#define CONVERT_T         0x44
#define WRITE_SCRATCHPAD  0x4E
#define READ_SCRATCHPAD   0xBE
#define COPY_SCRATCHPAD   0x48
#define RECALL_E2         0xB8
#define READ_POWER_SUPPLY 0xB4

struct scratchpad
{
	int16_t temperature;
	int8_t T_H;
	int8_t T_L;
	uint8_t config;
	uint8_t reserved_1;
	uint8_t reserved_2;
	uint8_t reserved_3;
	uint8_t CRC;
	int16_t tempLogs[100];
};

int fillScratchpad(uintptr_t address) 
{
	struct scratchpad *sPtr = (struct scratchpad *) address;
	
	srand(time(NULL));
	
	uint8_t negOrPos = rand() % 2;
	
	if (negOrPos) 
	{
		(*sPtr).temperature = (uint16_t) rand() | 0b1111100000000000;
	} 
	else 
	{
		(*sPtr).temperature = (uint16_t) rand() & ~0b1111100000000000;
	}	
	
	(*sPtr).T_H = (int8_t) rand();
	(*sPtr).T_L = (int8_t) rand();
	(*sPtr).reserved_1 = 0;
	(*sPtr).reserved_2 = 0;
	(*sPtr).reserved_3 = 0;
	(*sPtr).CRC = 0;
	
	int i;
	for (i=0; i<100; i++) {
		(*sPtr).tempLogs[i] = (uint16_t) rand() | 0b1111100000000000;
	}
	
	return 1;
}

int main()
{
	fillScratchpad(0x20000800);
	return 0;
}
