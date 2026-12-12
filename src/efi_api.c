#include "efi_api.h"

static EFI_HANDLE g_image_handle;
static EFI_SYSTEM_TABLE *g_system_table;

EFI_STATUS EfiApiInitialize(
    EFI_HANDLE image_handle,
    EFI_SYSTEM_TABLE *system_table
) {
    g_image_handle = image_handle;
    g_system_table = system_table;

    if (g_system_table == NULL ||
        g_system_table->ConOut == NULL ||
        g_system_table->BootServices == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    return EFI_SUCCESS;
}

EFI_STATUS EfiApiClearScreen(void) {
    if (g_system_table == NULL || g_system_table->ConOut == NULL) {
        return EFI_NOT_READY;
    }
    return uefi_call_wrapper(
        g_system_table->ConOut->ClearScreen,
        1,
        g_system_table->ConOut
    );
}

EFI_STATUS EfiApiPrint(const CHAR16 *message) {
    if (g_system_table == NULL || g_system_table->ConOut == NULL) {
        return EFI_NOT_READY;
    }
    if (message == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    return uefi_call_wrapper(
        g_system_table->ConOut->OutputString,
        2,
        g_system_table->ConOut,
        message
    );
}

EFI_STATUS EfiApiPrintLine(const CHAR16 *message) {
    EFI_STATUS status;

    if (message == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    status = EfiApiPrint(message);
    if (EFI_ERROR(status)) {
        return status;
    }

    return EfiApiPrint(L"\r\n");
}

EFI_STATUS EfiApiReadKey(EFI_INPUT_KEY *key) {
    EFI_EVENT event;
    EFI_STATUS status;

    if (g_system_table == NULL ||
        g_system_table->ConIn == NULL ||
        g_system_table->BootServices == NULL ||
        key == NULL) {
        return EFI_NOT_READY;
    }

    event = g_system_table->ConIn->WaitForKey;
    status = uefi_call_wrapper(
        g_system_table->BootServices->WaitForEvent,
        3,
        1,
        &event,
        (UINT64)-1
    );
    if (EFI_ERROR(status)) {
        return status;
    }

    return uefi_call_wrapper(
        g_system_table->ConIn->ReadKeyStroke,
        2,
        g_system_table->ConIn,
        key
    );
}

EFI_STATUS EfiApiGetTime(EFI_TIME *time) {
    if (g_system_table == NULL ||
        g_system_table->RuntimeServices == NULL ||
        time == NULL) {
        return EFI_NOT_READY;
    }

    return uefi_call_wrapper(
        g_system_table->RuntimeServices->GetTime,
        2,
        time,
        NULL
    );
}

EFI_STATUS EfiApiGetFirmwareInfo(UINT32 *revision, CHAR16 **vendor) {
    if (g_system_table == NULL ||
        revision == NULL ||
        vendor == NULL) {
        return EFI_NOT_READY;
    }

    *revision = g_system_table->Hdr.Revision;
    *vendor = g_system_table->FirmwareVendor;
    return EFI_SUCCESS;
}

EFI_STATUS EfiApiGetMemoryMap(UINTN *descriptor_count) {
    EFI_STATUS status;
    UINTN map_size = 0;
    UINTN map_key;
    UINTN descriptor_size;
    UINT32 descriptor_version;

    if (g_system_table == NULL ||
        g_system_table->BootServices == NULL ||
        descriptor_count == NULL) {
        return EFI_NOT_READY;
    }

    status = uefi_call_wrapper(
        g_system_table->BootServices->GetMemoryMap,
        5,
        &map_size,
        NULL,
        &map_key,
        &descriptor_size,
        &descriptor_version
    );
    if (status != EFI_BUFFER_TOO_SMALL) {
        return status;
    }

    *descriptor_count = map_size / descriptor_size;
    return EFI_SUCCESS;
}

EFI_STATUS EfiApiResetSystem(EFI_RESET_TYPE reset_type) {
    if (g_system_table == NULL ||
        g_system_table->RuntimeServices == NULL) {
        return EFI_NOT_READY;
    }

    uefi_call_wrapper(
        g_system_table->RuntimeServices->ResetSystem,
        4,
        reset_type,
        EFI_SUCCESS,
        0,
        NULL
    );
    return EFI_SUCCESS;
}
