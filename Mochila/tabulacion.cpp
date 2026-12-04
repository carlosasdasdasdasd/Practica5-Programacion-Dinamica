#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using namespace chrono;

int mochila(int capacidad, const vector<int>& pesos, const vector<int>& valores, int n) {
    vector<vector<int>> dp(n + 1, vector<int>(capacidad + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int c = 0; c <= capacidad; c++) {
            dp[i][c] = dp[i - 1][c];
            if (pesos[i - 1] <= c) {
                int tomar = valores[i - 1] + dp[i - 1][c - pesos[i - 1]];
                if (tomar > dp[i][c]) dp[i][c] = tomar;
            }
        }
    }
    return dp[n][capacidad];
}

int main() {
    int n, capacidad;
    cout << "Numero de objetos y capacidad: ";
    cin >> n >> capacidad;

    vector<int> pesos(n), valores(n);
    cout << "Escribe los " << n << " pesos: ";
    for (int i = 0; i < n; i++) cin >> pesos[i];

    cout << "Escribe los " << n << " valores: ";
    for (int i = 0; i < n; i++) cin >> valores[i];

    auto inicio = steady_clock::now();
    int resultado = mochila(capacidad, pesos, valores, n);
    auto fin = steady_clock::now();

    cout << "Valor maximo: " << resultado << endl;
    cout << "Tiempo (microsegundos): "
         << duration_cast<microseconds>(fin - inicio).count() << endl;
    return 0;
}
