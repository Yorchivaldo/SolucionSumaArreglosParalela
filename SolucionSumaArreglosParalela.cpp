// SolucionSumaArreglosParalela.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <omp.h>

    int main() {
        const int n = 1000;
        std::vector<int> A(n), B(n), C_seq(n), C_par(n);
        
        int opcion;
        std::cout << "Como deseas llenar los arreglos?\n";
        std::cout << "1) Numeros aleatorios\n";
        std::cout << "2) Ingresar valores manualmente\n";
        std::cout << "Seleccione una opcion (1 o 2): ";
        std::cin >> opcion;

        if (opcion == 1) {
            // ALEATORIOS
            std::mt19937 rng(1000000);
            std::uniform_int_distribution<int> dist(0, 100);

            for (int i = 0; i < n; i++) {
                A[i] = dist(rng);
                B[i] = dist(rng);
            }
        }
        else if (opcion == 2) {
            // MANUAL
            std::cout << "\nIngrese los valores del arreglo A:\n";
            for (int i = 0; i < n; i++) {
                std::cout << "A[" << i << "]: ";
                std::cin >> A[i];
            }

            std::cout << "\nIngrese los valores del arreglo B:\n";
            for (int i = 0; i < n; i++) {
                std::cout << "B[" << i << "]: ";
                std::cin >> B[i];
            }
        }
        else {
            std::cout << "Opcion invalida.\n";
            return 0;
        }

        // SECUENCIAL
        auto t1 = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < n; i++) {
            C_seq[i] = A[i] + B[i];
        }
        auto t2 = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> seq_ms = t2 - t1;

        // OPEN MP
        auto t3 = std::chrono::high_resolution_clock::now();

        #pragma omp parallel for
        for (int i = 0; i < n; i++) {
            C_par[i] = A[i] + B[i];
        }

        auto t4 = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> par_ms = t4 - t3;

        // VALIDACION
        bool ok = true;
        for (int i = 0; i < n; i++) {
            if (C_seq[i] != C_par[i]) {
                ok = false;
                std::cout << "Error en i=" << i
                    << " seq=" << C_seq[i]
                    << " par=" << C_par[i] << "\n";
                break;
            }
        }

        // COMPROBACIÓN
        int mostrar;
        std::cout << "\nCuantos elementos desea mostrar para validación? (1 a " << n << "): ";
        std::cin >> mostrar;

        // Validar rango
        if (mostrar < 1) mostrar = 1;
        if (mostrar > n) mostrar = n;

        std::cout << "\nMostrando los primeros " << mostrar << " elementos:\n";
        std::cout << " i   A   B   C\n";
        for (int i = 0; i < mostrar; i++) {
            std::cout << " " << i << "  " << A[i] << "  " << B[i] << "  " << C_par[i] << "\n";
        }

        // RESUMEN
        int max_threads = omp_get_max_threads();
        std::cout << "\nMax threads disponibles (OpenMP): " << max_threads << "\n";

        std::cout << "Tiempo secuencial (ms): " << seq_ms.count() << "\n";
        std::cout << "Tiempo paralelo   (ms): " << par_ms.count() << "\n";

        std::cout << "Validacion: " << (ok ? "OK" : "ERROR") << "\n";

        return 0;
    }


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
