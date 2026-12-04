#include <iostream>
#include <vector>
#include <chrono>
#include <climits>
using namespace std;
using namespace chrono;

int cambio(int cantidad, const vector<int>& monedas) {
    const int INF = INT_MAX / 2;
    vector<int> dp(cantidad + 1, INF);
    dp[0] = 0;

    for (int c = 1; c <= cantidad; c++) {
        for (int moneda : monedas) {
            if (moneda <= c && dp[c - moneda] + 1 < dp[c])
                dp[c] = dp[c - moneda] + 1;
        }
    }
    return dp[cantidad];
}

int main() {
    int m, cantidad;
    cout << "Numero de denominaciones y cantidad: ";
    cin >> m >> cantidad;

    vector<int> monedas(m);
    cout << "Escribe las denominaciones positivas: ";
    for (int i = 0; i < m; i++) cin >> monedas[i];

    auto inicio = steady_clock::now();
    int resultado = cambio(cantidad, monedas);
    auto fin = steady_clock::now();

    if (resultado >= INT_MAX / 4) cout << "No es posible formar la cantidad." << endl;
    else cout << "Minimo de monedas: " << resultado << endl;

    cout << "Tiempo (microsegundos): "
         << duration_cast<microseconds>(fin - inicio).count() << endl;
    return 0;
}
