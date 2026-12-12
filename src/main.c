#include "efi_api.h"

EFI_STATUS EFIAPI efi_main(EFI_HANDLE image_handle, EFI_SYSTEM_TABLE *system_table) {
    EFI_STATUS status;
    EFI_TIME time;
    EFI_INPUT_KEY key;
    CHAR16 *firmware_vendor;
    UINT32 firmware_revision;
    UINTN descriptor_count;
    CHAR16 buffer[128];

    status = EfiApiInitialize(image_handle, system_table);
    if (EFI_ERROR(status)) {
        return status;
    }

    EfiApiClearScreen();
    EfiApiPrintLine(L"EFI API demo");
    EfiApiPrintLine(L"==============");
    EfiApiPrintLine(L"");

    status = EfiApiGetFirmwareInfo(&firmware_revision, &firmware_vendor);
    if (!EFI_ERROR(status)) {
        SPrint(buffer, sizeof(buffer), L"Firmware: %s (revision %x)", firmware_vendor, firmware_revision);
        EfiApiPrintLine(buffer);
    }

    status = EfiApiGetTime(&time);
    if (!EFI_ERROR(status)) {
        SPrint(
            buffer,
            sizeof(buffer),
            L"Time: %04d-%02d-%02d %02d:%02d:%02d",
            time.Year,
            time.Month,
            time.Day,
            time.Hour,
            time.Minute,
            time.Second
        );
        EfiApiPrintLine(buffer);
    }

    status = EfiApiGetMemoryMap(&descriptor_count);
    if (!EFI_ERROR(status)) {
        SPrint(buffer, sizeof(buffer), L"Memory map entries: %u", descriptor_count);
        EfiApiPrintLine(buffer);
    }

    EfiApiPrintLine(L"");
    EfiApiPrintLine(L"Press any key to exit.");

    status = EfiApiReadKey(&key);
    if (EFI_ERROR(status)) {
        return status;
    }

    return EFI_SUCCESS;
}
