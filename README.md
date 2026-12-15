# Práctica OpenMP

## Paralelizar usando OpenMP

El ejercicio consiste en paralelizar el siguiente bucle utilizando OpenMP:

```cpp
for (int i = 1; i < N; i++) {
    x[i] = y[i-1] * 2;
    y[i] = y[i] + i;
}
```

Para ello, hacemos uso de `#pragma omp parallel` y `#pragma omp for nowait`, que permiten crear una región paralela y distribuir las iteraciones del bucle entre los hilos generados.

## Medir el overhead añadido por los constructores de OpenMP

Hemos realizado diferentes ejecuciones variando el tamaño del vector (`N`) y el número de hilos (`T`) para medir los costes:

Hemos medido el overhead asociado a la creación y destrucción de una región paralela en función del número de hilos generados, el coste de una barrera de sincronización en función del número de hilos que se sincronizan, y el tiempo asociado a entrar y salir de una sección crítica.

## Resultados

Los tiempos obtenidos en las distintas ejecuciones se muestran en la siguiente tabla (Los valores están expresados en segundos): 

| N | Hilos | Secuencial (s) | Paralelo (s) | Overhead región paralela (s) | Barrera (s) | Sección crítica (s) |
|---:|---:|---:|---:|---:|---:|---:|
| 10 | 10 | 9.00e-7 | 6.757e-4 | 6.605e-4 | 3.10e-6 | 5.00e-6 |
| 1000 | 10 | 1.48e-5 | 7.253e-4 | 7.056e-4 | 2.80e-6 | 5.10e-6 |
| 10 | 100 | 6.00e-7 | 5.5743e-3 | 5.4512e-3 | 8.95e-5 | 2.77e-5 |
| 1000 | 100 | 1.55e-5 | 8.681e-3 | 8.5265e-3 | 9.74e-5 | 4.88e-5 |
| 50000 | 100 | 7.362e-4 | 9.6044e-3 | 9.3881e-3 | 1.719e-4 | 2.36e-5 |
| 50000 | 1000 | 8.726e-4 | 2.42958e-1 | 2.40514e-1 | 1.97e-3 | 4.565e-4 |
| 1000000 | 10 | 1.56846e-2 | 3.9561e-3 | 1.214e-4 | 7.494e-4 | 6.00e-6 |
| 1000000 | 100 | 1.5418e-2 | 1.42427e-2 | 1.04259e-2 | 3.4559e-3 | 4.71e-5 |

## Conclusiones

En base a los resultados, observamos que el overhead añadido por los constructores de OpenMP aumenta al incrementar el número de hilos.

Tanto el coste de creación y destrucción de la región paralela como el de la barrera de sincronización y la sección crítica aumentan considerablemente cuanto mayor es el número de hilos utilizado.

Por tanto, la paralelización resulta contraproducente cuando el tamaño del vector es pequeño o se utilizan demasiados hilos, ya que el overhead de OpenMP supera el tiempo que se ahorra al repartir el trabajo. En cambio, puede resultar beneficiosa con vectores grandes y un número adecuado de hilos, donde el ahorro de tiempo en el cálculo compensa los costes de paralelización y sincronización.