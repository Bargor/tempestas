#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace tst::rendering {

class instance {
    friend class engine;
    friend class device;

public:
    static const instance& get_instance() noexcept;

public:
    const vk::raii::Instance& get_instance_handle() const noexcept {
        return m_instance;
    }

private:
    instance();
    ~instance() = default;

    instance(const instance&) = delete;
    instance& operator=(const instance&) = delete;

    void setup_debug_messenger();

private:
    // Must outlive all Vulkan objects created through it.
    vk::raii::Context m_context;

    vk::raii::Instance m_instance;

#ifndef NDEBUG
    vk::raii::DebugUtilsMessengerEXT m_debug_messenger{nullptr};
#endif
};

} // namespace tst::rendering
