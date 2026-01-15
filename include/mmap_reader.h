#pragma once

#include <cstddef>
#include <expected>
#include <string>
#include <string_view>

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

namespace itch {

enum class MmapError {
    FileNotFound,
    StatFailed,
    MmapFailed,
    EmptyFile
};

class MmapReader {
public:
    MmapReader() = default;
    ~MmapReader() { close(); }

    MmapReader(const MmapReader&) = delete;
    MmapReader& operator=(const MmapReader&) = delete;

    MmapReader(MmapReader&& other) noexcept
        : data_(other.data_), size_(other.size_), fd_(other.fd_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.fd_ = -1;
    }

    MmapReader& operator=(MmapReader&& other) noexcept {
        if (this != &other) {
            close();
            data_ = other.data_;
            size_ = other.size_;
            fd_ = other.fd_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.fd_ = -1;
        }
        return *this;
    }

    static std::expected<MmapReader, MmapError> open(std::string_view path) {
        std::string path_str(path);
        int fd = ::open(path_str.c_str(), O_RDONLY);
        if (fd < 0) {
            return std::unexpected(MmapError::FileNotFound);
        }

        struct stat st;
        if (fstat(fd, &st) < 0) {
            ::close(fd);
            return std::unexpected(MmapError::StatFailed);
        }

        if (st.st_size == 0) {
            ::close(fd);
            return std::unexpected(MmapError::EmptyFile);
        }

        void* mapped = mmap(nullptr, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
        if (mapped == MAP_FAILED) {
            ::close(fd);
            return std::unexpected(MmapError::MmapFailed);
        }

        MmapReader reader;
        reader.data_ = static_cast<const char*>(mapped);
        reader.size_ = static_cast<std::size_t>(st.st_size);
        reader.fd_ = fd;
        return reader;
    }

    void close() {
        if (data_ != nullptr) {
            munmap(const_cast<char*>(data_), size_);
            data_ = nullptr;
        }
        if (fd_ >= 0) {
            ::close(fd_);
            fd_ = -1;
        }
        size_ = 0;
    }

    [[nodiscard]] const char* data() const { return data_; }
    [[nodiscard]] std::size_t size() const { return size_; }
    [[nodiscard]] bool is_open() const { return data_ != nullptr; }

    [[nodiscard]] const char* begin() const { return data_; }
    [[nodiscard]] const char* end() const { return data_ + size_; }

private:
    const char* data_ = nullptr;
    std::size_t size_ = 0;
    int fd_ = -1;
};

}
