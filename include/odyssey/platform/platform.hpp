#pragma once
#include <cstdint>
#include <filesystem>
#include <string>

namespace odyssey::platform {
struct HostInfo { std::string operating_system; std::string architecture; };
class Platform {
public:
    virtual ~Platform() = default;
    [[nodiscard]] virtual HostInfo host_info() const = 0;
    [[nodiscard]] virtual std::filesystem::path user_data_directory() const = 0;
    [[nodiscard]] virtual std::uint64_t monotonic_time_ns() const = 0;
};
}
