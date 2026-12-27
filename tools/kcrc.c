/* kcrc - the kENGINE save/demo checksum (reflected CRC-32, poly 0xEDB88320).
 * Prints the checksum of a file's bytes, or of all but the last four
 * (the stored checksum) with --save, and says whether it matches. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
static uint32_t kcrc(const uint8_t *data, size_t size) {
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i = 0; i < size; ++i) {
    crc ^= data[i];
    for (int b = 0; b < 8; ++b)
      crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
  }
  return ~crc;
}
int main(int argc, char **argv) {
  int save = argc > 2 && !strcmp(argv[1], "--save");
  const char *path = argv[argc - 1];
  if (argc < 2) { fprintf(stderr, "usage: kcrc [--save] FILE\n"); return 2; }
  FILE *f = fopen(path, "rb");
  if (!f) { perror(path); return 2; }
  fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
  uint8_t *buf = malloc(n);
  if (fread(buf, 1, n, f) != (size_t)n) return 2;
  fclose(f);
  if (save) {
    uint32_t want = (uint32_t)buf[n-4] | (uint32_t)buf[n-3]<<8 |
                    (uint32_t)buf[n-2]<<16 | (uint32_t)buf[n-1]<<24;
    uint32_t got = kcrc(buf, n - 4);
    printf("stored   %08x\n", want);
    printf("computed %08x\n", got);
    printf("%s\n", want == got ? "match" : "MISMATCH");
    return want != got;
  }
  printf("%08x\n", kcrc(buf, n));
  return 0;
}
