#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  FILE *fp = fopen("flag.enc", "rb");
  if (fp == NULL) {
    printf("File not opened");
    exit(1);
  }

  fseek(fp, 0, SEEK_END);  // Go to end of file
  long size = ftell(fp);
  rewind(fp);

  char *fileContent = malloc(size);
  if (fileContent == NULL) {
    printf("Memory could have not been reserved");
    exit(1);
  }
  fread(fileContent, sizeof(char), size, fp); // Read the file and store its content into fileContent variable

  // int datatype has 32bit of size that it's equals to 4 bytes. This means that we store first 4 bytes of
  // the file content into seed variable. The first 4 bytes are the timestamp used to randomize numbers as we
  // saw in the reversing procedure.
  int seed;
  memcpy(&seed, fileContent, sizeof(seed));

  srand(seed);  // Generate random numbers based on the seed
  for(int i = 4; i < size; i++) {
    int rand1 = rand();
    int rand2 = rand() & 7;
    
    fileContent[i] = ((unsigned char)fileContent[i] >> (rand2)) | ((fileContent[i]) << (8 - rand2));
    fileContent[i] = rand1 ^ fileContent[i];
  }

  for(int i = 4; i < size; i++) {
    printf("%c", fileContent[i]);
  }
  free(fileContent);
  fclose(fp);
  return 0;
}
