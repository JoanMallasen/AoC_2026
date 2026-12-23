#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <stdexcept>
#include "../../PRA_2627_P2/HashTable.h"

// Devuelve el índice de una luz.
// Si no existía, la añade.
int obtenerIndice(const std::string& id, HashTable<int>& tablaIds,
                  std::vector<std::string>& nombres,
                  std::vector<std::vector<int>>& adj) { 
    try {
        return tablaIds.search(id);
    } catch (const std::runtime_error&) {
        int pos = nombres.size();
        tablaIds.insert(id, pos);
        nombres.push_back(id);
        adj.push_back(std::vector<int>());
        return pos;
    }
}

// Añade la conexión en ambos sentidos evitando duplicados
void anadirArista(int u, int v, std::vector<std::vector<int>>& adj) {
    if (u == v) return;

    for (int i = 0; i < (int)adj[u].size(); i++) {
        if (adj[u][i] == v) return;
    }

    adj[u].push_back(v);
    adj[v].push_back(u);
}

// Procesa una línea con formato "origen-vecino1,vecino2,..."
void leerLinea(const std::string& lineaOriginal, HashTable<int>& tablaIds,
               std::vector<std::string>& nombres,
               std::vector<std::vector<int>>& adj) {
    std::string linea = lineaOriginal;
    if (!linea.empty() && linea.back() == '\r') {
        linea.pop_back();
    }
    if (linea.empty()) return;

    size_t guion = linea.find('-');
    if (guion == std::string::npos) return;

    std::string origen = linea.substr(0, guion);
    std::string resto = linea.substr(guion + 1);

    int u = obtenerIndice(origen, tablaIds, nombres, adj);

    std::stringstream ss(resto);
    std::string vecino;
    while (std::getline(ss, vecino, ',')) {
        if (!vecino.empty()) {
            int v = obtenerIndice(vecino, tablaIds, nombres, adj);
            anadirArista(u, v, adj);
        }
    }
}

// BFS desde todo el borde hacia dentro: la última luz que sale es el centro
std::string buscarCentro(const std::vector<std::string>& nombres,
                         const std::vector<std::vector<int>>& adj) {
    int n = nombres.size();
    if (n == 0) return "";
    if (n == 1) return nombres[0];

    std::vector<int> dist(n, -1);
    std::queue<int> cola;

    for (int i = 0; i < n; i++) {
        if ((int)adj[i].size() < 4) {
            dist[i] = 0;
            cola.push(i);
        }
    }

    int ultimo = -1;
    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();
        ultimo = u;

        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                cola.push(v);
            }
        }
    }

    if (ultimo == -1) return "";
    return nombres[ultimo];
}

int main() {
    std::ifstream file("input_Day6.txt");
    if (!file.is_open()) {
        std::cerr << "Error al abrir input_Day6.txt\n";
        return 1;
    }

    HashTable<int> tablaIds(1009);
    std::vector<std::string> nombres;
    std::vector<std::vector<int>> adj;

    std::string linea;
    while (std::getline(file, linea)) {
        leerLinea(linea, tablaIds, nombres, adj);
    }
    file.close();

    std::cout << "Total de luces: " << nombres.size() << "\n";
    std::cout << "Luz central: " << buscarCentro(nombres, adj) << "\n";

    return 0;
}
