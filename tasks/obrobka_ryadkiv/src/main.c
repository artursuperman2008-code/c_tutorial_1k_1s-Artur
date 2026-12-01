#include "app.h"
#define MAX_LEN 256

int main() 
{
    char str[MAX_LEN];
    int punct_count = 0;

    printf("Vvedit ryadok:\n");
    fgets(str, sizeof(str), stdin);

    str[strcspn(str, "\n")] = '\0';

    for (int i = 0; str[i] != '\0'; i++) 
    {
        if (ispunct((unsigned char)str[i])) 
        {
            punct_count++;
        }
    }

    printf("\nVvedenyi ryadok: \"%s\"\n", str);
    printf("Kilkist znakiv punktuatsiyi: %d\n", punct_count);

    return 0;
}

