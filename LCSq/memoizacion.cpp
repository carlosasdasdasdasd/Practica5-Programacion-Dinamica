#include <iostream>
#include <string>
#include <vector>
#include <chrono>
using namespace std;
using namespace chrono;

int lcsq(const string& a, const string& b, int i, int j,
         vector<vector<int>>& memo) {
    if (i == (int)a.size() || j == (int)b.size()) return 0;
    if (memo[i][j] != -1) return memo[i][j];

    if (a[i] == b[j]) {
        memo[i][j] = 1 + lcsq(a, b, i + 1, j + 1, memo);
    } else {
        int avanzarA = lcsq(a, b, i + 1, j, memo);
        int avanzarB = lcsq(a, b, i, j + 1, memo);
        memo[i][j] = (avanzarA > avanzarB) ? avanzarA : avanzarB;
    }
    return memo[i][j];
}

int main() {
    string a, b;
    cout << "Primera cadena: ";
    cin >> a;
    cout << "Segunda cadena: ";
    cin >> b;

    vector<vector<int>> memo(a.size(), vector<int>(b.size(), -1));

    auto inicio = steady_clock::now();
    int resultado = lcsq(a, b, 0, 0, memo);
    auto fin = steady_clock::now();

    cout << "Longitud de la subsecuencia comun mas larga: " << resultado << endl;
    cout << "Tiempo (microsegundos): "
         << duration_cast<microseconds>(fin - inicio).count() << endl;
    return 0;
}
