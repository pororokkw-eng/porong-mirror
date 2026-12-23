#include "UEFI/datatypes.h"
#include "UEFI/func-x86_64.h"

EFI_STATUS efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable){
	(void)ImageHandle;

	if(SystemTable && SystemTable->ConOut && SystemTable->ConOut->OutputString){
		CHAR16 msg[]= {'P', 'O', '(', 'l', 'o', 'g', '_', '2', '(', 'n', ')', ')', 13, 10, 0};
		SystemTable->ConOut->OutputString(SystemTable->ConOut, msg);
	}

	while(1){
		cpu_halt();
	}

	return EFI_SUCCESS;
}
