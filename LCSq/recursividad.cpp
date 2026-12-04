#include <iostream>
#include <string>
#include <chrono>
using namespace std;
using namespace chrono;

// LCSq: subsecuencia comun mas larga (no necesita ser continua).
int lcsq(const string& a, const string& b, int i, int j) {
    if (i == (int)a.size() || j == (int)b.size()) return 0;

    if (a[i] == b[j])
        return 1 + lcsq(a, b, i + 1, j + 1);

    int avanzarA = lcsq(a, b, i + 1, j);
    int avanzarB = lcsq(a, b, i, j + 1);
    return (avanzarA > avanzarB) ? avanzarA : avanzarB;
}

int main() {
    string a, b;
    cout << "Primera cadena: ";
    cin >> a;
    cout << "Segunda cadena: ";
    cin >> b;

    auto inicio = steady_clock::now();
    int resultado = lcsq(a, b, 0, 0);
    auto fin = steady_clock::now();

    cout << "Longitud de la subsecuencia comun mas larga: " << resultado << endl;
    cout << "Tiempo (microsegundos): "
         << duration_cast<microseconds>(fin - inicio).count() << endl;
    return 0;
}
