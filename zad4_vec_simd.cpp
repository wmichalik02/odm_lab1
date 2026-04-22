#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <array>
#include <vector>
#include <iomanip>
#include <fstream>

using T = double;

constexpr int N = 2000;
std::array<int, 3> threads_number{1, 4, 8};

T* matrix_A = new T[N * N];
T* matrix_B = new T[N * N];
T* matrix_C = new T[N * N];

void fillMatrix(T* matrix, T value) {
    for (int i = 0; i < N * N; i++) {
        matrix[i] = value;
    }
    return;
}

void multiplyMatrix(int begin, int end) {
    for (int i = begin; i < end; i++) {
        for (int j = 0; j < N; j++) {
            matrix_C[i * N + j] = 0.0;
        }

        for (int k = 0; k < N; k++) {
            T a = matrix_A[i * N + k];
            #pragma omp simd
            for (int j = 0; j < N; j++) {
                matrix_C[i * N + j] += a * matrix_B[k * N + j];
            }
        }
    }
}

int main() {

    fillMatrix(matrix_A, 1.0);
    fillMatrix(matrix_B, 1.0);

    std::ofstream file("zad4.txt", std::ios::out | std::ios::app);
    if (file.is_open()) {
        file << "Wariant: z pragma omp simd\n";
        file << "Macierz " << N << " x " << N << '\n';
    }
    file.close();

    for (int i = 0; i < threads_number.size(); i++) {
        std::vector<std::thread> working_threads;
        working_threads.reserve(threads_number[i]);

        int rows_per_thread = N / threads_number[i];

        const auto start{std::chrono::steady_clock::now()};

        for (int t = 0; t < threads_number[i]; t++) {
            int start = t * rows_per_thread;
            int end = (t == threads_number[i] - 1) ? N : start + rows_per_thread;

            working_threads.emplace_back(multiplyMatrix, start, end);
        }

        for (auto& t : working_threads) {
            t.join();
        }

        const auto end{std::chrono::steady_clock::now()};
        const std::chrono::duration<double> time_seconds{end - start};

        std::ofstream file("zad4.txt", std::ios::out | std::ios::app);
        if (file.is_open()) {
            file << "Liczba watkow: " << threads_number[i] << '\n';
            file << std::fixed << std::setprecision(15)
                 << "Czas w sekundach: " << time_seconds.count() << '\n';
            file << std::endl;
        }
        file.close();
    }

    delete[] matrix_A;
    delete[] matrix_B;
    delete[] matrix_C;

    return 0;
}