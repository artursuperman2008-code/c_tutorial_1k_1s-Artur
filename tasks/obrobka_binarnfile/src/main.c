#include "app.h"
#define _CRT_SECURE_NO_WARNINGS
#pragma pack(push, 1)

typedef struct tagBMPFileHeader 
{
    unsigned short bfType;      
    unsigned int   bfSize;      
    unsigned short bfReserved1; 
    unsigned short bfReserved2; 
    unsigned int   bfOffBits;   
} BMP_FILE_HEADER;

typedef struct tagBMPInfoHeader 
{
    unsigned int   biSize;          
    int            biWidth;         
    int            biHeight;        
    unsigned short biPlanes;        
    unsigned short biBitCount;      
    unsigned int   biCompression;   
    unsigned int   biSizeImage;     
    int            biXPelsPerMeter; 
    int            biYPelsPerMeter; 
    unsigned int   biClrUsed;       
    unsigned int   biClrImportant;  
} BMP_INFO_HEADER;

#pragma pack(pop)

void create_sample_bmp(const char* filename) 
{
    FILE* f = fopen(filename, "wb");
    if (!f) return;

    BMP_FILE_HEADER fh = { 0x4D42, 70, 0, 0, 54 };
    BMP_INFO_HEADER ih = { 40, 2, 2, 1, 24, 0, 16, 2835, 2835, 0, 0 };
    unsigned char pixels[16] = {
        0, 0, 255,   0, 255, 0,   0, 0, 
        255, 0, 0,   255, 255, 255, 0, 0 
    };

    fwrite(&fh, sizeof(BMP_FILE_HEADER), 1, f);
    fwrite(&ih, sizeof(BMP_INFO_HEADER), 1, f);
    fwrite(pixels, sizeof(pixels), 1, f);
    fclose(f);
}

int main() 
{
    char filename[256] = "test.bmp";
    FILE* fp;

    printf("Vvedit im'ya BMP-faylu: ");
    if (fgets(filename, sizeof(filename), stdin)) 
    {
        int i = 0;
        while (filename[i] != '\0') 
        {
            if (filename[i] == '\n') 
            {
                filename[i] = '\0';
                break;
            }
            i++;
        }
        if (filename[0] == '\0') 
        {
            sprintf(filename, "test.bmp");
        }
    }

    if (!(fp = fopen(filename, "rb"))) 
    {
        printf("Fayl '%s' ne znaydeno. Stvoryuyemo 'test.bmp'...\n", filename);
        create_sample_bmp("test.bmp");
        fp = fopen("test.bmp", "rb");
        if (!fp) 
        {
            perror("Error opening file");
            return -1;
        }
    }

    BMP_FILE_HEADER file_header;
    BMP_INFO_HEADER info_header;

    if (fread(&file_header, sizeof(BMP_FILE_HEADER), 1, fp) != 1 ||
        fread(&info_header, sizeof(BMP_INFO_HEADER), 1, fp) != 1) 
    {
        printf("Pomilka chytannya zagolovka BMP!\n");
        fclose(fp);
        return -1;
    }

    fclose(fp);

    if (file_header.bfType != 0x4D42) 
    {
        printf("Pomilka: tse ne BMP-fayl!\n");
        return -1;
    }

    long total_pixels = (long)info_header.biWidth * abs(info_header.biHeight);

    printf("\n=== Information pro BMP-fayl ===\n");
    printf("Rozmir:              %u bayt\n", file_header.bfSize);
    printf("Zmishennya do pikseliv:    %u bayt\n", file_header.bfOffBits);
    printf("Rozmiri (Shyryna x Vysota): %d x %d tochok\n",
        info_header.biWidth, abs(info_header.biHeight));
    printf("Zagalna kilkist tochok:    %ld pikseliv\n", total_pixels);
    printf("Glybyna kolyoru:           %u bit na piksel\n", info_header.biBitCount);

    printf("Kolyrova palitra:          ");
    if (info_header.biBitCount <= 8) {
        unsigned int palette_colors = info_header.biClrUsed ? info_header.biClrUsed : (1 << info_header.biBitCount);
        printf("Vykorystovuyetsya (%u koloriv u tablytsi)\n", palette_colors);
    }
    else {
        printf("Bez palitry (TrueColor, %u-bit RGB)\n", info_header.biBitCount);
    }

    printf("Stisnennya (Compression):  %u (%s)\n",
        info_header.biCompression,
        info_header.biCompression == 0 ? "bez stisnennya (BI_RGB)" : "stisnutyi");
    printf("Rozdilna zdatnist (X x Y): %d x %d pikseliv/metr\n",
        info_header.biXPelsPerMeter, info_header.biYPelsPerMeter);

    return 0;
}
