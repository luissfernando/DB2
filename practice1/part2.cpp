#include <iostream>
#include <vector>
#include <cstdint>  // uint8_t
#include <cstring>  // memset

using namespace std;

// Estructura alineada :  evita padding raros
struct alignas(8) Registro {
    int id;
    char nombre[20];
    double valor;
};

int main() {
    cout << "=== 1. Reserva de memoria con new ===\n";
    int *p = new int;
    *p = 42;
    cout << "Valor: " << *p << endl;
    delete p; 

    cout << "\n=== 2. Uso de buffer de pagina con vector ===\n";
    vector<uint8_t> pagina(4096); // 4 KB
    // llenar la pagina con 7 s
    for (int i = 0; i < 4096; i++) {
        pagina[i] = 7;
    }
    cout << "Primer byte de pagina: " << (int)pagina[0] << endl;
    
    cout << "\n=== 3. Uso de estructura alineada ===\n";
    Registro r{1, "Fernando", 99.5};
    cout << "ID: " << r.id << endl;
    cout << "Nombre: " << r.nombre << endl;
    cout << "Valor: " << r.valor << endl;
    cout << "Tamaño del registro: " << sizeof(Registro) << " bytes\n";
    
    // aqui hay fuga de memoria
    cout << "\n=== 4. Ejemplo de memory leak (NO HACER) ===\n";
    int *leak = new int(100);
    cout << "Valor leak: " << *leak << endl;
  
    // lo correcto
    cout << "\n=== 5. Uso correcto evitando leak ===\n";
    int *ok = new int(200);
    cout << "Valor ok: " << *ok << endl;
    delete ok; // ✔ correcto
    return 0;
}
