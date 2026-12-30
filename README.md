# Advent of Code - Entrega Final

Repositorio con las soluciones desarrolladas por el grupo para los retos de Advent of Code.

---

## Días incluidos y técnicas empleadas

### Día 1: Dusty Shed (`/dia01`)
- **Estructuras de datos:**
  - **Tabla Hash (`HashTable<int>`):** Implementación propia utilizada como diccionario para mapear cada identificador (`std::string`) con su frecuencia de aparición (`int`), garantizando acceso y actualización en tiempo promedio $O(1)$.
  - **Lista Enlazada (`ListLinked<std::string>`):** Estructura auxiliar propia empleada para registrar los identificadores únicos durante la lectura del fichero y poder iterar posteriormente sobre todas las claves almacenadas en la tabla hash.
  - **Pares Clave-Valor (`TableEntry<int>`):** Utilizados para mantener los tres elementos con mayor frecuencia.
- **Técnicas algorítmicas:**
  - Conteo de frecuencias mediante búsqueda y actualización dinámica en tabla hash con manejo de excepciones (`std::runtime_error`) para detectar nuevas inserciones.
  - Selección lineal en una única pasada ($O(N)$) sobre los elementos únicos para calcular los 3 máximos (*Top-3*) sin necesidad de ordenar la colección completa.

### Día 2: Fulminating Farmland (`/dia02`)
- **Estructuras de datos:**
  - **Árbol Binario de Búsqueda propio (`ArbolBST<K, V>`):** Implementación genérica propia en C++ (sin recurrir a `std::map` de la biblioteca estándar). Se emplean dos instancias: `ArbolBST<char, int>` para asociar cada carácter de color a su posición numérica (`0..5`) y `ArbolBST<int, int>` para contabilizar las frecuencias disponibles de cada color.
  - **Cadenas de caracteres (`std::string`):** Para almacenar tanto el patrón cíclico base como la secuencia de instrucciones leída del fichero.
- **Técnicas algorítmicas:**
  - *Parte 1:* Simulación directa mediante aritmética modular para calcular distancias cíclicas en un anillo de 6 estados.
  - *Parte 2:* Estrategia Voraz (*Greedy*) para reorganizar las instrucciones eligiendo en cada iteración el color disponible que maximiza localmente la distancia recorrida por el robot.

### Día 6: Obscured Airfield (`/dia06`)
- **Estructuras de datos:**
  - **Tabla Hash (`HashTable<int>`):** Implementación propia (`HashTable.h`, tamaño `1009`) para mapear el identificador de cada luz (`std::string`) a un índice entero único (`0..n-1`), gestionando nuevas inserciones mediante captura de `std::runtime_error`.
  - **Grafo no dirigido con listas de adyacencia (`std::vector<std::vector<int>>`):** Representa las conexiones bidireccionales entre luces evitando bucles y aristas duplicadas.
  - **Vectores auxiliares y cola (`std::vector`, `std::queue`):** `nombres` para recuperar el identificador original a partir del índice, `dist` para registrar la distancia desde el borde y una cola FIFO para el recorrido.
- **Técnicas algorítmicas:**
  - *Lectura y construcción del grafo:* Procesamiento de líneas con formato `"origen-vecino1,vecino2,..."` mediante `std::stringstream`, limpiando retornos de carro (`\r`).
  - *Búsqueda en Anchura (BFS) multi-origen:* Se inicializa la cola con todos los nodos del borde (aquellos con grado `< 4`) a distancia `0` y se expande hacia el interior capa por capa. La última luz extraída de la cola corresponde a la luz central.

---

## Compilación y Ejecución

No hace falta pasar argumentos por línea de comandos al ejecutar. **Importante:** es imprescindible entrar en la carpeta de cada día antes de ejecutar para que el programa encuentre su fichero `.txt` correspondiente.

### Día 1 (`Day1_Dusty-Shed.cpp`)
Desde la raíz del repositorio, ejecuta:

```bash
cd Day1
g++ -std=c++17 Day1_Dusty-Shed.cpp -o dia1
./dia1        # En Windows: dia1.exe
```

### Día 2 (`Dia2 - Fulminating Farmland.cpp`)
Desde la raíz del repositorio, ejecuta (el nombre del archivo va entre comillas por los espacios):

```bash
cd Day2
g++ -std=c++17 "Dia2 - Fulminating Farmland.cpp" -o dia2
./dia2        # En Windows: dia2.exe
```

### Día 6 (`Day6_Obscured-Airfield.cpp`)
Desde la raíz del repositorio, ejecuta (asegurándote de que la ruta a `PRA_2627_P2/HashTable.h` sea correcta):

```bash
cd Day6
g++ -std=c++17 Day6_Obscured-Airfield.cpp -o dia6
./dia6        # En Windows: dia6.exe
```

---

## Declaración de USO de IA

```text
============================================================================
ADVENT OF CODE 2026 - ENTREGA 2/2
DECLARACIÓN DE AUTORÍA Y USO DE INTELIGENCIA ARTIFICIAL
============================================================================

Grupo / Integrantes: Joan Mallasén Rodríguez, Álvaro Saiz Puchades, Vicente Santos Calle

¿SE HA UTILIZADO IA EN ESTA ENTREGA? (Marcar una opción):
[ ] NO se ha utilizado ninguna herramienta de IA.
[X] SÍ se ha utilizado asistencia por IA.

EN CASO AFIRMATIVO:
- Herramienta(s) usada(s): Gemini, ChatGPT

- Propósito: Se ha utilizado como apoyo para resolver dudas, consultar qué
  técnica o estructura de datos era más adecuada en cada caso y corregir
  errores puntuales de sintaxis.

- Prompts principales utilizados:
  1. "Ayúdame a implementar en C++ la estructura de un grafo no dirigido con
     listas de adyacencia (usando mi HashTable.h) y la lectura de líneas
     \"id-vecino1,vecino2,...\" desde input_Day6.txt. Dame solo la clase
     del grafo y la carga de datos, sin resolver la lógica."
  2. "¿Cómo introducirías un árbol propio en lugar de emplear las estructuras
     que da C++ en la biblioteca estándar?"
  3. "En la Parte 2 del Día 2, ¿es correcta una estrategia voraz que en cada
     paso elija el color disponible más lejano para maximizar la distancia
     total?"
  4. "¿Por qué en el algoritmo voraz del Día 2 hace falta usar d >= max_d en
     lugar de d > max_d cuando hay colores repetidos?"

Declaración (marca la casilla)
[X] Confirmamos que el código compila sin errores y hemos leído y respetamos
    las condiciones del Advent of Code que se encuentran en
    [https://adventofcode.com/2026/about](https://adventofcode.com/2026/about)
```
