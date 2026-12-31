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

int main(int argc, char **argv) {
    FILE *in;
    char dll[100], symbol[256];
    int pass;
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
            const char*local=strcmp(symbol, "wsprintfA")==0?"_wsprintfA":symbol;
            if (pass == 0) {
                putname(local);
                record[used++] = 0;
                finish(0x8c); 
            } else {
                record[used++] = 0;
                record[used++] = 0xa0;
                record[used++] = 1;
                record[used++] = 0;
                putname(local);
                putname(dll);
                putname(local==symbol?"":symbol);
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
