#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include "structs.h"
#include "utils.h"

int main(int argc, char *argv[])
{
  if (argc < 2) {
    printf("Usage: %s <pe file>\n", argv[0]);
    return 1;
  }

  FILE *file = fopen(argv[1], "rb");
  if (file == NULL) {
    return 1;
  }

  IMAGE_DOS_HEADER DOS_HEADER;
  fread(&DOS_HEADER, sizeof(DOS_HEADER), 1, file);

  if (DOS_HEADER.magic != 0x5A4D) {
    printf("Invalid MZ/DOS Signature %x", DOS_HEADER.magic);
    return 1;
  };

  fseek(file, DOS_HEADER.lfanew, SEEK_SET);
  DWORD signature;
  if (fread(&signature, sizeof(signature), 1, file ) != 1) {
    fprintf(stderr, "Error reading DOS signature\n");
    return 1;
  };
  printf("Signature: %x\n", signature);

  IMAGE_FILE_HEADER FILE_HEADER;
  if (fread(&FILE_HEADER, sizeof(FILE_HEADER), 1, file) != 1) {
    fprintf(stderr, "Error reading File Header\n");
    return 1;
  }
  printFileHeader(FILE_HEADER);

  WORD magic;
  fread(&magic, sizeof(magic), 1, file);
  fseek(file, -sizeof(magic), SEEK_CUR);
  printf("===================OPTIONAL HEADERS===================\n");
  if (magic == 0x10B)
  {
    IMAGE_OPTIONAL_HEADER32 OPTIONAL_HEADER32;
    if (fread(&OPTIONAL_HEADER32, sizeof(OPTIONAL_HEADER32), 1, file) != 1) {
      fprintf(stderr, "Error reading Optional Header\n");
      return 1;
    }
    printOptionalHeader32(OPTIONAL_HEADER32);
  }
  else if (magic == 0x20B)
  {
    IMAGE_OPTIONAL_HEADER64 OPTIONAL_HEADER64;
    if (fread(&OPTIONAL_HEADER64, sizeof(OPTIONAL_HEADER64), 1, file) != 1) {
      fprintf(stderr, "Error reading Optional Header\n");
      return 1;
    }
    printOptionalHeader64(OPTIONAL_HEADER64);
  }
  printf("=======================================================\n");


  fclose(file);

  return 0;
}
