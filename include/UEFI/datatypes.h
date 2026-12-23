#ifndef UEFI_DATATYPES_H
#define UEFI_DATATYPES_H

#define EFI_SYSTEM_TABLE_SIGNATURE 0x5453595320494249
#define EFI_2_100_SYSTEM_TABLE_REVISION ((2<<16) | (100))
#define EFI_2_90_SYSTEM_TABLE_REVISION ((2<<16) | (90))
#define EFI_2_80_SYSTEM_TABLE_REVISION ((2<<16) | (80))
#define EFI_2_70_SYSTEM_TABLE_REVISION ((2<<16) | (70))
#define EFI_2_60_SYSTEM_TABLE_REVISION ((2<<16) | (60))
#define EFI_2_50_SYSTEM_TABLE_REVISION ((2<<16) | (50))
#define EFI_2_40_SYSTEM_TABLE_REVISION ((2<<16) | (40))
#define EFI_2_31_SYSTEM_TABLE_REVISION ((2<<16) | (31))
#define EFI_2_30_SYSTEM_TABLE_REVISION ((2<<16) | (30))
#define EFI_2_20_SYSTEM_TABLE_REVISION ((2<<16) | (20))
#define EFI_2_10_SYSTEM_TABLE_REVISION ((2<<16) | (10))
#define EFI_2_00_SYSTEM_TABLE_REVISION ((2<<16) | (00))
#define EFI_1_10_SYSTEM_TABLE_REVISION ((1<<16) | (10))
#define EFI_1_02_SYSTEM_TABLE_REVISION ((1<<16) | (02))
#define EFI_SPECIFICATION_VERSION EFI_SYSTEM_TABLE_REVISION
#define EFI_SYSTEM_TABLE_REVISION EFI_2_100_SYSTEM_TABLE_REVISION

#define EFI_SUCCESS 0ULL
#define EFI_ERROR(Status) (((INTN)(Status)) < 0)

/* Data types */

typedef unsigned char BOOLEAN;

typedef long long INTN;
typedef unsigned long long UINTN;

typedef char INT8;
typedef unsigned char UINT8;
typedef short INT16;
typedef unsigned short UINT16;
typedef int INT32;
typedef unsigned int UINT32;
typedef long long INT64;
typedef unsigned long long UINT64;

typedef char CHAR8;
typedef short CHAR16;

typedef void VOID;

typedef struct{
	unsigned int	Data1;
	unsigned short	Data2;
	unsigned short	Data3;
	unsigned char	Data4[8];
} EFI_GUID;

typedef UINTN 	EFI_STATUS;		/* Status code. */
typedef VOID *	EFI_HANDLE;		/* A collection of related interfaces. */
typedef VOID *	EFI_EVENT;		/* Handle to an event structure. */
typedef UINT64	EFI_LBA;		/* Logical block address. */
typedef UINTN 	EFI_TPL;		/* Task priority level. */

typedef struct{
	UINT8 Addr[32];
} EFI_MAC_ADDRESS;

typedef struct{
	UINT8 Addr[4];
} EFI_IPv4_ADDRESS;

typedef struct{
	UINT8 Addr[16];
} EFI_IPv6_ADDRESS;

typedef struct{
	UINT8			Addr[4];
	EFI_IPv4_ADDRESS	v4;
	EFI_IPv6_ADDRESS	v6;
} EFI_IP_ADDRESS;

/* Related to EFI tables. */

/* Forward declarations */
typedef struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;
/* Placeholders */
typedef void EFI_SIMPLE_TEXT_INPUT_PROTOCOL;
typedef void EFI_RUNTIME_SERVICES;
typedef void EFI_BOOT_SERVICES;
typedef void EFI_CONFIGURATION_TABLE;

typedef struct{
	UINT64 Signature;
	UINT32 Revision;
	UINT32 HeaderSize;
	UINT32 CRC32;
	UINT32 Reserved;
} EFI_TABLE_HEADER;

typedef struct{
	EFI_TABLE_HEADER		Hdr;
	CHAR16				*FirmwareVendor;
	UINT32				FirmwareRevision;
	EFI_HANDLE			ConsoleInHandle;
	EFI_SIMPLE_TEXT_INPUT_PROTOCOL	*ConIn;
	EFI_HANDLE			ConsoleOutHandle;
	EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL	*ConOut;
	EFI_HANDLE			StandardErrorHandle;
	EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL	*StdErr;
	EFI_RUNTIME_SERVICES		*RuntimeServices;
	EFI_BOOT_SERVICES		*BootServices;
	UINTN				NumberOfTableEntries;
	EFI_CONFIGURATION_TABLE		*ConfigurationTable;
} EFI_SYSTEM_TABLE;

/* Protocols */

typedef EFI_STATUS (*EFI_TEXT_STRING)(
	EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL	*This,
	CHAR16				*String
);

struct _EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
	UINTN Reset;
	EFI_TEXT_STRING OutputString;
	UINTN TestString;
	UINTN QueryMode;
	UINTN SetMode;
	UINTN SetAttribute;
	UINTN ClearScreen;
	UINTN SetCursorPosition;
	UINTN EnableCursor;
	void *Mode;
};

#endif
