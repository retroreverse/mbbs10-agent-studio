/* imporder.h - Borland C++ 5.0 import-table ordering declarations for deterministic .idata layout. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *out;
static unsigned char record[512];
static unsigned used;

static void putname(const char *name) {
    size_t n = strlen(name);
    if (n > 255 || used + n + 1 > sizeof(record)) exit(2);
    record[used++] = (unsigned char)n;
    memcpy(record + used, name, n);
    used += n;
}

static void finish(unsigned type) {
    unsigned len = used + 1;
    unsigned sum = type + (len & 255) + (len >> 8);
    unsigned i;
    fputc(type, out);
    fputc(len & 255, out);
    fputc(len >> 8, out);
    for (i = 0; i < used; ++i) sum += record[i];
    fwrite(record, 1, used, out);
    fputc((-sum) & 255, out);
    used = 0;
}

static int setBuildTime(const char *date, const char *time) {
    unsigned y, m, d, h, min, sec;
    unsigned long offset, stamp;
    char signature[4];
    FILE *image;
    if (sscanf(date, "%u-%u-%u", &y, &m, &d) != 3 ||
        sscanf(time, "%u:%u:%u", &h, &min, &sec) != 3 ||
        y < 1980 || y > 2107 || !m || m > 12 || !d || d > 31 ||
        h > 23 || min > 59 || sec > 59 || sec % 2) return 1;
    stamp = ((y - 1980) << 9) | (m << 5) | d;
    stamp |= ((h << 11) | (min << 5) | (sec / 2)) << 16;
    image = fopen("out\\wgswcvod.dll", "r+b");
    if (!image) return 1;
    if (fseek(image, 0x3c, SEEK_SET) ||
        fread(&offset, sizeof(offset), 1, image) != 1 ||
        fseek(image, offset, SEEK_SET) ||
        fread(signature, 1, 4, image) != 4 || memcmp(signature, "PE\0\0", 4) ||
        fseek(image, offset + 8, SEEK_SET) ||
        fwrite(&stamp, sizeof(stamp), 1, image) != 1) {
        fclose(image);
        return 1;
    }
    return fclose(image) != 0;
}

int main(int argc, char **argv) {
    FILE *in;
    char dll[100], symbol[256];
    int pass;
    if (argc == 4 && !strcmp(argv[1], "--link-time")) return setBuildTime(argv[2], argv[3]);
    if (argc != 3) return 1;
    in = fopen(argv[1], "rt");
    if (!in) return 1;
    out = fopen(argv[2], "wb");
    if (!out) return 1;
    putname("imports");
    finish(0x80); 
    for (pass = 0; pass < 2; ++pass) {
        rewind(in);
        while (fscanf(in, "%99s%255s", dll, symbol) == 2) {
            if (pass == 0) {
                putname(symbol);
                record[used++] = 0;
                finish(0x8c); 
            } else {
                record[used++] = 0;
                record[used++] = 0xa0;
                record[used++] = 1;
                record[used++] = 0;
                putname(symbol);
                putname(dll);
                putname("");
                finish(0x88); 
            }
        }
        if (!feof(in) || ferror(in)) return 2;
    }
    record[used++] = 0;
    finish(0x8a); 
    fclose(in);
    if (ferror(out) || fclose(out)) return 3;
    return 0;
}
