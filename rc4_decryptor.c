#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "mysecretkey"

/* This function does RC4 decryption */
void rc4(unsigned char data[], int size, char key[])
{
    unsigned char S[256];

    int i;
    int j;
    int k;

    unsigned char temp;
    unsigned char random_byte;

    /* Put numbers 0 to 255 inside S */
    for (i = 0; i < 256; i++)
    {
        S[i] = i;
    }

    /* Mix S using the key */
    j = 0;

    for (i = 0; i < 256; i++)
    {
        j = (j + S[i] + key[i % strlen(key)]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }

    /* Create RC4 bytes and decrypt the file */
    i = 0;
    j = 0;

    for (k = 0; k < size; k++)
    {
        i = (i + 1) % 256;

        j = (j + S[i]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;

        random_byte = S[(S[i] + S[j]) % 256];

        /* XOR the encrypted byte with the RC4 byte */
        data[k] = data[k] ^ random_byte;
    }
}

int main()
{
    FILE *file;

    unsigned char *data;

    long size;

    /* Open encrypted file */
    file = fopen("file.txt", "rb");

    if (file == NULL)
    {
        printf("Could not open file.txt\n");
        return 1;
    }

    /* Go to the end of the file */
    fseek(file, 0, SEEK_END);

    /* Get the file size */
    size = ftell(file);

    /* Go back to the beginning */
    rewind(file);

    /* Make memory for the file */
    data = malloc(size);

    if (data == NULL)
    {
        printf("Could not create memory\n");
        fclose(file);
        return 1;
    }

    /* Read encrypted data into memory */
    fread(data, 1, size, file);

    fclose(file);

    /* Decrypt the data */
    rc4(data, size, KEY);

    /* Open file for writing */
    file = fopen("file.txt", "wb");

    if (file == NULL)
    {
        printf("Could not open file for writing\n");
        free(data);
        return 1;
    }

    /* Write decrypted data into the file */
    fwrite(data, 1, size, file);

    fclose(file);

    /* Give memory back to the computer */
    free(data);

    printf("File decrypted successfully!\n");

    return 0;
}
