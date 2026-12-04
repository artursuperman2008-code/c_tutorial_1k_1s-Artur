#include "app.h"
#define _CRT_SECURE_NO_WARNINGS

int caesar_encrypt(int ch, int shift) 
{
    shift = (shift % 26 + 26) % 26;

    if (ch >= 'A' && ch <= 'Z') 
    {
        return 'A' + (ch - 'A' + shift) % 26;
    }
    if (ch >= 'a' && ch <= 'z') 
    {
        return 'a' + (ch - 'a' + shift) % 26;
    }
    return ch;
}

int main() {
    const char* in_name = "input.txt";
    const char* out_name = "shifr.txt";
    FILE* fin, * fout;
    int shift, ch;

    if (!(fin = fopen(in_name, "r"))) 
    {
        fin = fopen(in_name, "w");
        if (!fin) 
        {
            perror("Error creating input file");
            return -1;
        }
        fprintf(fin, "Hello, World! Programming in C is great.\n");
        fclose(fin);
        fin = fopen(in_name, "r");
    }

    printf("Vvedit klyuch shifruvannya: ");
    if (scanf("%d", &shift) != 1) {
        printf("Invalid input\n");
        fclose(fin);
        return -1;
    }

    if (!(fout = fopen(out_name, "w"))) 
    {
        perror("Error opening output file");
        fclose(fin);
        return -1;
    }

    while ((ch = fgetc(fin)) != EOF) {
        fputc(caesar_encrypt(ch, shift), fout);
    }
    fclose(fin);
    fclose(fout);

    printf("Fayl uspishno zashyfrovano u '%s'!\n", out_name);
    system("notepad shifr.txt"); 

    return 0;
}
