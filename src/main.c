#include <stdlib.h>
#include <stdio.h>
#include "ROMloader.h"


int main() {
	readROMFile("../Tetris.gb");
	extractHeaders();	

	return 0;
}

