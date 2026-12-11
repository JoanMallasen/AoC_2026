#include <iostream>
#include <fstream>
#include <string>
#include <map>

using namespace std;

int main() {
    string order = "roygbv";
    ifstream file("prog.txt");
    string prog;
    if (!(file >> prog)) return 1;

    // Árbol Binario de Búsqueda (Red-Black Tree) para mapear cada carácter a su índice (0..5)
    map<char, int> idx;
    for (int i = 0; i < 6; ++i) {
        idx[order[i]] = i;
    }

    // Parte 1: simulación directa consultando el árbol
    int pos = 0;
    long long total1 = 0;
    for (char ch : prog) {
        int t = idx[ch];
        int dist = (t - pos + 6) % 6;
        if (dist == 0) dist = 6;
        
        total1 += dist;
        pos = t;
    }
    cout << total1 << "\n";

    // Parte 2: árbol de frecuencias (ordenado por clave)
    map<int, int> c;
    for (char ch : prog) {
        c[idx[ch]]++;
    }

    pos = 0;
    long long total2 = 0;
    for (size_t i = 0; i < prog.length(); ++i) {
        int max_d = -1;
        int best_t = -1;

        for (int t = 0; t < 6; ++t) {
            if (c[t] > 0) {
                int d = (t - pos + 6) % 6;
                if (d == 0) d = 6;

                if (d >= max_d) {
                    max_d = d;
                    best_t = t;
                }
            }
        }

        total2 += max_d;
        pos = best_t;
        c[best_t]--;
    }
    cout << total2 << "\n";

    return 0;
}
