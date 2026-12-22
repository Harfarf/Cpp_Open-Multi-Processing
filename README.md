# OpenMP en C++

## Proyecto y Ejecución

Este proyecto trata el uso de OpenMP y threads en C++.

Todo el proyecto se ejecuta desde `Main.cpp`. Para probar un ejercicio hay que descomentar su bloque y dejar comentados los demás.



<br><br>
## (1) Paralelizar un bucle `for`

El ejercicio consiste en paralelizar el siguiente bucle utilizando OpenMP:

```cpp
for (int i = 1; i < VectorLength; i++) {
    x[i] = y[i-1] * 2;
    y[i] = y[i] + i;
}
```

Para ello, utilizamos `#pragma omp parallel` y `#pragma omp for nowait` para distribuir el bucle entre los hilos. Además, variamos el tamaño del vector (`VectorLength`) y el número de hilos (`ThreadAmount`) para medir el overhead de la creación y destrucción de la región paralela, el coste de las barreras de sincronización y el de entrar y salir de una sección crítica.

### Resultados

| Vector Length | Thread Amount | Secuencial (s) | Paralelo (s) | Overhead región paralela (s) | Barrera (s) | Sección crítica (s) |
|---:|---:|---:|---:|---:|---:|---:|
| 10 | 10 | 9.00e-7 | 6.757e-4 | 6.605e-4 | 3.10e-6 | 5.00e-6 |
| 1000 | 10 | 1.48e-5 | 7.253e-4 | 7.056e-4 | 2.80e-6 | 5.10e-6 |
| 10 | 100 | 6.00e-7 | 5.5743e-3 | 5.4512e-3 | 8.95e-5 | 2.77e-5 |
| 1000 | 100 | 1.55e-5 | 8.681e-3 | 8.5265e-3 | 9.74e-5 | 4.88e-5 |
| 50000 | 100 | 7.362e-4 | 9.6044e-3 | 9.3881e-3 | 1.719e-4 | 2.36e-5 |
| 50000 | 1000 | 8.726e-4 | 2.42958e-1 | 2.40514e-1 | 1.97e-3 | 4.565e-4 |
| 1000000 | 10 | 1.56846e-2 | 3.9561e-3 | 1.214e-4 | 7.494e-4 | 6.00e-6 |
| 1000000 | 100 | 1.5418e-2 | 1.42427e-2 | 1.04259e-2 | 3.4559e-3 | 4.71e-5 |

### Conclusiones

En base a los resultados, observamos que el overhead añadido por los constructores de OpenMP aumenta al incrementar el número de hilos.

Tanto el coste de creación y destrucción de la región paralela como el de la barrera de sincronización y la sección crítica aumentan considerablemente cuanto mayor es el número de hilos utilizado.

Por tanto, la paralelización resulta contraproducente cuando el tamaño del vector es pequeño o utilizamos demasiados hilos, ya que el overhead de OpenMP supera el tiempo que ahorramos al repartir el trabajo. En cambio, puede resultar beneficiosa con vectores grandes y un número adecuado de hilos, donde el ahorro de tiempo en el cálculo compensa los costes de paralelización y sincronización.



<br><br>
## (2) Paralelizar el cálculo de la media de una matriz

El ejercicio consiste en calcular la media de los valores alojados en una matriz:

```cpp
for (int row = 0; row < MatrixRows; row++) {
    for (int column = 0; column < MatrixColums; column++) {
        matrixAverage += matrix[row][column];
    }
}
matrixAverage /= (MatrixRows * MatrixColums);
```

Utilizamos `#pragma omp parallel` y `#pragma omp for collapse(2) reduction(+:matrixAverageParallel)` para unir las iteraciones de los dos bucles y repartirlas entre los hilos, sumando los resultados. La división final la hacemos en un `#pragma omp single` para que solo un hilo la ejecute. Además, variamos el tamaño de la matriz y el número de hilos (`ThreadAmount`) para medir el tiempo de cálculo del hilo más lento y el overhead de la región paralela frente a la solución secuencial.

### Resultados

| Tamaño | Hilos | Secuencial (s) | Paralelo (s) | Tiempo de cálculo (s) | Overhead región paralela (s) | Secuencial / paralelo |
|---:|---:|---:|---:|---:|---:|---:|
| 100 × 100 | 10 | 8.1e-5 | 8.19e-4 | 7.4e-5 | 7.45e-4 | 0.10 |
| 100 × 100 | 50 | 8.1e-5 | 3.525e-3 | 1.04e-4 | 3.421e-3 | 0.02 |
| 100 × 200 | 4 | 1.60e-4 | 1.120e-3 | 6.6e-5 | 1.054e-3 | 0.14 |
| 100 × 200 | 16 | 1.61e-4 | 1.215e-3 | 1.26e-4 | 1.089e-3 | 0.13 |
| 1000 × 1000 | 4 | 8.019e-3 | 2.907e-3 | 2.316e-3 | 5.92e-4 | 2.76 |
| 1000 × 1000 | 16 | 8.106e-3 | 3.081e-3 | 1.946e-3 | 1.135e-3 | 2.63 |
| 4000 × 4000 | 4 | 1.29514e-1 | 3.4578e-2 | 3.4127e-2 | 4.51e-4 | 3.75 |
| 4000 × 4000 | 16 | 1.29375e-1 | 3.1342e-2 | 3.0182e-2 | 1.160e-3 | 4.13 |

### Conclusiones

La media calculada en paralelo coincide con la secuencial en todas las ejecuciones, pero el overhead de la región paralela crece al aumentar el número de hilos. 

Con matrices pequeñas el overhead de la región paralela supera el tiempo del cálculo. El cálculo paralelo tarda más que el secuencial, y pasar de pocos hilos a muchos solo aumenta ese overhead. El recorrido es demasiado corto y casi todo el tiempo se va en crear la región paralela.

Con matrices grandes (a partir de 1000×1000) el cálculo ya sí que compensa, y el paralelo tarda menos que el secuencial. Con pocos hilos la mejora es clara. Con muchos hilos el cálculo baja un poco, el overhead crece y el tiempo total empieza a empeorar. En la matriz más grande la diferencia con el secuencial es mayor, y se ve más claro que usar más hilos no reduce el tiempo en la misma proporción.

Por tanto, la paralelización puede ser beneficiosa para matrices grandes y un número reducido de hilos, donde el ahorro de tiempo en el cálculo compensa los costes de la paralelización. En cambio, no nos beneficia utilizarla cuando el tamaño de la matriz es pequeño o utilizamos demasiados hilos, ya que el overhead de OpenMP supera el tiempo que ahorramos al repartir el trabajo.



<br><br>
## (3) Aproximación numérica de pi mediante la regla del trapecio

El ejercicio consiste en aproximar pi con la regla del trapecio sobre la integral de 0 a 1 de `4 / (1 + x^2)`:

```cpp
// Trapezoidal rule: pi = h * (0.5 * (f(a) + f(b)) + sum of the interior points)
double sum = 0.0;
for (int i = 1; i < trapezoidAmount; i++) {
    double x = a + i * h;
    sum += 4.0 / (1.0 + x * x);
}
double pi = h * (0.5 * (fa + fb) + sum);
```

`trapezoidAmount` es el número de trapecios. Si es más grande, cada trapecio es más estrecho y el resultado se acerca más a pi.

Comenzamos utilizando `#pragma omp parallel` y `#pragma omp for reduction(+:sumParallel)` para repartir las iteraciones del bucle entre los hilos y sumar los resultados. El cálculo final lo hacemos en un `#pragma omp master` para que solo un hilo lo ejecute. 

### Resultados
Variamos el número de trapecios y el número de hilos para medir el tiempo de cálculo del hilo más lento y el overhead de la región paralela frente a la solución secuencial.

| Trapecios | Hilos | Pi | Secuencial (s) | Paralelo (s) | Tiempo de cálculo (s) | Overhead región paralela (s) | Secuencial / paralelo |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 4 | 5 | 3.131176 | 0.000000 | 3.71e-4 | 7e-6 | 3.63e-4 | — |
| 100 | 5 | 3.141576 | 0.000000 | 4.26e-4 | 2.7e-5 | 3.98e-4 | — |
| 100 | 10 | 3.141576 | 0.000000 | 7.50e-4 | 6.8e-5 | 6.83e-4 | — |
| 10000 | 5 | 3.141593 | 2.8e-5 | 4.35e-4 | 2.8e-5 | 4.07e-4 | 0.06 |
| 10000 | 10 | 3.141593 | 2.8e-5 | 7.51e-4 | 6.1e-5 | 6.90e-4 | 0.04 |
| 1000000 | 5 | 3.141593 | 2.878e-3 | 1.352e-3 | 7.33e-4 | 6.19e-4 | 2.13 |
| 1000000 | 10 | 3.141593 | 3.047e-3 | 1.460e-3 | 6.09e-4 | 8.51e-4 | 2.09 |
| 100000000 | 5 | 3.141593 | 2.91478e-1 | 6.7104e-2 | 6.5774e-2 | 1.330e-3 | 4.34 |
| 100000000 | 50 | 3.141593 | 2.88323e-1 | 5.2121e-2 | 4.7965e-2 | 4.157e-3 | 5.53 |

### Conclusiones

El overhead de la región paralela crece al aumentar el número de hilos. El valor de pi calculado en paralelo coincide con el secuencial en todas las ejecuciones. Con pocos trapecios la aproximación es peor: con 4 sale `3.131176`, con 100 sale `3.141576`, y a partir de 10000 sale `3.141593`. Con 100 trapecios o menos, el tiempo secuencial se muestra como `0.000000`, así que no podemos obtener cuántas veces más rápido o más lento es el paralelo.

Con pocos trapecios el overhead de la región paralela supera el tiempo del cálculo. La función es demasiado corta y casi todo el tiempo se va en crear la región paralela, así que usar más hilos solo empeora el resultado.

A partir de un millón de trapecios el cálculo ya si compensa, y el paralelo tarda menos que el secuencial. Con muchos trapecios, usar más hilos sigue bajando el tiempo, pero no en la misma proporción, y el overhead sigue creciendo.

Por tanto, la paralelización es ineficaz cuando el número de trapecios es pequeño o utilizamos demasiados hilos para ese tamaño, ya que el overhead de OpenMP supera el tiempo que ahorramos al repartir el trabajo. Sin embargo, sí que es beneficiosa al utilizar muchos trapecios y pocos hilos, donde el ahorro de tiempo en el cálculo compensa los costes de la paralelización.



<br><br>
## (4) Paralelizar un algoritmo de ordenación secuencial (Bubble Sort)

El ejercicio consiste en ordenar un array con el algoritmo Bubble Sort, que compara elementos consecutivos e intercambia los que están en el orden incorrecto:

```cpp
for (int i = 0; i < arraySize - 1; i++) {
    swapped = false;

    for (int j = 0; j < arraySize - i - 1; j++) {
        if (array[j] > array[j + 1]) {
            swap(array[j], array[j + 1]);
            swapped = true;
        }
    }

    if (!swapped) break;
}
```

En cada vuelta, el bucle interior recorre el array y va dejando el valor más grande al final. Si en una vuelta no hacemos ningún intercambio, el array ya está ordenado y el algoritmo termina.

Empezamos utilizando `#pragma omp parallel` para crear la región paralela. El bucle exterior lo mantenemos igual. Al empezar cada vuelta, el reinicio de `parallelSwapped` lo hacemos en un `#pragma omp single` para que solo un hilo lo ejecute, y después utilizamos `#pragma omp for ordered reduction(||:parallelSwapped)` para repartir las iteraciones del bucle interior entre todos los hilos y combinar si alguno ha hecho un intercambio. Las comparaciones e intercambios los hacemos en un `#pragma omp ordered`, para que las ejecutemos en el mismo orden que en la versión secuencial, ya que cada iteración puede modificar elementos que usa la siguiente. Al terminar el `omp for` hay una barrera implícita, así que todos los hilos esperan ahí antes de empezar la siguiente vuelta.

### Resultados
Variamos el tamaño del array y el número de hilos para medir el tiempo de cálculo del hilo más lento y el overhead de la región paralela frente a la solución secuencial, y comprobamos si el array ordenado en paralelo coincide con el secuencial.

| Tamaño | Hilos | Secuencial (s) | Paralelo (s) | Tiempo de cálculo (s) | Overhead región paralela (s) | Secuencial / paralelo |
|---:|---:|---:|---:|---:|---:|---:|
| 20 | 2 | 5e-6 | 4.50e-4 | 1.45e-4 | 3.05e-4 | 0.01 |
| 20 | 4 | 5e-6 | 1.694e-3 | 4.01e-4 | 1.294e-3 | 0.003 |
| 50 | 2 | 2.9e-5 | 7.52e-4 | 3.94e-4 | 3.58e-4 | 0.04 |
| 50 | 4 | 3.1e-5 | 1.860e-3 | 8.38e-4 | 1.022e-3 | 0.02 |
| 200 | 2 | 5.35e-4 | 3.537e-3 | 3.126e-3 | 4.11e-4 | 0.15 |
| 200 | 4 | 4.64e-4 | 5.849e-3 | 4.720e-3 | 1.130e-3 | 0.08 |
| 1000 | 2 | 1.1787e-2 | 3.8305e-2 | 3.7874e-2 | 4.31e-4 | 0.31 |
| 1000 | 4 | 1.2095e-2 | 3.8444e-2 | 3.7631e-2 | 8.13e-4 | 0.31 |
| 200 | 50 | 4.65e-4 | 8.1949e-2 | 7.6836e-2 | 5.113e-3 | 0.006 |

### Conclusiones

El overhead de la región paralela crece al aumentar el número de hilos. El array ordenado en paralelo coincide con el secuencial en todas las ejecuciones.

En todos los casos el paralelo tarda más que el secuencial. Con arrays pequeños casi todo el tiempo se va en la región paralela y en las esperas del `ordered`. Con 20 elementos, pasar de 2 a 4 hilos empeora el tiempo paralelo. Con 200 elementos, 50 hilos tardan mucho más que 2 o 4.

Al aumentar el tamaño del array, el paralelo se acerca un poco al secuencial: con 20 elementos es unas 0.01 veces el secuencial, y con 1000 llega a 0.31. Aun así sigue siendo más lento. En 1000 elementos el cálculo ya ocupa casi todo el tiempo paralelo, y el overhead es pequeño, pero usar 4 hilos apenas cambia el resultado respecto a 2.

Esto ocurre porque el `#pragma omp ordered` obliga a hacer las comparaciones e intercambios en el mismo orden que en la versión secuencial. Los hilos se reparten las iteraciones del segundo bucle, pero luego esperan su turno para entrar en ese pragma, así que el trabajo útil sigue siendo casi en secuencial.
También realizamos pruebas colocando `#pragma omp for` al primer bucle en vez de al segundo, pero esa variante obtuvo un rendimiento todavía peor.

Por tanto, esta paralelización de Bubble Sort es desaconsejable. El `ordered` impide aprovechar de verdad los hilos, y usar más hilos aumenta las esperas y el overhead sin reducir el tiempo total.



<br><br>
## (5) Paralelizar un método numérico de resolución de sistemas de ecuaciones (Jacobi)

El ejercicio consiste en resolver un sistema de ecuaciones \(Ax = b\) con el método de Jacobi. En cada iteración calculamos un nuevo valor para cada incógnita usando solo los valores de la iteración anterior:

```cpp
for (int iteration = 0; iteration < 100; iteration++) {
    for (int row = 0; row < sampleSize; row++) {
        double sumWithoutDiagonal = 0.0;
        for (int column = 0; column < sampleSize; column++) {
            if (column != row) {
                sumWithoutDiagonal += coefficients[row][column] * solution[column];
            }
        }
        nextSolution[row] = (independentTerms[row] - sumWithoutDiagonal) / coefficients[row][row];
    }

    for (int row = 0; row < sampleSize; row++) {
        solution[row] = nextSolution[row];
    }
}
```

Generamos el sistema con una diagonal grande para que las iteraciones se acerquen a la solución. Hacemos 100 iteraciones.

Utilizamos `#pragma omp parallel` para crear la región paralela. El bucle de iteraciones lo mantenemos igual, porque cada vuelta depende de la anterior. Dentro de cada iteración, utilizamos `#pragma omp for` para repartir las filas entre los hilos: podemos calcular cada `nextSolution[row]` a la vez, ya que solo usa la solución de la iteración anterior. Después, otro `#pragma omp for` copia `nextSolution` a la solución. Al terminar cada `omp for` hay una barrera implícita, así que todos los hilos esperan antes de copiar y antes de empezar la siguiente iteración. 

### Resultados
Variamos el tamaño de la muestra y el número de hilos para medir el tiempo de cálculo del hilo más lento y el overhead de la región paralela frente a la solución secuencial.

| Tamaño | Hilos | Secuencial (s) | Paralelo (s) | Tiempo de cálculo (s) | Overhead región paralela (s) | Secuencial / paralelo |
|---:|---:|---:|---:|---:|---:|---:|
| 10 | 2 | 2.55e-4 | 9.28e-4 | 4.19e-4 | 5.09e-4 | 0.27 |
| 10 | 15 | 2.89e-4 | 4.491e-3 | 2.520e-3 | 1.971e-3 | 0.06 |
| 100 | 4 | 1.8014e-2 | 6.548e-3 | 5.370e-3 | 1.178e-3 | 2.75 |
| 100 | 15 | 1.7800e-2 | 7.476e-3 | 4.983e-3 | 2.494e-3 | 2.38 |
| 2000 | 4 | 3.497364 | 9.56173e-1 | 9.43165e-1 | 1.3008e-2 | 3.66 |
| 2000 | 16 | 3.447107 | 4.84671e-1 | 4.69331e-1 | 1.5340e-2 | 7.11 |

### Conclusiones

En base a los resultados, el overhead de la región paralela crece al aumentar el número de hilos. La solución calculada en paralelo coincide con la secuencial en todas las ejecuciones.

Con un tamaño de muestra pequeño el paralelo tarda más que el secuencial. Con 10 ecuaciones, pasar de 2 a 15 hilos empeora mucho el tiempo paralelo: de `9.28e-4` a `4.491e-3`. El sistema es demasiado pequeño y casi todo el tiempo se va en crear la región paralela y en las barreras de cada iteración, así que usar más hilos solo empeora el resultado.

A partir de 100 ecuaciones el cálculo ya compensa, y el paralelo tarda menos que el secuencial. Con 100 y 4 hilos el paralelo es 2.75 veces el secuencial. Con 15 hilos el overhead sube y el tiempo paralelo empeora un poco respecto a 4 hilos. En 2000 ecuaciones la diferencia es mayor: con 4 hilos el paralelo es 3.66 veces el secuencial, y con 16 hilos llega a 7.11. El overhead sigue creciendo, pero el cálculo baja lo suficiente como para que usar más hilos todavía mejore el tiempo total.

Por tanto, la paralelización merece la pena al utilizar sistemas grandes, donde el ahorro de tiempo en el cálculo compensa los costes de la paralelización. En cambio, cuando el tamaño de la muestra es pequeño o utilizamos demasiados hilos para ese tamaño, no compensa, ya que el overhead de OpenMP supera el tiempo que ahorramos al repartir el trabajo.



<br><br>
## (6) Autómata Celular: Game of Life

El ejercicio consiste en programar un autómata celular: un conjunto de elementos que evoluciona de forma iterativa de acuerdo a un determinado tipo de reglas. Hemos elegido el juego de la vida.

Cada celda de la rejilla puede estar viva o muerta. En cada generación, el estado de cada celda depende de sus ocho vecinas:

- Una celda viva con menos de 2 vecinas vivas muere por soledad.
- Una celda viva con 2 o 3 vecinas vivas sigue viva.
- Una celda viva con más de 3 vecinas vivas muere por superpoblación.
- Una celda muerta con exactamente 3 vecinas vivas nace.

El programa termina cuando no queda ninguna celda viva o cuando la rejilla deja de cambiar.

### Proceso

Generamos una rejilla de X × Y medidas, con un 20 % de celdas vivas al azar. Hacemos una copia de la rejilla para evitar sobreescribir datos sobre el grid final.

Hemos usado OpenMP para paralelizar algunas funcionalidades. En el bucle principal utilizamos `#pragma omp parallel` y `#pragma omp for collapse(2)` para repartir entre los hilos la comprobación de la situación de cada celda. Como las celdas consultan una copia de la rejilla, el cálculo no necesita hacerse en un orden concreto, y por eso se puede repartir bien entre los hilos.
El recuento de celdas vivas también lo hacemos en paralelo, con `#pragma omp for collapse(2) reduction(+:aliveCells)`. Al terminar cada `omp for` hay una barrera implícita, así que todos los hilos esperan antes de mostrar la rejilla y antes de empezar la siguiente generación. 

### Resultados

Medimos el tiempo de actualizar las celdas en la primera generación, con distintos tamaños de rejilla y número de hilos.

| Tamaño | Hilos | Primera generación (s) |
|---:|---:|---:|
| 20 × 50 | 2 | 0.0040 |
| 20 × 50 | 4 | 0.0025 |
| 20 × 50 | 8 | 0.0037 |
| 100 × 100 | 2 | 0.3369 |
| 100 × 100 | 8 | 0.1903 |
| 200 × 200 | 2 | 4.3465 |
| 200 × 200 | 4 | 2.7302 |
| 200 × 200 | 8 | 2.2259 |

Las celdas vivas aparecen como `X` y las muertas como un espacio. Debajo se indica cuántas celdas siguen vivas en cada generación.

![Game of Life](Results/GameOfLife_Cpp.gif)

Al principio la rejilla está bastante llena, con al rededor de 177 celdas vivas. En las primeras generaciones muchas mueren por soledad o por superpoblación, y el número de celdas vivas baja. Después quedan grupos más pequeños: algunos se quedan quietos, otros oscilan y otros se desplazan por la rejilla. La simulación termina cuando el sistema deja de cambiar o cuando no quedan celdas vivas en pantalla.

### Conclusiones

Aunque partimos de una rejilla aleatoria, debido a las reglas definidas vemos siempre aparecer patrones reconocibles a lo largo de las distintas generaciones: bloques quietos, figuras que se desplazan y otras que oscilan.

La paralelización encaja bien en este problema ya que hay varios bucles dobles que recorren la rejilla en distintas 
ocasiones. En nuestro caso, OpenMP nos permite repartir el trabajo de cada generación entre varios hilos, tanto al 
actualizar las celdas como al contar las que siguen vivas.

La paralelización compensa al calcular las celdas de una rejilla grande. En 20 × 50 una generación dura milésimas de segundo, y pasar de 4 a 8 hilos apenas cambia el tiempo, mientras que en 200 × 200, con 2 hilos tarda más de 4 segundos y con 8 baja a poco más de 2.

En la partida que mostramos en el video la paralelización no compensa. La rejilla es pequeña y cada vuelta espera 300 ms, así que casi todo el tiempo se va en la pausa y en el dibujado, y cambiar el número de hilos apenas modifica la duración de la partida.


<br><br>
## ------- Conclusiones Finales -------

La paralelización es un recurso interesante en ciertos casos, pero no siempre compensa su uso. En sistemas pequeños, en general, casi nunca merece la pena: el trabajo es tan corto que el overhead de OpenMP supera el tiempo que se ahorra al repartirlo, y usar más hilos empeora el resultado.

En sistemas grandes, en cambio, sí puede ayudar. Cuando el cálculo se puede repartir de verdad entre los hilos y el número de hilos es adecuado al tamaño del problema, el ahorro en el cálculo compensa esos costes, baja el tiempo de ejecución y aprovecha mejor los recursos, aunque si se usan demasiados hilos para el trabajo que hay, el overhead vuelve a crecer y esa mejora se pierde.


<br>
<hr>

- Autora: Lucía Fernández Tamargo
- Asignatura: Programación Avanzada C++
- Curso 2026/27 — Máster en Computación Gráfica, RV y Simulación