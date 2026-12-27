#ifndef OS_UEFI_TYPES_H
#define OS_UEFI_TYPES_H

#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

#pragma pack(push, 1)
struct efi_guid{
	uint32_t data1;
	uint16_t data2;
	uint16_t data3;
	uint8_t  data4[8];
};
#pragma pack(pop)

static inline   struct efi_guid   generate_guid(void){
	struct efi_guid   guid= {0};

	int fd= open("/dev/urandom", O_RDONLY);
	if(fd<0) return guid;

	if(read(fd, &guid, sizeof(struct efi_guid)) != sizeof(struct efi_guid)){
		close(fd); return guid;}

	close(fd);

	guid->data3 = (guid->data3 & 0x0FFF) | 0x4000;
	guid->data4[0] = (guid->data4[0] & 0x3F) | 0x80;

	return guid;
}

#endif
