#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <fstream>
#include "FileSize.hpp"

static bool almostEqual(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

// Создание тестового файла заданного размера
static void createTestFile(const std::string& path, uint64_t sizeBytes) {
    std::ofstream f(path, std::ios::binary);
    f.seekp(sizeBytes - 1);
    f.put('\0');
    f.close();
}

void test_basic() {
    createTestFile("test_1000.bin", 1000);
    FileSize fs("test_1000.bin");
    assert(fs.getSize() == 1000 && "size of file -> 1000");

    std::string formatted = FileSize::formatSize(1000, 2);
    assert(formatted == "1000 B" && "formatSize(1000) -> '1000 B'");

    std::string formatted2 = FileSize::formatSize(2048, 2);
    assert(formatted2 == "2.00 KB" && "formatSize(2048) -> '2.00 KB'");

    std::cout << "[PASS] Basic tests completed\n";
}

void test_boundary() {
    // Граничное значение: ровно 1024 байта = 1 KB
    std::string formatted = FileSize::formatSize(1024, 2);
    assert(formatted == "1.00 KB" && "formatSize(1024) -> '1.00 KB'");
    // Граничное значение: 1023 байта = 1023 B
    std::string formatted2 = FileSize::formatSize(1023, 2);
    assert(formatted2 == "1023 B" && "formatSize(1023) -> '1023 B'");

    // Граничное значение: 0 байт
    std::string formatted3 = FileSize::formatSize(0, 2);
    assert(formatted3 == "0 B" && "formatSize(0) -> '0 B'");

    std::cout << "[PASS] Boundary tests completed\n";
}

void test_errors() {
    // Пустой путь должен выбрасывать исключение
    bool t1 = false;
    try {
        FileSize fs("");
    }
    catch (const std::invalid_argument&) {
        t1 = true;
    }
    assert(t1 && "empty path must throw invalid_argument");

    // Несуществующий файл
    bool t2 = false;
    try {
        FileSize fs("nonexistent_file_xyz.bin");
    }
    catch (const std::runtime_error&) {
        t2 = true;
    }
    assert(t2 && "nonexistent file must throw runtime_error");

    // Отрицательная точность
    bool t3 = false;
    try {
        FileSize::formatSize(1000, -1);
    }
    catch (const std::invalid_argument&) {
        t3 = true;
    }
    assert(t3 && "negative precision must throw invalid_argument");

    std::cout << "[PASS] Error handling tests completed\n";
}

int main(int argc, char* argv[]) {
    std::string mode = (argc > 1) ? argv[1] : "all";
    if (mode == "basic" || mode == "all") test_basic();
    if (mode == "boundary" || mode == "all") test_boundary();
    if (mode == "errors" || mode == "all") test_errors();
    return 0;
}

