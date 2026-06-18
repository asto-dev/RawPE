#ifndef UTILS_H
#define UTILS_H

#include "structs.h"

void printfluff(IMAGE_DOS_HEADER DOS_HEADER);

#define IMAGE_NUMBEROF_DIRECTORY_ENTRIES    16
typedef struct _IMAGE_DATA_DIRECTORY {
    DWORD   VirtualAddress;
    DWORD   Size;
} IMAGE_DATA_DIRECTORY, *PIMAGE_DATA_DIRECTORY;

void printDataDirectories(IMAGE_DATA_DIRECTORY *DataDirectory);
void printOptionalHeader64(IMAGE_OPTIONAL_HEADER64 OPTIONAL_HEADER);
void printOptionalHeader32(IMAGE_OPTIONAL_HEADER32 OPTIONAL_HEADER);
void printFileHeader(IMAGE_FILE_HEADER FILE_HEADER);

#endif
