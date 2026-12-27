#ifndef OS_DISK_GPT_H
#define OS_DISK_GPT_H

#include "os/uefi/types.h"
#include <stddef.h>

#define BLOCK_SIZE 512u
#define GPT_ENTRIES 128u
#define GPT_ENTRY_SIZE 128u
#define ESP_START_LBA 2048u

struct pmbr_pr;			/* Protective MBR Parition Record --> UEFI Spec 5.2.3 */
struct pmbr;			/* Protective MBR --> UEFI Spec 5.2.3 */
struct gpt_hdr;			/* GPT Header --> UEFI Spec 5.3.2 */
struct gpt_pe;			/* GPT Partition Entry --> UEFI Spec 5.3.3 */

#pragma pack(push, 1)
struct pmbr_pr{
	uint8_t		boot_indicator;			/* 0x00:	 non-bootable partition.
							   other values: undefined. */
	uint8_t		starting_chs[3];		/* (0x00, 0x02, 0x00) */
	uint8_t		os_type;			/* 0xee: GPT Protective */
	uint8_t		ending_chs[3];			/* CHS address of the last logical block on the disk.
							   (0xff, 0xff, 0xff) if it is not possible to set this field. */
	uint32_t	starting_lba;			/* (0x00, 0x00, 0x00, 0x01): the LBA of the GPT Partition Header. */
	uint32_t	size_in_lba;			/* (SizeOfDisk - 0x01) OR (0xffffffff; if disk size is too large.) */
};
#pragma pack(pop)

#pragma pack(push, 1)
struct pmbr{
	uint8_t		boot_code[440];			/* Unused by UEFI System. */
	uint32_t	unique_mbr_disk_signature;	/* Unused. Zero */
	uint16_t	unknown1;			/* Unused. Zero */
	struct pmbr_pr	partition_records[4];		/* Array of 4 MBR partition records:
							   Only the one PR is used, the others are zero. */
	uint16_t	signature;			/* (510, 511) ← (0x55, 0xaa) */
	/* Reserved : LogicalBlockSize - 512 */
};
#pragma pack(pop)

#pragma pack(push, 1)
struct gpt_hdr{
	uint64_t	signature;			/* 0x5452415020494645: "EFI PART" in 64-bit. */
	uint32_t	revision;			/* 0x00010000: Version 1.0. */
	uint32_t	header_size;			/* 92 ≤ HeaderSize ≤ LogicalBlockSize */
	uint32_t	header_crc32;			/* CRC32 for GPT Header. Initialized to 0, computed for HeaderSize-byte. */
	uint32_t	reserved1;			/* Must be zero. */
	uint64_t	my_lba;				/* LBA for this data structure. */
	uint64_t	alternate_lba;			/* LBA addr for alternate(backup) GPT Header. */
	uint64_t	first_usable_lba;
	uint64_t	last_usable_lba;
	struct efi_guid	disk_guid;			/* GUID to identify the disk. */
	uint64_t	partition_entry_lba;		/* starting LBA of the GUID Partition Entry arrary. */
	uint32_t	number_of_partition_entries;
	uint32_t	size_of_partition_entry;	/* 128 × 2𝑛 ; 𝑛 ∈ ℕ */
	uint32_t	partition_entry_crc32;		/* CRC32 for GPT Partition Entry array. Starting from PartitionEntryLBA.
							   Length = NumberOfPartitionEntries × SizeOfPartitionEntry. */
	uint8_t		reserved2[BLOCK_SIZE-92];	/* Must be zero. */
};
#pragma pack(pop)

#pragma pack(push, 1)
struct gpt_pe{
	struct efi_guid	partition_type_guid;		/* GUID for type and purpose.
							   00000000-0000-0000-0000-000000000000 : unused partition.
							   C12A7328-F81F-11D2-BA4B-00A0C93EC93B : EFI system partition.
							   024DEE41-33E7-11D3-9D69-0008C781F39F : partition containing a legacy MBR. */
	struct efi_guid	unique_partition_guid;
	uint64_t	starting_lba;
	uint64_t	ending_lba;
	uint64_t	attributes;			/* Attributes
							   Bit  0 : Required Partition.
							   Bit  1 : No Block IO Protocol.
							   Bit  2 : Legacy BIOS Bootable.
							   Bits  3
							   ~ Bits 47 : Reserved for UEFI. Must be zero.
							   Bits 48
							   ~ Bits 63 : Reserved for GUID specific use. */
	int16_t		partition_name[36];
	uint8_t		reserved[GPT_ENTRY_SIZE-128];	/* Must be zero. */
};
#pragma pack(pop)

size_t get_total_lbas(size_t total_bytes, size_t sector_size);

/* Write a blank disk image. */
int format_disk_null(
		const size_t disksize,
		char*	     outpath);

/* Write an empty GPT disk image. */
int init_gpt_disk(
		const size_t disksize,
		char*	     outpath,
		bool         format);

#endif
