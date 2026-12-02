#include "ROMloader.h"
#include <string.h>

uint8_t* ROMFile = NULL;
size_t rom_size = 0;
void readROMFile(char* filename) {
	FILE *fp = fopen(filename, "r");
	if (!fp) {
		perror("Failed to open file");
	}

	fseek(fp, 0, SEEK_END);
	long file_size = ftell(fp);
	if (file_size < 0) {
		fclose(fp);
		perror("file is empty");
		return;
	}
	rewind(fp);

	ROMFile = malloc((size_t)file_size);
	rom_size = file_size;

	if (!ROMFile) {
		fclose(fp);
		perror("Could not allocate memory for ROM file");
		return;
	}
	size_t bytes_read= fread(ROMFile, 1, (size_t)file_size, fp);
	fclose(fp);
	if (bytes_read != (size_t)file_size) {
		free(ROMFile);
		perror("Could not read entire file");
		return;
	}

	printf("Total bytes read: %zu\n", bytes_read);
}

struct ROMHeaders extractHeaders() {
	struct ROMHeaders headers = {0};
	memcpy(&(headers.nintendoLogo), ROMFile + NINTENDO_LOGO_OFFSET, NINTENDO_LOGO_SIZE); 
	headers.nintendoLogo[NINTENDO_LOGO_SIZE + 1] = '\0';

	memcpy(&(headers.title), ROMFile + TITLE_OFFSET, TITLE_SIZE);
	headers.title[TITLE_SIZE + 1] = '\0';

	memcpy(&(headers.manufacturerCode), ROMFile + MANUFACTURER_CODE_OFFSET, MANUFACTURER_CODE_SIZE);
	headers.manufacturerCode[MANUFACTURER_CODE_SIZE + 1] = '\0';

	memcpy(&(headers.CGBFlag), ROMFile + CGB_FLAG_OFFSET, CGB_FLAG_SIZE);

	memcpy(&(headers.newLicenseeCode), ROMFile + NEW_LICENSEE_CODE_OFFSET, NEW_LICENSEE_CODE_SIZE);
	headers.newLicenseeCode[NEW_LICENSEE_CODE_SIZE + 1] = '\0';

	memcpy(&(headers.SGBFlag), ROMFile + SGB_FLAG_OFFSET, SGB_FLAG_SIZE);

	memcpy(&(headers.cartridgeType), ROMFile + CARTRIDGE_TYPE_OFFSET, CARTRIDGE_TYPE_SIZE);

	memcpy(&(headers.ROMSize), ROMFile + ROM_SIZE_OFFSET, ROM_SIZE_SIZE);

	memcpy(&(headers.RAMSize), ROMFile + RAM_SIZE_OFFSET, RAM_SIZE_SIZE);

	memcpy(&(headers.destinationCode), ROMFile + DESTINATION_CODE_OFFSET, DESTINATION_CODE_SIZE);

	memcpy(&(headers.oldLicenseCode), ROMFile + OLD_LICENSEE_CODE_OFFSET, OLD_LICENSEE_CODE_SIZE);

	memcpy(&(headers.maskROMVersionNumber), ROMFile + MASK_ROM_VERSION_NUMBER_OFFSET, MASK_ROM_VERSION_NUMBER_SIZE);

	memcpy(&(headers.headerChecksum), ROMFile + HEADER_CHECKSUM_OFFSET, HEADER_CHECKSUM_SIZE);

	memcpy(&(headers.globalChecksum), ROMFile + GLOBAL_CHECKSUM_OFFSET, GLOBAL_CHECKSUM_SIZE);
	headers.globalChecksum[GLOBAL_CHECKSUM_SIZE + 1] = '\0';

	headers.ROMSizeTrue = (headers.ROMSize == 0) ? 32 * 1024 :
			      (headers.ROMSize == 1) ? 64 * 1024 :
			      (headers.ROMSize == 2) ? 128 * 1024 :
			      (headers.ROMSize == 3) ? 256 * 1024 :
			      (headers.ROMSize == 4) ? 512 * 1024 :
			      (headers.ROMSize == 5) ? 1 * 1024 * 1024 :
			      (headers.ROMSize == 6) ? 2 * 1024 * 1024 :
			      (headers.ROMSize == 7) ? 4 * 1024 * 1024 :
			      (headers.ROMSize == 8) ? 8 * 1024 * 1024 :
			      (headers.ROMSize == 0x52) ? 1.1 * 1024 * 1024 :
			      (headers.ROMSize == 0x53) ? 1.2 * 1024 * 1024 :
			      (headers.ROMSize == 0x54) ? 1.5 * 1024 * 1024 : 0;


	printf("Header Metadata-----------------------------------------------\n");

	print_hex_bytes("Nintendo Logo", headers.nintendoLogo, sizeof(headers.nintendoLogo));
	print_hex_bytes("Title", headers.title, TITLE_SIZE);
	printf("Title: %s\n", headers.title);
	print_hex_bytes("Manufacturer Code", headers.manufacturerCode, MANUFACTURER_CODE_SIZE);

	printf("CGB Flag %d\n", headers.CGBFlag);

	print_hex_bytes("New Licensee Code", headers.newLicenseeCode, NEW_LICENSEE_CODE_SIZE);
	printf("SGB Flag %d\n", headers.SGBFlag);
	printf("Cartridge Type%d\n", headers.cartridgeType);

	printf("ROM Size: %x\n", headers.ROMSize);
	printf("RAM Size: %x\n", headers.RAMSize);
	printf("Destination Code: %x\n", headers.destinationCode);
	printf("Old License Code: %x\n", headers.oldLicenseCode);
	printf("Mask ROM Version Number: %x\n", headers.maskROMVersionNumber);
	printf("header Checksum: %x\n", headers.headerChecksum);

	print_hex_bytes("Global Checksum", headers.globalChecksum, GLOBAL_CHECKSUM_SIZE);
	
	printf("True Size: %d bytes\n", headers.ROMSizeTrue);
	if (!checksumMatch(headers.headerChecksum)){
		perror("Corrupt file, checksum doesn't match");
		return (struct ROMHeaders){0};
	}
	return headers;
}

void print_hex_bytes(const char *label, const uint8_t *bytes, size_t len) {
    printf("%-18s: ", label);
    for (size_t i = 0; i < len; i++) {
        printf("%02X ", bytes[i]);
    }
    printf("\n");
}

bool checksumMatch(uint8_t headerChecksum) {
	uint8_t checksum = 0;
	for (uint16_t address = 0x0134; address <= 0x014C; address++) {
		checksum = checksum - ROMFile[address] - 1;
	}
	printf("Our checksum %x | recomputed %x\n", headerChecksum, checksum);
	return checksum == headerChecksum;
}
