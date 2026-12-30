// Integra 4/(1+x^2) entre 0 y 1 para obtener pi, sumando los aportes
// de cada hilo con reduction, critical y ordered.

#include <iostream>
#include <omp.h>
#include <cmath>

using namespace std;

double f(double x) {
    return 4.0 / (1.0 + x * x);
}

int main() {
    int numSteps = 100000000; // Número de intervalos (a mayor número, mayor precisión)
    double dx = 1.0 / numSteps;
    double pi_sequential = 0.0;

    // Medir tiempo secuencial
    double t0 = omp_get_wtime();
    for (int i = 0; i < numSteps; i++) {
        double x = (i + 0.5) * dx;
        pi_sequential += f(x) * dx;
    }
    double t1 = omp_get_wtime();
    double tiempoSecuencial = t1 - t0;
    cout << "Resultado secuencial: pi = " << pi_sequential << ", tiempo: "
         << tiempoSecuencial << " segundos" << endl;

    int max_hilos = omp_get_max_threads();
    // Evaluar diferentes esquemas de OpenMP
    for (int numThreads = 2; numThreads <= max_hilos; numThreads += 2) {
        omp_set_num_threads(numThreads);

        // Esquema con reduction
        double pi_reduction = 0.0;
        t0 = omp_get_wtime();
        #pragma omp parallel for reduction(+:pi_reduction)
        for (int i = 0; i < numSteps; i++) {
            double x = (i + 0.5) * dx;
            pi_reduction += f(x) * dx;
        }
        t1 = omp_get_wtime();
        double tiempoReduction = t1 - t0;
        double speedupReduction = tiempoSecuencial / tiempoReduction;
        double eficienciaR = speedupReduction / numThreads;
        cout << "Hilos: " << numThreads << ", Reduction: pi = " << pi_reduction << ", tiempo: " << tiempoReduction
             << " segundos, Speedup: " << speedupReduction << ", eficiencia " << eficienciaR << endl;

        // Esquema con critical
        double pi_critical = 0.0;
        t0 = omp_get_wtime();
        #pragma omp parallel
        {
            double sumLocal = 0.0;
            #pragma omp for
            for (int i = 0; i < numSteps; i++) {
                double x = (i + 0.5) * dx;
                sumLocal += f(x) * dx;
            }
            #pragma omp critical
            {
                pi_critical += sumLocal;
            }
        }
        t1 = omp_get_wtime();
        double tiempoCritical = t1 - t0;
        double speedupCritical = tiempoSecuencial / tiempoCritical;
        double eficienciaC = speedupCritical / numThreads;
        cout << "Hilos: " << numThreads << ", Critical: pi = " << pi_critical << ", tiempo: " << tiempoCritical
             << " segundos, Speedup: " << speedupCritical << ", eficiencia " << eficienciaC << endl;

        // Esquema con ordered: cada hilo calcula su término y los suma en el orden del bucle
        double pi_ordered = 0.0;
        t0 = omp_get_wtime();
        #pragma omp parallel for ordered
        for (int i = 0; i < numSteps; i++) {
            double x = (i + 0.5) * dx;
            double contribucion = f(x) * dx;
            #pragma omp ordered
            pi_ordered += contribucion;
        }
        t1 = omp_get_wtime();
        double tiempoOrdered = t1 - t0;
        double speedupOrdered = tiempoSecuencial / tiempoOrdered;
        double eficienciaO = speedupOrdered / numThreads;
        cout << "Hilos: " << numThreads << ", Ordered: pi = " << pi_ordered << ", tiempo: " << tiempoOrdered
             << " segundos, Speedup: " << speedupOrdered << ", eficiencia " << eficienciaO << endl;
    }

    return 0;
}
