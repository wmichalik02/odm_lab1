#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <array>
#include <vector>
#include <iomanip>
#include <fstream>

constexpr int N = 2000;
std::array<int, 3> threads_number{1, 4, 8};

std::size_t alignment = 64;
std::size_t size_in_bytes = static_cast<std::size_t>(N) * N * sizeof(int);

int* matrix_A;
int* matrix_B;
int* matrix_C;

void fillMatrix(int* matrix, int value) {
    for(int i = 0; i < N * N; i++) {
        matrix[i] = value;
    }
    return;
}

void multiplyMatrix(int begin, int end) {
    for(int i = begin; i < end; i++) {
        for(int j = 0; j < N; j++) {
            matrix_C[i * N + j] = 0;
            for(int k = 0; k < N; k++) {
                matrix_C[i * N + j] += matrix_A[i * N + k] * matrix_B[k * N + j];
            }
        }
    }
}

int main() {

if (size_in_bytes % alignment != 0) {
    size_in_bytes += alignment - (size_in_bytes % alignment);
}

matrix_A = static_cast<int*>(aligned_alloc(alignment, size_in_bytes));
matrix_B = static_cast<int*>(aligned_alloc(alignment, size_in_bytes));
matrix_C = static_cast<int*>(aligned_alloc(alignment, size_in_bytes));

if (!matrix_A || !matrix_B || !matrix_C) {
    std::cerr << "Blad alokacji pamieci przez aligned_alloc\n";
    free(matrix_A);
    free(matrix_B);
    free(matrix_C);
    return 1;
}

fillMatrix(matrix_A, 1);
fillMatrix(matrix_B, 1);

//MNOZENIE

std::ofstream file("zad2.txt", std::ios::out | std::ios::app);
    if (file.is_open()) {
        file << "Wariant: aligned_alloc\n";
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

    std::ofstream file("zad2.txt", std::ios::out | std::ios::app);
    if (file.is_open()) {
        file << "Liczba watkow: " << threads_number[i] << '\n';
        file << std::fixed << std::setprecision(15) << "Czas w sekundach: " << time_seconds.count() << '\n';
        file << std::endl;
    }
    file.close();
}

free(matrix_A);
free(matrix_B);
free(matrix_C);

}