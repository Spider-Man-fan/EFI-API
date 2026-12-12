#ifndef EFI_API_H
#define EFI_API_H

#include <efi.h>
#include <efilib.h>

#ifdef __cplusplus
extern "C" {
#endif

EFI_STATUS EfiApiInitialize(EFI_HANDLE image_handle, EFI_SYSTEM_TABLE *system_table);
EFI_STATUS EfiApiClearScreen(void);
EFI_STATUS EfiApiPrint(const CHAR16 *message);
EFI_STATUS EfiApiPrintLine(const CHAR16 *message);
EFI_STATUS EfiApiReadKey(EFI_INPUT_KEY *key);
EFI_STATUS EfiApiGetTime(EFI_TIME *time);
EFI_STATUS EfiApiGetFirmwareInfo(UINT32 *revision, CHAR16 **vendor);
EFI_STATUS EfiApiGetMemoryMap(UINTN *descriptor_count);
EFI_STATUS EfiApiResetSystem(EFI_RESET_TYPE reset_type);

#ifdef __cplusplus
}
#endif

#endif
