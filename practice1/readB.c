#include <stdio.h>
#include <stdlib.h>

struct Estudiante {
    int codigo;
    char nombre[30];
    int edad;
};

void guardar() {
    FILE *archivo = fopen("estudiantes.bin", "ab"); // agregar en binario
    if (archivo == NULL) {
        printf("Error al abrir archivo\n");
        return;
    }
    struct Estudiante e;

    printf("Codigo: ");
    scanf("%d", &e.codigo);

    printf("Nombre: ");
    scanf(" %[^\n]", e.nombre);

    printf("Edad: ");
    scanf("%d", &e.edad);

    fwrite(&e, sizeof(e), 1, archivo);

    fclose(archivo);
}
void mostrar() {
    FILE *archivo = fopen("estudiantes.bin", "rb");

    if (archivo == NULL) {
        printf("No hay datos\n");
        return;
    }

    struct Estudiante e;

    while (fread(&e, sizeof(e), 1, archivo)) {
        printf("\nCodigo: %d\n", e.codigo);
        printf("Nombre: %s\n", e.nombre);
        printf("Edad: %d\n", e.edad);
    }

    fclose(archivo);
}
void buscar() {
    FILE *archivo = fopen("estudiantes.bin", "rb");

    if (archivo == NULL) {
        printf("No hay datos\n");
        return;
    }

    int cod;
    printf("Ingrese codigo a buscar: ");
    scanf("%d", &cod);

    struct Estudiante e;
    int encontrado = 0;

    while (fread(&e, sizeof(e), 1, archivo)) {
        if (e.codigo == cod) {
            printf("\nEncontrado:\n");
            printf("Nombre: %s\n", e.nombre);
            printf("Edad: %d\n", e.edad);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("No encontrado\n");
    }

    fclose(archivo);
}
int main() {
    int opcion;

    do {
        printf("\n--- MENU ---\n");
        printf("1. Guardar estudiante\n");
        printf("2. Mostrar estudiantes\n");
        printf("3. Buscar estudiante\n");
        printf("4. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1: guardar(); break;
            case 2: mostrar(); break;
            case 3: buscar(); break;
        }

    } while(opcion != 4);

    return 0;
}