#pragma once
#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <dirent.h>
#include <fcntl.h>
#include <limits>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

namespace runtime_services {
namespace file_detail {
template<class F> auto retry_interrupted(F operation) {
    auto result = operation();
    while (result == -1 && errno == EINTR) result = operation();
    return result;
}
inline std::error_code native_error() noexcept { return {errno, std::generic_category()}; }
} // namespace file_detail

class File {
    int fd;
public:
    explicit File(int descriptor) : fd(descriptor) {}
    File(const File&) = delete;
    File& operator=(const File&) = delete;
    ~File() { if (fd >= 0) close(fd); }

    std::optional<uint64_t> size() const { std::error_code error; return size(error); }
    std::optional<uint64_t> size(std::error_code& error) const {
        error.clear();
        struct stat st{};
        if (file_detail::retry_interrupted([&] { return fstat(fd, &st); }) != 0) {
            error = file_detail::native_error();
            return {};
        }
        if (!S_ISREG(st.st_mode) || st.st_size < 0) {
            error = std::make_error_code(std::errc::invalid_argument);
            return {};
        }
        return static_cast<uint64_t>(st.st_size);
    }

    // A short read, including zero at EOF, is not an error.
    std::optional<size_t> read_at(uint64_t offset, std::span<uint8_t> output) const {
        std::error_code error;
        return read_at(offset, output, error);
    }
    std::optional<size_t> read_at(uint64_t offset, std::span<uint8_t> output, std::error_code& error) const {
        error.clear();
        if (offset > uint64_t(std::numeric_limits<off_t>::max()) ||
            output.size() > size_t(std::numeric_limits<ssize_t>::max())) {
            error = std::make_error_code(std::errc::value_too_large);
            return {};
        }
        const auto count = file_detail::retry_interrupted([&] {
            return pread(fd, output.data(), output.size(), static_cast<off_t>(offset));
        });
        if (count < 0) { error = file_detail::native_error(); return {}; }
        return static_cast<size_t>(count);
    }
};

// Read-only access to regular files in a trusted directory tree.
// This is not an isolation boundary against concurrent tree mutation or mounts.
class Directory {
    int root;

    int open_relative(std::string_view name, int leaf_flags, bool root_for_empty, std::error_code& error) const {
        error.clear();
        if (!valid()) { error = std::make_error_code(std::errc::bad_file_descriptor); return -1; }
        const auto invalid_path = [&] {
            error = std::make_error_code(std::errc::invalid_argument);
            return -1;
        };
        // Only the enumeration API uses empty input to designate the root.
        const bool root_request = name.empty();
        if (root_request && root_for_empty) name = ".";
        else if (name.find('\\') != name.npos || name.find('\0') != name.npos) return invalid_path();
        struct Parent {
            int fd = -1;
            ~Parent() { if (fd >= 0) close(fd); }
        } parent;
        for (;;) {
            const auto separator = name.find('/');
            const auto component = name.substr(0, separator);
            if (component.empty() || (component == "." && !(root_for_empty && root_request)) || component == "..") return invalid_path();
            if (separator == name.npos) break;
            const std::string part(component);
            const int next = file_detail::retry_interrupted([&] {
                return openat(parent.fd >= 0 ? parent.fd : root, part.c_str(),
                    O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
            });
            if (next < 0) { error = file_detail::native_error(); return -1; }
            if (parent.fd >= 0) close(parent.fd);
            parent.fd = next;
            name.remove_prefix(separator + 1);
        }
        const std::string leaf(name);
        const int fd = file_detail::retry_interrupted([&] {
            return openat(parent.fd >= 0 ? parent.fd : root, leaf.c_str(),
                O_RDONLY | O_NOFOLLOW | O_CLOEXEC | leaf_flags);
        });
        if (fd < 0) { error = file_detail::native_error(); return -1; }
        return fd;
    }
public:
    explicit Directory(const char* path) : root(file_detail::retry_interrupted([&] {
        return open(path, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    })) {}
    Directory(const Directory&) = delete;
    Directory& operator=(const Directory&) = delete;
    ~Directory() { if (root >= 0) close(root); }
    bool valid() const { return root >= 0; }

    std::shared_ptr<File> open_read(std::string_view name) const {
        std::error_code error;
        return open_read(name, error);
    }
    std::shared_ptr<File> open_read(std::string_view name, std::error_code& error) const {
        const int fd = open_relative(name, O_NONBLOCK, false, error);
        if (fd < 0) return {};
        struct stat st{};
        if (file_detail::retry_interrupted([&] { return fstat(fd, &st); }) != 0) {
            error = file_detail::native_error();
            close(fd);
            return {};
        }
        if (!S_ISREG(st.st_mode)) {
            error = std::make_error_code(S_ISDIR(st.st_mode) ? std::errc::is_a_directory : std::errc::invalid_argument);
            close(fd);
            return {};
        }
        try { return std::make_shared<File>(fd); }
        catch (...) { close(fd); throw; }
    }

    struct Entry { std::string name; bool directory; };

    // The empty path visits the trusted root. Names are borrowed only during
    // the callback. Returning false from a visitor stops successfully.
    template<class F>
    bool visit(std::string_view path, std::error_code& error, F&& visitor) const {
        const int fd = open_relative(path, O_DIRECTORY, true, error);
        if (fd < 0) return false;
        DIR* stream = fdopendir(fd);
        if (!stream) { error = file_detail::native_error(); close(fd); return false; }
        const auto close_stream = [](DIR* d) { closedir(d); };
        const std::unique_ptr<DIR, decltype(close_stream)> owner(stream, close_stream);
        for (;;) {
            errno = 0;
            const dirent* item = readdir(stream);
            if (!item) {
                if (errno == EINTR) continue;
                if (errno) { error = file_detail::native_error(); return false; }
                break;
            }
            const std::string_view name(item->d_name);
            if (name == "." || name == ".." || name.find('\\') != name.npos) continue;
            auto type = item->d_type;
            if (type == DT_UNKNOWN) {
                struct stat st{};
                if (file_detail::retry_interrupted([&] {
                    return fstatat(fd, item->d_name, &st, AT_SYMLINK_NOFOLLOW);
                }) != 0) { error = file_detail::native_error(); return false; }
                type = S_ISDIR(st.st_mode) ? DT_DIR : S_ISREG(st.st_mode) ? DT_REG : DT_UNKNOWN;
            }
            if (type != DT_DIR && type != DT_REG) continue;
            if (!visitor(name, type == DT_DIR)) return true;
        }
        return true;
    }

    // Sorted snapshot. On quota exhaustion return no partial result.
    std::optional<std::vector<Entry>> list(std::string_view path, std::error_code& error,
                                          size_t max_entries = std::numeric_limits<size_t>::max()) const {
        std::vector<Entry> entries;
        bool overflow = false;
        if (!visit(path, error, [&](std::string_view name, bool directory) {
            if (entries.size() == max_entries) { overflow = true; return false; }
            entries.push_back({std::string(name), directory});
            return true;
        })) return {};
        if (overflow) { error = std::make_error_code(std::errc::no_buffer_space); return {}; }
        std::sort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) { return a.name < b.name; });
        return entries;
    }
};
} // namespace runtime_services
