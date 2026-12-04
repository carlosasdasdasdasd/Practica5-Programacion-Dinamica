#include <iostream>
#include <string>
#include <chrono>
using namespace std;
using namespace chrono;

// Devuelve la longitud de la subcadena comun que termina en i y j.
int sufijoComun(const string& a, const string& b, int i, int j) {
    if (i < 0 || j < 0) return 0;
    if (a[i] != b[j]) return 0;
    return 1 + sufijoComun(a, b, i - 1, j - 1);
}

int lcs(const string& a, const string& b) {
    int mejor = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        for (int j = 0; j < (int)b.size(); j++) {
            int actual = sufijoComun(a, b, i, j);
            if (actual > mejor) mejor = actual;
        }
    }
    return mejor;
}

int main() {
    string a, b;
    cout << "Primera cadena: ";
    cin >> a;
    cout << "Segunda cadena: ";
    cin >> b;

    auto inicio = steady_clock::now();
    int resultado = lcs(a, b);
    auto fin = steady_clock::now();

    cout << "Longitud de la subcadena comun mas larga: " << resultado << endl;
    cout << "Tiempo (microsegundos): "
         << duration_cast<microseconds>(fin - inicio).count() << endl;
    return 0;
}
