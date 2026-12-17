#include "FileSize.hpp"
#include <filesystem>
#include <sstream>
#include <iomanip>

namespace fs = std::filesystem;

FileSize::FileSize(const std::string& path) : path_(path) {
    // ИСПРАВЛЕНО (Дефект 3): проверка на пустой путь
    if (path_.empty()) {
        throw std::invalid_argument("FileSize: path must not be empty");
    }
    if (!fs::exists(path)) {
        throw std::runtime_error("FileSize: file does not exist");
    }
    size_ = fs::file_size(path);
}

uint64_t FileSize::getSize() const {
    return size_;
}

std::string FileSize::formatSize(uint64_t size, int precision) {
    if (precision < 0) {
        throw std::invalid_argument("FileSize::formatSize: precision must be >= 0");
    }

    // ИСПРАВЛЕНО (Дефект 2): обработка нулевого размера
    if (size == 0) {
        return "0 B";
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision);

    if (size < 1024) {
        oss << size << " B";
    }
    else if (size < 1024ULL * 1024) {
        // ИСПРАВЛЕНО (Дефект 1): делитель 1024 вместо 1000
        oss << static_cast<double>(size) / 1024.0 << " KB";
    }
    else if (size < 1024ULL * 1024 * 1024) {
        oss << static_cast<double>(size) / (1024.0 * 1024.0) << " MB";
    }
    else {
        oss << static_cast<double>(size) / (1024.0 * 1024.0 * 1024.0) << " GB";
    }

    return oss.str();
}

std::string FileSize::getPath() const {
    return path_;
}
