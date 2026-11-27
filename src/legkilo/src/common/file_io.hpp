// SPDX-License-Identifier: MIT
// @file file_io.hpp
// @brief File I/O operations
// @author Ou Guangjun
// @created 2026-01-31
// @maintainer ouguangjun98@gmail.com

#ifndef LEG_KILO_FILE_IO_HPP
#define LEG_KILO_FILE_IO_HPP

#include <stdexcept>
#include <string>

#include <boost/filesystem.hpp>
#include <boost/system/error_code.hpp>

namespace legkilo {
namespace file_io {

inline bool ensureDirectory(const std::string& dir_path) {
    namespace fs = boost::filesystem;
    boost::system::error_code ec;
    fs::path p(dir_path);
    fs::file_status st = fs::status(p, ec);
    if (!ec && fs::exists(st)) {
        if (fs::is_directory(st)) return false;  // already exists
        throw std::runtime_error("Path exists but is not a directory: " + dir_path);
    }
    ec.clear();
    bool created = fs::create_directories(p, ec);
    if (ec) { throw std::runtime_error("Failed to create directory: " + dir_path + ", error: " + ec.message()); }
    return created;
}

// Run artifacts are never overwritten or cleared. Creation is atomic for the
// last path component; an existing directory (even empty) is an error.
inline void createNewDirectory(const std::string& dir_path) {
    namespace fs = boost::filesystem;
    const fs::path p(dir_path);
    if (p.empty() || p.filename().empty() || p.filename() == "." || p.filename() == "..")
        throw std::runtime_error("Invalid new directory: " + dir_path);
    if (!p.parent_path().empty()) ensureDirectory(p.parent_path().string());
    boost::system::error_code ec;
    const bool made = fs::create_directory(p, ec);
    if (ec || !made)
        throw std::runtime_error("Output directory already exists or cannot be created: " + dir_path);
}

}  // namespace file_io
}  // namespace legkilo

#endif  // LEG_KILO_FILE_IO_HPP
