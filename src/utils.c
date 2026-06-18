#include "structs.h"
#include <time.h>
#include <stdio.h>

void printfluff(IMAGE_DOS_HEADER DOS_HEADER)
{
  printf("Bytes on last page of the file: %X\n", DOS_HEADER.cblp);
  printf("Pages in file: %X\n", DOS_HEADER.cp);
  printf("Relocations: %X\n", DOS_HEADER.crlc);
  printf("Size of header paragraphs: %X\n", DOS_HEADER.cparhdr);
  printf("Minimum extra paragraphs needed: %X\n", DOS_HEADER.minalloc);
  printf("Maximum extra paragraphs needed: %X\n", DOS_HEADER.maxalloc);
  printf("Initial (relative) SS value: %X\n", DOS_HEADER.ss);
  printf("Initial SP value: %X\n", DOS_HEADER.sp);
  printf("Checksum: %X\n", DOS_HEADER.csum);
  printf("Initial IP value: %X\n", DOS_HEADER.ip);
  printf("Initial (relative) CS value: %X\n", DOS_HEADER.cs);
  printf("File address of relocation table: %X\n", DOS_HEADER.lfarlc);
  printf("Overlay number: %X\n", DOS_HEADER.ovno);

  printf("Reserved words[4]: [ ");
  for (size_t i = 0; i < 4; i++)
  {
    printf("%04X ", DOS_HEADER.res[i]);
  }

  printf("]\nOEM Identifier: %X\n", DOS_HEADER.oemid);
  printf("OEM Information: %X\n", DOS_HEADER.oeminfo);
  printf("Reserved words[10]: [");
  for (size_t i = 0; i < 10; i++)
  {
    printf("%04X ", DOS_HEADER.res[i]);
  }
}

void printDataDirectories(IMAGE_DATA_DIRECTORY *DataDirectory) {
  printf("==============DATA DIRECTORIES==============\n");
  const char *directory_names[16] = {
      "EXPORT",
      "IMPORT",
      "RESOURCE",
      "EXCEPTION",
      "SECURITY",
      "BASERELOC",
      "DEBUG",
      "RESERVED",
      "ARCHITECTURE",
      "GLOBALPTR",
      "TLS",
      "LOAD_CONFIG",
      "BOUND_IMPORT", 
      "IAT",
      "DELAY_IMPORT",
      "COM_DESCRIPTOR"};
  for (int i = 0; i < 16; i++)
  {
    DWORD rva = DataDirectory[i].VirtualAddress;
    DWORD size = DataDirectory[i].Size;

    if (rva != 0)
      printf("%-15s Address: %08X Size: %08X\n", directory_names[i], rva, size);
  }
}

void printOptionalHeader64(IMAGE_OPTIONAL_HEADER64 OPTIONAL_HEADER)
{
  printf("Magic: %X\n", OPTIONAL_HEADER.Magic);
  printf("MajorLinkerVersion: %X\n", OPTIONAL_HEADER.MajorLinkerVersion);
  printf("MinorLinkerVersion: %X\n", OPTIONAL_HEADER.MinorLinkerVersion);
  printf("SizeOfCode: %X\n", OPTIONAL_HEADER.SizeOfCode);
  printf("SizeOfInitializedData: %X\n", OPTIONAL_HEADER.SizeOfInitializedData);
  printf("SizeOfUninitializedData: %X\n", OPTIONAL_HEADER.SizeOfUninitializedData);
  printf("AddressOfEntryPoint: %X\n", OPTIONAL_HEADER.AddressOfEntryPoint);
  printf("BaseOfCode: %X\n", OPTIONAL_HEADER.BaseOfCode);
  // printf("BaseOfData: %X\n", OPTIONAL_HEADER.ImageBase);
  printf("ImageBase: %lX\n", OPTIONAL_HEADER.ImageBase);
  printf("SectionAlignment: %X\n", OPTIONAL_HEADER.SectionAlignment);
  printf("FileAlignment: %X\n", OPTIONAL_HEADER.FileAlignment);
  printf("MajorOperatingSystemVersion: %X\n", OPTIONAL_HEADER.MajorOperatingSystemVersion);
  printf("MinorOperatingSystemVersion: %X\n", OPTIONAL_HEADER.MinorOperatingSystemVersion);
  printf("MajorImageVersion: %X\n", OPTIONAL_HEADER.MajorImageVersion);
  printf("MinorImageVersion: %X\n", OPTIONAL_HEADER.MinorImageVersion);
  printf("MajorSubsystemVersion: %X\n", OPTIONAL_HEADER.MajorSubsystemVersion);
  printf("MinorSubsystemVersion: %X\n", OPTIONAL_HEADER.MinorSubsystemVersion);
  printf("Win32VersionValue: %X\n", OPTIONAL_HEADER.Win32VersionValue);
  printf("SizeOfImage: %X\n", OPTIONAL_HEADER.SizeOfImage);
  printf("SizeOfHeaders: %X\n", OPTIONAL_HEADER.SizeOfHeaders);
  printf("CheckSum: %X\n", OPTIONAL_HEADER.CheckSum);
  printf("Subsystem: %X\n", OPTIONAL_HEADER.Subsystem);

  printf("DllCharacteristics: [ ");

  struct
  {
    int value;
    const char *name;
  } dll_flags_table[] = {
      {0x0001, "Reserved "},
      {0x0002, "Reserved "},
      {0x0004, "Reserved "},
      {0x0008, "Reserved "},
      {0x0020, "HIGH_ENTROPY_VA "},
      {0x0040, "DYNAMIC_BASE "},
      {0x0080, "FORCE_INTEGRITY "},
      {0x0100, "NX_COMPAT "},
      {0x0200, "NO_ISOLATION "},
      {0x0400, "NO_SEH "},
      {0x0800, "NO_BIND "},
      {0x1000, "APPCONTAINER "},
      {0x2000, "WDM_DRIVER "},
      {0x4000, "GUARD_CF "},
      {0x8000, "TERMINAL_SERVER_AWARE "},
  };
  for (size_t i = 0; i < 15; i++)
  {
    if (OPTIONAL_HEADER.DllCharacteristics & dll_flags_table[i].value)
    {
      printf("%s ", dll_flags_table[i].name);
    }
  }

  printf("] \nSizeOfStackReserve: %lX\n", OPTIONAL_HEADER.SizeOfStackReserve);
  printf("SizeOfStackCommit: %lX\n", OPTIONAL_HEADER.SizeOfStackCommit);
  printf("SizeOfHeapReserve: %lX\n", OPTIONAL_HEADER.SizeOfHeapReserve);
  printf("SizeOfHeapCommit: %lX\n", OPTIONAL_HEADER.SizeOfHeapCommit);
  printf("LoaderFlags: %X\n", OPTIONAL_HEADER.LoaderFlags);
  printf("NumberOfRvaAndSizes: %X\n", OPTIONAL_HEADER.NumberOfRvaAndSizes);
  printDataDirectories(OPTIONAL_HEADER.DataDirectory);
}

void printOptionalHeader32(IMAGE_OPTIONAL_HEADER32 OPTIONAL_HEADER)
{
  printf("Magic: %X\n", OPTIONAL_HEADER.Magic);
  printf("MajorLinkerVersion: %X\n", OPTIONAL_HEADER.MajorLinkerVersion);
  printf("MinorLinkerVersion: %X\n", OPTIONAL_HEADER.MinorLinkerVersion);
  printf("SizeOfCode: %X\n", OPTIONAL_HEADER.SizeOfCode);
  printf("SizeOfInitializedData: %X\n", OPTIONAL_HEADER.SizeOfInitializedData);
  printf("SizeOfUninitializedData: %X\n", OPTIONAL_HEADER.SizeOfUninitializedData);
  printf("AddressOfEntryPoint: %X\n", OPTIONAL_HEADER.AddressOfEntryPoint);
  printf("BaseOfCode: %X\n", OPTIONAL_HEADER.BaseOfCode);
  printf("BaseOfData: %X\n", OPTIONAL_HEADER.BaseOfData);
  printf("ImageBase: %X\n", OPTIONAL_HEADER.ImageBase);
  printf("SectionAlignment: %X\n", OPTIONAL_HEADER.SectionAlignment);
  printf("FileAlignment: %X\n", OPTIONAL_HEADER.FileAlignment);
  printf("MajorOperatingSystemVersion: %X\n", OPTIONAL_HEADER.MajorOperatingSystemVersion);
  printf("MinorOperatingSystemVersion: %X\n", OPTIONAL_HEADER.MinorOperatingSystemVersion);
  printf("MajorImageVersion: %X\n", OPTIONAL_HEADER.MajorImageVersion);
  printf("MinorImageVersion: %X\n", OPTIONAL_HEADER.MinorImageVersion);
  printf("MajorSubsystemVersion: %X\n", OPTIONAL_HEADER.MajorSubsystemVersion);
  printf("MinorSubsystemVersion: %X\n", OPTIONAL_HEADER.MinorSubsystemVersion);
  printf("Win32VersionValue: %X\n", OPTIONAL_HEADER.Win32VersionValue);
  printf("SizeOfImage: %X\n", OPTIONAL_HEADER.SizeOfImage);
  printf("SizeOfHeaders: %X\n", OPTIONAL_HEADER.SizeOfHeaders);
  printf("CheckSum: %X\n", OPTIONAL_HEADER.CheckSum);
  printf("Subsystem: %X\n", OPTIONAL_HEADER.Subsystem);

  printf("DllCharacteristics: [ ");
  struct
  {
    int value;
    const char *name;
  } dll_flags_table[] = {
      {0x0001, "Reserved "},
      {0x0002, "Reserved "},
      {0x0004, "Reserved "},
      {0x0008, "Reserved "},
      {0x0020, "HIGH_ENTROPY_VA "},
      {0x0040, "DYNAMIC_BASE "},
      {0x0080, "FORCE_INTEGRITY "},
      {0x0100, "NX_COMPAT "},
      {0x0200, "NO_ISOLATION "},
      {0x0400, "NO_SEH "},
      {0x0800, "NO_BIND "},
      {0x1000, "APPCONTAINER "},
      {0x2000, "WDM_DRIVER "},
      {0x4000, "GUARD_CF "},
      {0x8000, "TERMINAL_SERVER_AWARE "},
  };
  for (size_t i = 0; i < 15; i++)
  {
    if (OPTIONAL_HEADER.DllCharacteristics & dll_flags_table[i].value)
    {
      printf("%s ", dll_flags_table[i].name);
    }
  }

  printf("]\nSizeOfStackReserve: %X\n", OPTIONAL_HEADER.SizeOfStackReserve);
  printf("SizeOfStackCommit: %X\n", OPTIONAL_HEADER.SizeOfStackCommit);
  printf("SizeOfHeapReserve: %X\n", OPTIONAL_HEADER.SizeOfHeapReserve);
  printf("SizeOfHeapCommit: %X\n", OPTIONAL_HEADER.SizeOfHeapCommit);
  printf("LoaderFlags: %X\n", OPTIONAL_HEADER.LoaderFlags);
  printf("NumberOfRvaAndSizes: %X\n", OPTIONAL_HEADER.NumberOfRvaAndSizes);
  
  printDataDirectories(OPTIONAL_HEADER.DataDirectory);
}

void printFileHeader(IMAGE_FILE_HEADER FILE_HEADER) {
  printf("======================NT HEADERS======================\n");
  // printf("NT Signature: %X\n", NT_Headers.Signature);
  printf("Machine: %X\n", FILE_HEADER.Machine);
  printf("NumberOfSections: %X\n", FILE_HEADER.NumberOfSections);

  time_t ts = FILE_HEADER.TimeDateStamp;

  struct tm *tm_info = localtime(&ts);

  char buffer[64];

  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);

  printf("TimeDateStamp: %s\n", buffer);

  printf("PointerToSymbolTable: %X\n", FILE_HEADER.PointerToSymbolTable);
  printf("NumberOfSymbols: %X\n", FILE_HEADER.NumberOfSymbols);
  printf("SizeOfOptionalHeader: %X\n", FILE_HEADER.SizeOfOptionalHeader);

  printf("Characteristics: ");
  struct
  {
    int value;
    const char *name;
  } flag_table[] = {
      {0x0001, "IMAGE_FILE_RELOCS_STRIPPED "},
      {0x0002, "IMAGE_FILE_EXECUTABLE_IMAGE "},
      {0x0004, "IMAGE_FILE_LINE_NUMS_STRIPPED  "},
      {0x0008, "IMAGE_FILE_LOCAL_SYMS_STRIPPED  "},
      {0x0010, "IMAGE_FILE_AGGRESSIVE_WS_TRIM  "},
      {0x0020, "IMAGE_FILE_LARGE_ADDRESS_AWARE  "},
      {0x0040, "RESERVED FLAG "},
      {0x0080, "IMAGE_FILE_BYTES_REVERSED_LO "},
      {0x0100, "IMAGE_FILE_32BIT_MACHINE  "},
      {0x0200, "IMAGE_FILE_DEBUG_STRIPPED  "},
      {0x0400, "IMAGE_FILE_REMOVABLE_RUN_FROM_SWAP  "},
      {0x0800, "IMAGE_FILE_NET_RUN_FROM_SWAP  "},
      {0x1000, "IMAGE_FILE_SYSTEM  "},
      {0x2000, "IMAGE_FILE_DLL  "},
      {0x4000, "IMAGE_FILE_UP_SYSTEM_ONLY  "},
      {0x8000, "IMAGE_FILE_BYTES_REVERSED_HI  "},
  };
  for (size_t i = 0; i < 5; i++)
  {
    if (FILE_HEADER.Characteristics & flag_table[i].value)
    {
      printf("%s ", flag_table[i].name);
    }
  }

  printf("\n======================================================\n");
}

