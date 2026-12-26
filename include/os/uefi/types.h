#ifndef OS_UEFI_TYPES_H
#define OS_UEFI_TYPES_H

#include <stdint.h>

#pragma pack(push, 1)
struct efi_guid{
	uint32_t time_low;
	uint16_t time_mid;
	uint16_t time_hi_and_version;
	uint8_t  clock_seq_and_node[8];
};
#pragma pack(pop)

#endif
