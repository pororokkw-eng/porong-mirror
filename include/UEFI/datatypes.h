#ifndef UEFI_DATATYPES_H
#define UEFI_DATATYPES_H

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
	unsigned int Data1;
	unsigned short Data2;
	unsigned short Data3;
	unsigned char Data4[8];
} EFI_GUID;

typedef UINTN  EFI_STATUS;		/* Status code. */
typedef VOID * EFI_HANDLE;		/* A collection of related interfaces. */
typedef VOID * EFI_EVENT;		/* Handle to an event structure. */
typedef UINT64 EFI_LBA;			/* Logical block address. */
typedef UINTN  EFI_TPL;			/* Task priority level. */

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
	UINT8            Addr[4];
	EFI_IPv4_ADDRESS v4;
	EFI_IPv6_ADDRESS v6;
} EFI_IP_ADDRESS;

#endif
