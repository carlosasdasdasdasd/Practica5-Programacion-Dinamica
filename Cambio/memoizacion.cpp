#include <iostream>
#include <vector>
#include <chrono>
#include <climits>
using namespace std;
using namespace chrono;

int cambio(int cantidad, const vector<int>& monedas, vector<int>& memo) {
    if (cantidad == 0) return 0;
    if (cantidad < 0) return INT_MAX / 2;
    if (memo[cantidad] != -1) return memo[cantidad];

    int mejor = INT_MAX / 2;
    for (int moneda : monedas) {
        int anterior = cambio(cantidad - moneda, monedas, memo);
        if (anterior + 1 < mejor) mejor = anterior + 1;
    }
    memo[cantidad] = mejor;
    return mejor;
}

int main() {
    int m, cantidad;
    cout << "Numero de denominaciones y cantidad: ";
    cin >> m >> cantidad;

    vector<int> monedas(m);
    cout << "Escribe las denominaciones positivas: ";
    for (int i = 0; i < m; i++) cin >> monedas[i];

    vector<int> memo(cantidad + 1, -1);

    auto inicio = steady_clock::now();
    int resultado = cambio(cantidad, monedas, memo);
    auto fin = steady_clock::now();

    if (resultado >= INT_MAX / 4) cout << "No es posible formar la cantidad." << endl;
    else cout << "Minimo de monedas: " << resultado << endl;

    cout << "Tiempo (microsegundos): "
         << duration_cast<microseconds>(fin - inicio).count() << endl;
    return 0;
}
