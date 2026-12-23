#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Árbol Binario de Búsqueda (BST) genérico
template <typename K, typename V>
class ArbolBST {
private:
    struct Nodo {
        K clave;
        V valor;
        Nodo* izq;
        Nodo* der;

        Nodo(K k, V v) : clave(k), valor(v), izq(nullptr), der(nullptr) {}
    };

    Nodo* raiz;

    Nodo* insertarRec(Nodo* nodo, K clave, V valor) {
        if (nodo == nullptr) {
            return new Nodo(clave, valor);
        }
        if (clave < nodo->clave) {
            nodo->izq = insertarRec(nodo->izq, clave, valor);
        } else if (clave > nodo->clave) {
            nodo->der = insertarRec(nodo->der, clave, valor);
        } else {
            nodo->valor = valor;
        }
        return nodo;
    }

    Nodo* buscarRec(Nodo* nodo, K clave) const {
        if (nodo == nullptr || nodo->clave == clave) {
            return nodo;
        }
        if (clave < nodo->clave) {
            return buscarRec(nodo->izq, clave);
        }
        return buscarRec(nodo->der, clave);
    }

    void liberarRec(Nodo* nodo) {
        if (nodo != nullptr) {
            liberarRec(nodo->izq);
            liberarRec(nodo->der);
            delete nodo;
        }
    }

public:
    ArbolBST() : raiz(nullptr) {}

    ~ArbolBST() {
        liberarRec(raiz);
    }

    void insertar(K clave, V valor) {
        raiz = insertarRec(raiz, clave, valor);
    }

    V& obtener(K clave) {
        Nodo* res = buscarRec(raiz, clave);
        if (res == nullptr) {
            insertar(clave, V());
            res = buscarRec(raiz, clave);
        }
        return res->valor;
    }

    V& operator[](K clave) {
        return obtener(clave);
    }
};

int main() {
    string order = "roygbv";
    ifstream file("prog.txt");
    string prog;
    if (!(file >> prog)) return 1;

    // Mapeo de color a índice (0..5)
    ArbolBST<char, int> idx;
    for (int i = 0; i < 6; ++i) {
        idx[order[i]] = i;
    }

    // Parte 1: simulación secuencial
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

    // Parte 2: conteo de frecuencias
    ArbolBST<int, int> c;
    for (char ch : prog) {
        c[idx[ch]]++;
    }

    // Estrategia voraz (maximizar distancia en cada salto)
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
