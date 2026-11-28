/*
 * Задача 1. Вычисление числа pi методом Монте-Карло (OpenMP).
 *
 * Случайно выбираем точку в квадрате [-1, 1] x [-1, 1] (сторона 2) и
 * проверяем, попала ли она во вписанную единичную окружность.
 * Доля попаданий стремится к pi/4, поэтому pi ~= 4 * hits / N.
 *
 * Сборка:  gcc -O2 -fopenmp task1_pi.c -o task1_pi
 * Запуск:  ./task1_pi N [threads]
 *          если threads не задан, берётся OMP_NUM_THREADS.
 * Вывод (одна строка): N threads pi error time_sec
 */
#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s N [threads]\n", argv[0]);
        return 1;
    }
    long long n = atoll(argv[1]);
    if (argc >= 3) omp_set_num_threads(atoi(argv[2]));

    long long hits = 0;
    int threads = 1;

    double t0 = omp_get_wtime();
    #pragma omp parallel reduction(+ : hits)
    {
        #pragma omp single
        threads = omp_get_num_threads();

        /* У каждого потока своё состояние генератора: общий rand()
           не потокобезопасен и не даёт ускорения. */
        unsigned int seed = 12345u + 7919u * (unsigned int)omp_get_thread_num();

        #pragma omp for schedule(static)
        for (long long i = 0; i < n; i++) {
            double x = 2.0 * rand_r(&seed) / RAND_MAX - 1.0;
            double y = 2.0 * rand_r(&seed) / RAND_MAX - 1.0;
            if (x * x + y * y <= 1.0) hits++;
        }
    }
    double t1 = omp_get_wtime();

    double pi = 4.0 * (double)hits / (double)n;
    printf("%lld %d %.10f %.3e %.6f\n", n, threads, pi, fabs(pi - M_PI), t1 - t0);
    return 0;
}
