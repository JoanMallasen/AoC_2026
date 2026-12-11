# Advent of Code - Entrega Intermedia

Repositorio con las soluciones desarrolladas por el grupo para los retos de Advent of Code.

---

## Días incluidos y técnicas empleadas

### Día 1 (`/dia01`)
* **Estructuras de datos:**
  * **Tabla Hash (`HashTable<int>`):** Implementación propia utilizada como diccionario para mapear cada identificador (`std::string`) con su frecuencia de aparición (`int`), garantizando acceso y actualización en tiempo promedio $O(1)$.
  * **Lista Enlazada (`ListLinked<std::string>`):** Estructura auxiliar propia empleada para registrar los identificadores únicos durante la lectura del fichero y poder iterar posteriormente sobre todas las claves almacenadas en la tabla hash.
  * **Pares Clave-Valor (`TableEntry<int>`):** Utilizados para mantener los tres elementos con mayor frecuencia.
* **Técnicas algorítmicas:**
  * Conteo de frecuencias mediante búsqueda y actualización dinámica en tabla hash con manejo de excepciones (`std::runtime_error`) para detectar nuevas inserciones.
  * Selección lineal en una única pasada ($O(N)$) sobre los elementos únicos para calcular los 3 máximos (*Top-3*) sin necesidad de ordenar la colección completa.

### Día 2: Fulminating Farmland (`/dia02`)
* **Estructuras de datos:**
  * **Árboles Binarios de Búsqueda Balanceados (`std::map`):** Implementados internamente en C++ como Árboles Rojo-Negro (*Red-Black Trees*). Se emplean dos instancias: `map<char, int>` para asociar cada carácter de color a su posición numérica (`0..5`) y `map<int, int>` para contabilizar las frecuencias disponibles de cada color.
  * **Cadenas de caracteres (`std::string`):** Para almacenar tanto el patrón cíclico base como la secuencia de instrucciones leída del fichero.
* **Técnicas algorítmicas:**
  * *Parte 1:* Simulación directa mediante aritmética modular para calcular distancias cíclicas en un anillo de 6 estados.
  * *Parte 2:* Estrategia Voraz (*Greedy*) para reorganizar las instrucciones eligiendo en cada iteración el color disponible que maximiza localmente la distancia recorrida por el robot.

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

## Declaración de USO de IA

============================================================================
ADVENT OF CODE 2026 - ENTREGA 1/2
DECLARACIÓN DE AUTORÍA Y USO DE INTELIGENCIA ARTIFICIAL 
============================================================================ 

Grupo / Integrantes: Joan Mallasén Rodríguez, Álvaro Saiz Puchades, Vicente Santos Calle

¿SE HA UTILIZADO IA EN ESTA ENTREGA? (Marcar una opción): 
[ ] NO se ha utilizado ninguna herramienta de IA. 
[X] SÍ se ha utilizado asistencia por IA. 
 
EN CASO AFIRMATIVO: 
- Herramienta(s) usada(s): Gemini, ChatGPT

- Uso principal: Principalmente hemos empleado la IA para resolver las dudas surgidas sobre el uso de estructuras adecuadas, para saber cuál era la técnica idónea a usar. También se han resuelto algunos errores de sintaxis.

 
Declaración (marca la casilla)
[X] Confirmamos que el código compila sin errores y hemos leído y respetamos 
    las condiciones del Advent of Code que es encuentran en https://adventofcode.com/2026/about 

    


