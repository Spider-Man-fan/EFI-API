CC := gcc
OBJCOPY := objcopy

CFLAGS := -I/usr/include/efi -I/usr/include/efi/x86_64 \
	-fpic -ffreestanding -fno-stack-protector -fno-stack-check \
	-fshort-wchar -mno-red-zone -maccumulate-outgoing-args \
	-mno-sse -mno-mmx -fcf-protection=none \
	-fno-asynchronous-unwind-tables -fno-unwind-tables
LDFLAGS := -nostdlib -znocombreloc -T /usr/lib/elf_x86_64_efi.lds \
	-shared -Bsymbolic
BUILD_DIR := build
EFI_DIR := $(BUILD_DIR)/EFI/BOOT
EFI_APP := $(EFI_DIR)/BOOTX64.EFI

.PHONY: all clean run image

all: $(EFI_APP)

$(BUILD_DIR)/main.o: src/main.c src/efi_api.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/efi_api.o: src/efi_api.c src/efi_api.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/efi-api.so: $(BUILD_DIR)/main.o $(BUILD_DIR)/efi_api.o
	$(LD) $(LDFLAGS) /usr/lib/crt0-efi-x86_64.o $^ \
		/usr/lib/libgnuefi.a /usr/lib/libefi.a -o $@

$(EFI_APP): $(BUILD_DIR)/efi-api.so | $(EFI_DIR)
	$(OBJCOPY) -j .text -j .sdata -j .data -j .dynamic -j .dynsym \
		-j .plt -j .rel -j .rela -j .rela.plt -j .reloc \
		--target=efi-app-x86_64 $< $@

$(BUILD_DIR) $(EFI_DIR):
	mkdir -p $@

image: $(EFI_APP)
	dd if=/dev/zero of=$(BUILD_DIR)/efi-api.img bs=1M count=32 status=none
	mkfs.vfat -n EFI_API $(BUILD_DIR)/efi-api.img >/dev/null
	mcopy -i $(BUILD_DIR)/efi-api.img -s $(BUILD_DIR)/EFI ::/

run: image
	cp /usr/share/OVMF/OVMF_VARS_4M.fd $(BUILD_DIR)/OVMF_VARS.fd
	chmod u+w $(BUILD_DIR)/OVMF_VARS.fd
	qemu-system-x86_64 -machine q35 -m 256 -nographic \
		-drive if=pflash,format=raw,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd \
		-drive if=pflash,format=raw,file=$(BUILD_DIR)/OVMF_VARS.fd \
		-drive format=raw,file=$(BUILD_DIR)/efi-api.img

clean:
	rm -rf $(BUILD_DIR)
