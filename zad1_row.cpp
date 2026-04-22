#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <array>
#include <vector>
#include <iomanip>
#include <fstream>

constexpr int N = 2000;
std::array<int, 5> threads_number{1, 2, 4, 8, 16};

std::array<std::array<int, N>, N> matrix_A{};
std::array<std::array<int, N>, N> matrix_B{};
std::array<std::array<int, N>, N> matrix_C{};

void fillMatrix(std::array<std::array<int, N>, N>& matrix, int value) {
    for(auto& row : matrix) {
        row.fill(value);
    }
    return;
}

void multiplyMatrix(int begin, int end) {
    for(int i = begin; i < end; i++) {
        for(int j = 0; j < N; j++) {
            matrix_C[i][j] = 0;
            for(int k = 0; k < N; k++) {
                matrix_C[i][j] += matrix_A[i][k] * matrix_B[k][j];
            }
        }
    }
}

int main() {

fillMatrix(matrix_A, 1);
fillMatrix(matrix_B, 1);

//MNOZENIE

std::ofstream file("zad1.txt", std::ios::out | std::ios::app);
if (file.is_open()) {
        file << "Zadanie 1." << '\n';
        file << "g++" << '\n'; 
        file << std::endl;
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

    std::ofstream file("zad1.txt", std::ios::out | std::ios::app);
    if (file.is_open()) {
        file << "Rownolegle" << '\n';
        file << "Macierz " << N << " x " << N << '\n';
        file << "Liczba watkow: " << threads_number[i] << '\n';
        file << std::fixed << std::setprecision(15) << "Czas w sekundach: " << time_seconds.count() << '\n';
        file << std::endl;
    }
    file.close();
    
}

}

