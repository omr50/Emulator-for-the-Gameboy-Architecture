#ifndef ROM_LOADER_H
#define ROM_LOADER_H
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>


/*
 * ROM headers are from 0x100-0x14F
 *
 */

extern uint8_t* ROMFile;
extern size_t rom_size;

#define NINTENDO_LOGO_SIZE (0x133-0x104 + 1)
#define TITLE_SIZE (0x143-0x134 + 1)
#define MANUFACTURER_CODE_SIZE (0x142-0x13F + 1)
#define CGB_FLAG_SIZE 1
#define NEW_LICENSEE_CODE_SIZE 2
#define SGB_FLAG_SIZE 1
#define CARTRIDGE_TYPE_SIZE 1
#define ROM_SIZE_SIZE 1
#define RAM_SIZE_SIZE 1
#define DESTINATION_CODE_SIZE 1
#define OLD_LICENSEE_CODE_SIZE 1
#define MASK_ROM_VERSION_NUMBER_SIZE 1
#define HEADER_CHECKSUM_SIZE 1
#define GLOBAL_CHECKSUM_SIZE 2

// offsets
#define NINTENDO_LOGO_OFFSET 0x104
#define TITLE_OFFSET 0x134
#define MANUFACTURER_CODE_OFFSET 0x13F
#define CGB_FLAG_OFFSET 0x143
#define NEW_LICENSEE_CODE_OFFSET 0x144
#define SGB_FLAG_OFFSET 0x146
#define CARTRIDGE_TYPE_OFFSET 0x147
#define ROM_SIZE_OFFSET 0x148
#define RAM_SIZE_OFFSET 0x149
#define DESTINATION_CODE_OFFSET 0x14A
#define OLD_LICENSEE_CODE_OFFSET 0x14B
#define MASK_ROM_VERSION_NUMBER_OFFSET 0x14C
#define HEADER_CHECKSUM_OFFSET 0x14D
#define GLOBAL_CHECKSUM_OFFSET 0x14E

struct ROMHeaders {
	char nintendoLogo[NINTENDO_LOGO_SIZE + 1];
	char title[TITLE_SIZE + 1];
	char manufacturerCode[MANUFACTURER_CODE_SIZE + 1];
	uint8_t CGBFlag;
	char newLicenseeCode[NEW_LICENSEE_CODE_SIZE + 1];
	uint8_t SGBFlag;
	uint8_t cartridgeType;
	uint8_t ROMSize;
	uint8_t RAMSize;
	uint8_t destinationCode;
	uint8_t oldLicenseCode;
	uint8_t maskROMVersionNumber;
	uint8_t headerChecksum;
	char globalChecksum[GLOBAL_CHECKSUM_SIZE + 1];
	int ROMSizeTrue;
};

void readROMFile(char* filename);
	// get size from the header
	// allocate that much memory (not sure if that size is the total size of the file?
	// is the .gb entirely the size if so we can just use that metadata to read
	// malloc and return

struct ROMHeaders extractHeaders();

static void print_hex_bytes(const char *label, const uint8_t *bytes, size_t len);

bool checksumMatch(uint8_t headerChecksum);
#endif
