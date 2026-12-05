#pragma once
#include <cstdint>
#include <span>
#include <string_view>

namespace odyssey::kernel {
using ServiceHandle = std::uint32_t;
struct IpcRequest { std::uint32_t command_id{}; std::span<const std::uint8_t> payload; };
struct IpcResponse { std::int32_t result_code{}; };
class IpcService {
public:
    virtual ~IpcService() = default;
    [[nodiscard]] virtual std::string_view service_name() const noexcept = 0;
    virtual IpcResponse dispatch(const IpcRequest& request) = 0;
};
}
