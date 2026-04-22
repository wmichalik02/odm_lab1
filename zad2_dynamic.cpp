#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <array>
#include <vector>
#include <iomanip>
#include <fstream>

constexpr int N = 1000;
std::array<int, 3> threads_number{1, 4, 8};

double** matrix_A;
double** matrix_B;
double** matrix_C;

double** allocateMatrix() {
    double** matrix = new double*[N];
    for (int i = 0; i < N; i++) {
        matrix[i] = new double[N];
    }
    return matrix;
}

void freeMatrix(double** matrix) {
    for (int i = 0; i < N; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

void fillMatrix(double** matrix, double value) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = value;
        }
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

matrix_A = allocateMatrix();
matrix_B = allocateMatrix();
matrix_C = allocateMatrix();

fillMatrix(matrix_A, 1);
fillMatrix(matrix_B, 1);

//MNOZENIE

std::ofstream file("zad2.txt", std::ios::out | std::ios::app);
    if (file.is_open()) {
        file << "Wariant: dynamiczna\n";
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

freeMatrix(matrix_A);
freeMatrix(matrix_B);
freeMatrix(matrix_C);

}