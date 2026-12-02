#include <vulkan/vulkan.hpp>

#include <expected>

namespace tst::rendering {

template<typename T>
using vk_expected = std::expected<T, vk::Result>;

template<typename T>
vk_expected<T> vk_try(vk::ResultValue<T>&& rv) {
    if (rv.result == vk::Result::eSuccess) [[likely]] {
        return std::move(rv.value);
    }
    return std::unexpected(rv.result);
}

} // namespace tst::rendering
