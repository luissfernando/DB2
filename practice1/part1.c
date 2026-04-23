#include <stdio.h>
#include <string.h>

#define SIZE_PAG 4096
#define NUM_PAG 10
void mostrar(){
    FILE *f = fopen("data.db", "rb");
    char buffer[SIZE_PAG];
    for (int i = 0; i < NUM_PAG; i++) {
        if (fread(buffer, SIZE_PAG, 1, f) != 1) {
            perror("Error de lectura");
            break;
        }
        printf("Página %d, primer byte: %d\n", i, (unsigned char)buffer[0]);
    }

    fclose(f);
}
int main() {
    FILE *f = fopen("data.db", "wb");
    char buffer[SIZE_PAG];
    for (int i = 0; i < NUM_PAG; i++) {
        memset(buffer, i, SIZE_PAG);
        fwrite(buffer, SIZE_PAG, 1, f);
    }
    fclose(f);
    mostrar();
    return 0;
}