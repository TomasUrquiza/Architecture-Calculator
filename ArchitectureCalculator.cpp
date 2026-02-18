#include <iostream>
#include <string>
#include <algorithm>
#include <bitset>

using namespace std;

string decimalABase(int numero, int base) {
    if (numero == 0) return "0";
    
    string digitos = "0123456789ABCDEF";
    string resultado = "";
    
    while (numero > 0) {
        int resto = numero % base;
        resultado += digitos[resto];
        numero /= base;
    }
    
    reverse(resultado.begin(), resultado.end());
    return resultado;
}

void mostrarIEEE754(float numero) {
    unsigned int* punteroBinario = (unsigned int*)&numero;
    
    cout << "IEEE 754 (32 bits): " << bitset<32>(*punteroBinario) << endl;
    
    unsigned int bits = *punteroBinario;
    unsigned int signo = (bits >> 31) & 1;
    unsigned int exponente = (bits >> 23) & 0xFF;
    unsigned int mantisa = bits & 0x7FFFFF;
    
    cout << "  Signo: " << signo << endl;
    cout << "  Exponente: " << bitset<8>(exponente) << endl;
    cout << "  Mantisa: " << bitset<23>(mantisa) << endl;
}

int main() {
    int opcion;
    cout << "=== CALCULADORA DE ARQUITECTURA ===" << endl;
    cout << "1. Convertir Entero (Dec -> Bin/Oct/Hex)" << endl;
    cout << "2. Analizar Flotante (IEEE 754)" << endl;
    cout << "Elige: ";
    cin >> opcion;

    if (opcion == 1) {
        int num;
        cout << "Ingresa un entero decimal: ";
        cin >> num;
        cout << "Binario: " << decimalABase(num, 2) << endl;
        cout << "Octal:   " << decimalABase(num, 8) << endl;
        cout << "Hexa:    " << decimalABase(num, 16) << endl;
    } 
    else if (opcion == 2) {
        float num;
        cout << "Ingresa un numero con decimales: ";
        cin >> num;
        mostrarIEEE754(num);
    }

    return 0;
}