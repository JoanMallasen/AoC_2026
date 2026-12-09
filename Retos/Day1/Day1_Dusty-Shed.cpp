#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

#include "../../PRA_2627_P2/HashTable.h"

int main() {
    std::ifstream file("input_Day1.txt");
    if(!file.is_open()) {
        std::cerr << "Error al abrir el fichero (.txt)\n";
        return 1;
    }

    // Tabla Hash: Clave = string (ID), Valor = int (frecuencia)
    HashTable<int> frecuencias(2001);

    // Lista enlazada para guardar los ID distintos solo una vez
    ListLinked<std::string> unicos;

    std::string id;
    while (file >> id) {
        try {
            // CASO 1: El ID ya está en la tabla
            int cuenta = frecuencias.remove(id);    // Se elimina de la tabla y devuelve el contador acumulado hasta ahora
            
            frecuencias.insert(id, cuenta + 1);     // Volvemos a insertar el ID con su contador incrementado
            
        } catch (const std::runtime_error&) {
            // CASO 2: El ID no está en la tabla
            frecuencias.insert(id, 1);              // Se inserta en la tabla con frecuencia a 1
            unicos.prepend(id);
        }
    }
    file.close();

    TableEntry<int> top1("", 0);    
    TableEntry<int> top2("", 0);
    TableEntry<int> top3("", 0);

    // Comparamos todos los IDs únicos de la lista
    while (!unicos.empty()) {
        std::string clave = unicos.remove(0);
        int cuenta = frecuencias.search(clave);
        
        // Comparamos la frecuencia del ID actual con los 3 mejores y actualizamos el top si es necesario
        if (cuenta > top1.value) {
            top3 = top2;
            top2 = top1;
            top1 = TableEntry<int>(clave, cuenta);
        } else if (cuenta > top2.value) {
            top3 = top2;
            top2 = TableEntry<int>(clave, cuenta);
        } else if (cuenta > top3.value) {
            top3 = TableEntry<int>(clave, cuenta);
        }
    }

    long long resultado = std::stoll(top1.key) * std::stoll(top2.key) * std::stoll(top3.key);

    std::cout << "IDs distintos analizados: " << frecuencias.entries() << "\n";
    std::cout << "1º: " << top1 << "\n";   
    std::cout << "2º: " << top2 << "\n";
    std::cout << "3º: " << top3 << "\n";
    std::cout << "Resultado: " << resultado << "\n";

    return 0;
}