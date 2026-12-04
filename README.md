# Tarea 3 - Simulador de asignación de archivos
### Integrantes: Alexander Bravo e Isaías Vásquez

## Descripción

El programa simula la asignación de archivos en un disco mediante tres métodos: contiguo, enlazado e indexado. Durante la simulación se crean y eliminan archivos de forma aleatoria y se realizan accesos a sus bloques. Todo se realiza en memoria, sin crear archivos reales en el disco.

## Compilación y ejecución

Se necesita un ambiente Linux/UNIX y un compilador `g++` compatible con C++17. Desde la carpeta donde se encuentra `temp.cpp`, ejecutar:

```bash
g++ -Wall -Wextra -std=c++17 temp.cpp -o tarea3 -lpthread
./tarea3
```

Se incluye `-lpthread`, aunque el programa no utiliza hilos. Para controlar el tiempo se usa `sleep()` de `<unistd.h>`.

## Parámetros de entrada

El programa solicita los siguientes datos por teclado, en este orden:

| Parámetro | Unidad o valor |
| --- | --- |
| Tamaño del disco | MB |
| Tamaño del bloque | KB |
| Método de asignación | 1: contigua, 2: enlazada, 3: indexada |
| Tamaño máximo de archivo | KB |
| Tamaño mínimo de archivo | KB |

Los tamaños deben ser positivos, el bloque y los archivos no pueden superar el tamaño del disco y el mínimo no puede ser mayor que el máximo. Los límites de archivo deben ser de al menos un byte. Se aceptan decimales y se verifica que los tamaños convertidos sean válidos y que exista al menos un tamaño entero de archivo dentro del rango. Si se ingresa un número inválido, generalmente se vuelve a solicitar; si falla la lectura numérica, el programa termina. El último valor debe ingresarse sin caracteres ni espacios al final.

## Representación del disco y los archivos

Para representar el disco usamos un `vector<int> disco`, donde cada posición corresponde a un bloque físico. El valor `-1` indica que está libre; de lo contrario, contiene el ID del archivo que lo ocupa.

La cantidad de bloques se obtiene dividiendo el tamaño del disco por el tamaño del bloque. Si sobra espacio que no alcanza para formar otro bloque, se informa, pero no se utiliza.

Cada archivo se representa con la estructura `Archivo`, que contiene su ID, su tamaño en bytes y un vector con los bloques asignados. Los archivos activos se guardan en un `vector<Archivo>`. Los ID se asignan de forma incremental y no se reutilizan.

Trabajamos internamente con bytes (`1 KB = 1024 bytes`, `1 MB = 1024 * 1024 bytes`) de tipo `long`. Las entradas se leen como `long double`; el tamaño mínimo de archivo se redondea hacia arriba y el máximo hacia abajo para respetar el rango ingresado.

## Métodos de asignación

### Contigua

Se utiliza First Fit: se recorre el disco desde el inicio hasta encontrar el primer tramo de bloques libres consecutivos donde quepa el archivo. La cantidad de bloques se calcula dividiendo el tamaño del archivo por el tamaño del bloque y redondeando hacia arriba.

El costo de acceso es de 1 acceso, ya que se puede ubicar directamente el bloque solicitado.

### Enlazada

Se utilizan los primeros bloques libres, aunque no sean consecutivos. Reservamos 4 bytes por bloque para representar el puntero al siguiente bloque, por lo que la capacidad disponible para datos es `bloqueBytes - 4`.

El orden del vector de bloques representa los enlaces del archivo. No se guardan punteros reales. Para acceder a un bloque lógico se considera el recorrido desde el primer bloque, por lo que el costo es `bloqueVirtual + 1` (los índices parten en 0).

### Indexada

Se utilizan bloques de datos y bloques índice. Cada referencia ocupa 4 bytes, por lo que en un bloque índice caben `bloqueBytes / 4` punteros (división entera).

La cantidad de bloques de datos se obtiene dividiendo el tamaño del archivo por el tamaño del bloque. Luego se divide la cantidad de bloques de datos por los punteros que caben en cada bloque índice. Ambas cantidades se redondean hacia arriba.

En el vector del archivo guardamos primero los bloques de datos y después los bloques índice. Ambos ocupan espacio en el disco. Se pueden utilizar varios bloques índice por archivo, sin indexación multinivel. El costo simulado es de 2 accesos: uno al bloque índice correspondiente y otro al bloque de datos.

En los métodos enlazado e indexado se verifica que los bloques seleccionados sean suficientes antes de marcarlos como ocupados, para evitar dejar archivos asignados parcialmente.

## Funcionamiento de la simulación

El programa utiliza un contador de tiempo y `sleep(1)` para ejecutar los eventos de forma secuencial:

- Cada 2 segundos se intenta crear un archivo de tamaño aleatorio dentro del rango ingresado. Se utiliza `rand()` con una semilla inicializada mediante `srand(time(NULL))`.
- Desde el segundo 30, cada 5 segundos se elimina un archivo aleatorio, si hay archivos activos, y se liberan sus bloques.
- Después de eliminar, se selecciona otro archivo al azar (si queda alguno) y se simula un acceso a una posición lógica dentro de este.

Cuando coinciden los eventos, primero se realiza la creación, luego la eliminación y finalmente el acceso. Si falla la creación, la simulación termina antes de realizar los otros eventos.

En cada acceso se calcula el bloque lógico y el desplazamiento dentro del bloque. Para la asignación enlazada se utiliza la capacidad disponible después de descontar los 4 bytes del puntero. Con el vector del archivo se obtiene el bloque físico y se calcula la dirección física:

```text
direccionFisica = bloqueFisico * bloqueBytes + offset
```

Se muestra la dirección lógica, el bloque físico, la dirección física y la cantidad de accesos necesarios. En indexada también se muestra el bloque índice utilizado. Los costos representan accesos simulados, no lecturas reales del disco.

## Funciones principales

| Función | Descripción |
| --- | --- |
| `asignarArchivo()` | Busca y asigna los bloques según el método seleccionado. Retorna `false` si no puede asignar el archivo. |
| `eliminarArchivo()` | Libera los bloques marcándolos con `-1` y elimina el archivo del vector de activos. |
| `accederArchivo()` | Genera una dirección lógica aleatoria, calcula su ubicación física y retorna el costo del acceso. |
| `calcularFragmentacion()` | Calcula la fragmentación externa para el método contiguo. |
| `main()` | Solicita los parámetros, inicializa el disco, controla los eventos y muestra las estadísticas. |

## Fragmentación y término de la simulación

Para medir la fragmentación externa en la asignación contigua usamos la siguiente diferencia:

```text
Fragmentación = bloques libres totales - mayor tramo libre consecutivo
```

Así obtenemos la cantidad de bloques libres que quedan fuera del tramo consecutivo más grande. Este valor se actualiza después de cada creación y eliminación. En enlazada e indexada se considera cero, ya que no necesitan bloques consecutivos.

La simulación termina cuando no se puede asignar un nuevo archivo. En contigua se distingue si faltan bloques libres o si hay suficientes, pero están separados por la fragmentación externa.

Al finalizar se muestran los archivos creados y eliminados, las consultas realizadas, los accesos acumulados y su promedio por consulta, la fragmentación externa, los bloques libres y ocupados y el porcentaje de utilización del disco. El porcentaje se calcula sobre los bloques completos del disco, incluyendo los bloques índice y el espacio reservado para punteros dentro de los bloques ocupados. Si no hubo consultas, el promedio de accesos es 0.

## Ejemplo de ejecución

Para probar el programa se pueden ingresar los siguientes valores:

| Parámetro | Valor |
| --- | --- |
| Disco | 1 MB |
| Bloque | 4 KB |
| Método | 1 |
| Tamaño máximo | 32 KB |
| Tamaño mínimo | 8 KB |

Con estos valores se obtienen 256 bloques y hay capacidad suficiente para llegar al segundo 30 y observar los eventos de eliminación y acceso. Para probar los otros métodos, se puede cambiar el valor del método a 2 o 3. Los tamaños, bloques asignados y resultados dependen de los eventos aleatorios de cada ejecución.

Para enlazada se necesita un bloque de más de 4 bytes y para indexada uno de al menos 4 bytes. Si no se cumple, la asignación falla y el programa termina con el mensaje de falta de espacio.

## Video demostrativo
https://youtu.be/YMW4XLAxcVY
