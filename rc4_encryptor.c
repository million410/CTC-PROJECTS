#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "mysecretkey"

void rc4(unsigned char *data, size_t data_len,
         const unsigned char *key, size_t key_len)
{
    unsigned char S[256];
    unsigned char temp;
    int j = 0;
    int i;
    size_t k;

    /* Key-Scheduling Algorithm (KSA) */
    for (i = 0; i < 256; i++) {
        S[i] = i;
    }

    for (i = 0; i < 256; i++) {
        j = (j + S[i] + key[i % key_len]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }

    /* Pseudo-Random Generation Algorithm (PRGA) */
    i = 0;
    j = 0;

    for (k = 0; k < data_len; k++) {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;

        unsigned char keystream =
            S[(S[i] + S[j]) % 256];

        data[k] ^= keystream;
    }
}

int main(void)
{
    FILE *file;
    unsigned char *buffer;
    long file_size;

    const unsigned char key[] = KEY;
    size_t key_len = strlen(KEY);

    /* Open file in binary read mode , somehow similar with python.*/
    file = fopen("file.txt", "rb");

    if (file == NULL) {
        printf("Error: Cannot open file.txt\n");
        return 1;
    }

   
    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    rewind(file);

    /* Allocate memory */
    buffer = malloc(file_size);

    if (buffer == NULL) {
        printf("Memory allocation failed sorry oohhh!!!\n");
        fclose(file);
        return 1;
    }

    /* Read file into memory */
    fread(buffer, 1, file_size, file);
    fclose(file);

    /* Encrypt the text from the file*/
    rc4(buffer, file_size, key, key_len);

    /* Write encrypted data */
    file = fopen("file.txt", "wb");

    if (file == NULL) {
        printf(" Cannot write to file.txt\n");
        free(buffer);
        return 1;
    }

    fwrite(buffer, 1, file_size, file);

    fclose(file);
    free(buffer);

    printf("File encrypted successfully.\n");

    return 0;
}
