/* Shared archive format for the Creatures 2 Community Update Pack Win95/98/2000 installer. */
#ifndef C2_PACK_FORMAT_H
#define C2_PACK_FORMAT_H

#include <stdint.h>

#define C2PACK_MAGIC      "C2UPACK1"
#define C2PACK_MAGIC_LEN  8

/* Component indices (bitmask in UI selection = 1u << comp_id) */
#define C2COMP_EXES       0u
#define C2COMP_OFFICIAL   1u
#define C2COMP_LK1        2u
#define C2COMP_LK2        3u
#define C2COMP_BONY       4u
#define C2COMP_COUNT      5u

/* Entry flags */
#define C2FLAG_DEFLATED        0x0001u  /* Payload is raw RFC 1951 DEFLATE; 0 = stored raw */
#define C2FLAG_BACKUP_EXE      0x0002u  /* Back up existing destination file to Backup\original_exes\ */

#pragma pack(push, 1)
typedef struct C2PackFooter {
    char     magic[8];      /* "C2UPACK1" */
    uint32_t toc_offset;    /* File offset of TOC from start of EXE */
    uint32_t toc_size;      /* Byte size of TOC */
    uint32_t file_count;    /* Number of C2PackEntry records in TOC */
    uint32_t toc_crc32;     /* IEEE CRC32 of TOC bytes */
} C2PackFooter;

typedef struct C2PackEntry {
    uint32_t comp_id;       /* C2COMP_* */
    uint32_t flags;         /* C2FLAG_* */
    uint32_t data_offset;   /* File offset of file data from start of EXE */
    uint32_t comp_size;     /* Stored byte length in archive */
    uint32_t orig_size;     /* Uncompressed byte length */
    uint32_t orig_crc32;    /* IEEE CRC32 of uncompressed file */
    uint16_t path_len;      /* Length of ASCII relative Windows path following this struct */
} C2PackEntry;
#pragma pack(pop)

#endif /* C2_PACK_FORMAT_H */
