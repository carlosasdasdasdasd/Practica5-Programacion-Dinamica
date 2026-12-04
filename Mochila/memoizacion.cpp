#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using namespace chrono;

int mochila(int capacidad, const vector<int>& pesos, const vector<int>& valores,
            int n, vector<vector<int>>& memo) {
    if (n == 0 || capacidad == 0) return 0;

    if (memo[n][capacidad] != -1) return memo[n][capacidad];

    int resultado;
    if (pesos[n - 1] > capacidad) {
        resultado = mochila(capacidad, pesos, valores, n - 1, memo);
    } else {
        int noTomar = mochila(capacidad, pesos, valores, n - 1, memo);
        int tomar = valores[n - 1] +
                    mochila(capacidad - pesos[n - 1], pesos, valores, n - 1, memo);
        resultado = (tomar > noTomar) ? tomar : noTomar;
    }

    memo[n][capacidad] = resultado;
    return resultado;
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

    vector<vector<int>> memo(n + 1, vector<int>(capacidad + 1, -1));

    auto inicio = steady_clock::now();
    int resultado = mochila(capacidad, pesos, valores, n, memo);
    auto fin = steady_clock::now();

    cout << "Valor maximo: " << resultado << endl;
    cout << "Tiempo (microsegundos): "
         << duration_cast<microseconds>(fin - inicio).count() << endl;
    return 0;
}
