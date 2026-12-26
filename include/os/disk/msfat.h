#ifndef OS_DISK_MSFAT_H
#define OS_DISK_MSFAT_H

#pragma pack(push, 1)
struct fats_bpb{
	uint8_t	 jmp_oot[3];
	char	 oem_name[8];
	uint16_t byts_per_sec;
	uint8_t	 sec_per_clus;
	uint16_t rsvd_sec_cnt;
	uint8_t	 num_fats;
	uint16_t root_ent_cnt;
	uint16_t tot_sec16;
	uint8_t	 media;
	uint16_t fat_sz16;
	uint16_t sec_per_trk;
	uint16_t num_heads;
	uint32_t hidd_sec;
	uint32_t tot_sec32;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct fat32_exbpb{
	uint32_t fat_sz32;
	uint16_t ext_flags;
	uint16_t fs_ver;
	uint32_t root_clus;
	uint16_t fs_info;
	uint16_t bk_boot_sec;
	uint8_t	 reserved[12];
	uint8_t  drv_num;
	uint8_t  reserved1;
	uint8_t  boot_sig;
	uint32_t vol_id;
	char	 vol_lab[11];
	char	 fil_sys_type[8];
	uint8_t  unused1[330];
	uint16_t signature_word;	/* (510, 511) ← (0x55, 0xaa) */
};
#pragma pack(pop)

#endif
