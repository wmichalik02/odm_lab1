#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <array>
#include <iomanip>
#include <fstream>

constexpr int N = 2000;

std::array<std::array<int, N>, N> matrix_A{};
std::array<std::array<int, N>, N> matrix_B{};
std::array<std::array<int, N>, N> matrix_C{};

void fillMatrix(std::array<std::array<int, N>, N>& matrix, int value) {
    for(auto& row : matrix) {
        row.fill(value);
    }
    return;
}

int main() {

fillMatrix(matrix_A, 1);
fillMatrix(matrix_B, 1);
fillMatrix(matrix_C, 0);

//MNOZENIE

const auto start{std::chrono::steady_clock::now()};

for(int i = 0; i < N; i++) {
    for(int j = 0; j < N; j++) {
        for(int k = 0; k < N; k++) {
            matrix_C[i][j] += matrix_A[i][k] * matrix_B[k][j];
        }
    }
}
const auto end{std::chrono::steady_clock::now()};
const std::chrono::duration<double> time_seconds{end - start};

std::ofstream file("zad1.txt", std::ios::out | std::ios::app);
if (file.is_open()) {
    file << "Zadanie 1." << '\n';
    file << "Sekwencyjnie: " << '\n';
    file << "Macierz: " << N << " x " << N << '\n';
    file << std::fixed << std::setprecision(15) << "Czas w sekundach: " << time_seconds.count() << '\n';
    file << std::endl;
}
file.close();

}

