#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using namespace chrono;

int mochila(int capacidad, const vector<int>& pesos, const vector<int>& valores, int n) {
    if (n == 0 || capacidad == 0) return 0;

    if (pesos[n - 1] > capacidad)
        return mochila(capacidad, pesos, valores, n - 1);

    int noTomar = mochila(capacidad, pesos, valores, n - 1);
    int tomar = valores[n - 1] +
                mochila(capacidad - pesos[n - 1], pesos, valores, n - 1);

    return (tomar > noTomar) ? tomar : noTomar;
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
