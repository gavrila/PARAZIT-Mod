#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>

namespace parazit {

// Former per-line rotation semantics: after the current file exceeds the
// threshold, rotate before writing the next complete JSON line. A worker
// batch can reuse the open stream, but must never split or reorder records.
inline bool WriteRotatingEventLog(const std::string& filename,
                                  const std::string& payload,
                                  std::uintmax_t limit = 4 * 1024 * 1024) {
    namespace fs = std::filesystem;
    const fs::path path(filename);
    const fs::path rotated(filename + ".1");
    std::error_code error;
    auto size = fs::file_size(path, error);
    if (error) size = 0;
    std::ofstream out;
    bool rotationFailed = false;
    std::size_t offset = 0;
    while (offset < payload.size()) {
        if (size > limit && !rotationFailed) {
            if (out.is_open()) {
                out.close();
                if (!out) return false;
            }
            fs::remove(rotated, error);
            if (!error) fs::rename(path, rotated, error);
            if (error) {
                // Preserve pending events even when rotation is unavailable.
                // Report the error after attempting to append the batch.
                rotationFailed = true;
            } else {
                size = 0;
            }
        }
        if (!out.is_open()) {
            out.open(path, std::ios::binary | std::ios::app);
            if (!out) return false;
        }
        const auto newline = payload.find('\n', offset);
        const auto end = newline == std::string::npos ? payload.size() : newline + 1;
        const auto count = end - offset;
        out.write(payload.data() + offset, static_cast<std::streamsize>(count));
        if (!out) return false;
        size += count;
        offset = end;
    }
    if (out.is_open()) {
        out.flush();
        if (!out) return false;
        out.close();
        if (!out) return false;
    }
    return !rotationFailed;
}

inline bool EventLogSink(const std::string& filename, const std::string& payload) {
    return WriteRotatingEventLog(filename, payload);
}

} // namespace parazit
