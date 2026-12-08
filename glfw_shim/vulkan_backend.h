#pragma once
#include <windows.h>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_win32.h>
#include <cstdio>
#include <cstdarg>
#include <vector>

namespace vulkanb {

// Vulkan backend using dzn (Vulkan -> DX12 translation)
// dzn is Mesa's Vulkan frontend that translates Vulkan API to D3D12

static HMODULE s_vulkan = nullptr;
static VkInstance s_instance = VK_NULL_HANDLE;
static VkPhysicalDevice s_physical = VK_NULL_HANDLE;
static VkDevice s_device = VK_NULL_HANDLE;
static VkQueue s_queue = VK_NULL_HANDLE;
static uint32_t s_queue_family = UINT32_MAX;
static VkSurfaceKHR s_surface = VK_NULL_HANDLE;
static VkSwapchainKHR s_swapchain = VK_NULL_HANDLE;
static std::vector<VkImageView> s_image_views;
static std::vector<VkFramebuffer> s_framebuffers;
static VkRenderPass s_render_pass = VK_NULL_HANDLE;
static VkCommandPool s_cmd_pool = VK_NULL_HANDLE;
static VkCommandBuffer s_cmd_buffer = VK_NULL_HANDLE;
static VkSemaphore s_image_avail = VK_NULL_HANDLE;
static VkSemaphore s_render_finished = VK_NULL_HANDLE;
static VkFence s_fence = VK_NULL_HANDLE;
static uint32_t s_image_count = 0;
static uint32_t s_current_frame = 0;
static bool s_active = false;
static void (*s_log)(const char*) = nullptr;

// Core Vulkan function pointers (loaded from DLL)
static PFN_vkCreateInstance p_vkCreateInstance = nullptr;
static PFN_vkDestroyInstance p_vkDestroyInstance = nullptr;
static PFN_vkEnumeratePhysicalDevices p_vkEnumeratePhysicalDevices = nullptr;
static PFN_vkGetPhysicalDeviceProperties p_vkGetPhysicalDeviceProperties = nullptr;
static PFN_vkGetPhysicalDeviceQueueFamilyProperties p_vkGetPhysicalDeviceQueueFamilyProperties = nullptr;
static PFN_vkCreateDevice p_vkCreateDevice = nullptr;
static PFN_vkDestroyDevice p_vkDestroyDevice = nullptr;
static PFN_vkGetDeviceQueue p_vkGetDeviceQueue = nullptr;
static PFN_vkCreateCommandPool p_vkCreateCommandPool = nullptr;
static PFN_vkAllocateCommandBuffers p_vkAllocateCommandBuffers = nullptr;
static PFN_vkBeginCommandBuffer p_vkBeginCommandBuffer = nullptr;
static PFN_vkEndCommandBuffer p_vkEndCommandBuffer = nullptr;
static PFN_vkQueueSubmit p_vkQueueSubmit = nullptr;
static PFN_vkQueuePresentKHR p_vkQueuePresentKHR = nullptr;
static PFN_vkCreateSemaphore p_vkCreateSemaphore = nullptr;
static PFN_vkDestroySemaphore p_vkDestroySemaphore = nullptr;
static PFN_vkCreateFence p_vkCreateFence = nullptr;
static PFN_vkDestroyFence p_vkDestroyFence = nullptr;
static PFN_vkWaitForFences p_vkWaitForFences = nullptr;
static PFN_vkResetFences p_vkResetFences = nullptr;
static PFN_vkCreateSwapchainKHR p_vkCreateSwapchainKHR = nullptr;
static PFN_vkDestroySwapchainKHR p_vkDestroySwapchainKHR = nullptr;
static PFN_vkGetSwapchainImagesKHR p_vkGetSwapchainImagesKHR = nullptr;
static PFN_vkAcquireNextImageKHR p_vkAcquireNextImageKHR = nullptr;
static PFN_vkCreateImageView p_vkCreateImageView = nullptr;
static PFN_vkDestroyImageView p_vkDestroyImageView = nullptr;
static PFN_vkCreateRenderPass p_vkCreateRenderPass = nullptr;
static PFN_vkDestroyRenderPass p_vkDestroyRenderPass = nullptr;
static PFN_vkCreateFramebuffer p_vkCreateFramebuffer = nullptr;
static PFN_vkDestroyFramebuffer p_vkDestroyFramebuffer = nullptr;
static PFN_vkCmdBeginRenderPass p_vkCmdBeginRenderPass = nullptr;
static PFN_vkCmdEndRenderPass p_vkCmdEndRenderPass = nullptr;
static PFN_vkCmdBindPipeline p_vkCmdBindPipeline = nullptr;
static PFN_vkCmdDraw p_vkCmdDraw = nullptr;

// Extension function pointers (loaded via vkGetInstanceProcAddr/vkGetDeviceProcAddr after instance/device creation)
static PFN_vkGetPhysicalDeviceSurfaceSupportKHR p_vkGetPhysicalDeviceSurfaceSupportKHR = nullptr;
static PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR = nullptr;
static PFN_vkGetPhysicalDeviceSurfaceFormatsKHR p_vkGetPhysicalDeviceSurfaceFormatsKHR = nullptr;
static PFN_vkGetPhysicalDeviceSurfacePresentModesKHR p_vkGetPhysicalDeviceSurfacePresentModesKHR = nullptr;
static PFN_vkCreateWin32SurfaceKHR p_vkCreateWin32SurfaceKHR = nullptr;
// static PFN_vkCreateCoreWindowSurfaceKHR p_vkCreateCoreWindowSurfaceKHR = nullptr; // Not in SDK 1.3.296

// vkGetInstanceProcAddr / vkGetDeviceProcAddr
static PFN_vkGetInstanceProcAddr p_vkGetInstanceProcAddr = nullptr;
static PFN_vkGetDeviceProcAddr p_vkGetDeviceProcAddr = nullptr;
static PFN_vkDestroySurfaceKHR p_vkDestroySurfaceKHR = nullptr;
static PFN_vkDeviceWaitIdle p_vkDeviceWaitIdle = nullptr;
static PFN_vkDestroyCommandPool p_vkDestroyCommandPool = nullptr;

static void Log(const char* fmt, ...) {
    if (!s_log) return;
    char buf[512];
    va_list ap; va_start(ap, fmt);
    _vsnprintf_s(buf, sizeof(buf), _TRUNCATE, fmt, ap);
    va_end(ap);
    s_log(buf);
}

static bool Active() { return s_active; }
static HMODULE VulkanModule() { return s_vulkan; }

static bool LoadVulkanCoreFunctions(HMODULE vulkan) {
    p_vkCreateInstance = (PFN_vkCreateInstance)GetProcAddress(vulkan, "vkCreateInstance");
    p_vkDestroyInstance = (PFN_vkDestroyInstance)GetProcAddress(vulkan, "vkDestroyInstance");
    p_vkEnumeratePhysicalDevices = (PFN_vkEnumeratePhysicalDevices)GetProcAddress(vulkan, "vkEnumeratePhysicalDevices");
    p_vkGetPhysicalDeviceProperties = (PFN_vkGetPhysicalDeviceProperties)GetProcAddress(vulkan, "vkGetPhysicalDeviceProperties");
    p_vkGetPhysicalDeviceQueueFamilyProperties = (PFN_vkGetPhysicalDeviceQueueFamilyProperties)GetProcAddress(vulkan, "vkGetPhysicalDeviceQueueFamilyProperties");
    p_vkCreateDevice = (PFN_vkCreateDevice)GetProcAddress(vulkan, "vkCreateDevice");
    p_vkDestroyDevice = (PFN_vkDestroyDevice)GetProcAddress(vulkan, "vkDestroyDevice");
    p_vkGetDeviceQueue = (PFN_vkGetDeviceQueue)GetProcAddress(vulkan, "vkGetDeviceQueue");
    p_vkCreateCommandPool = (PFN_vkCreateCommandPool)GetProcAddress(vulkan, "vkCreateCommandPool");
    p_vkAllocateCommandBuffers = (PFN_vkAllocateCommandBuffers)GetProcAddress(vulkan, "vkAllocateCommandBuffers");
    p_vkBeginCommandBuffer = (PFN_vkBeginCommandBuffer)GetProcAddress(vulkan, "vkBeginCommandBuffer");
    p_vkEndCommandBuffer = (PFN_vkEndCommandBuffer)GetProcAddress(vulkan, "vkEndCommandBuffer");
    p_vkQueueSubmit = (PFN_vkQueueSubmit)GetProcAddress(vulkan, "vkQueueSubmit");
    p_vkQueuePresentKHR = (PFN_vkQueuePresentKHR)GetProcAddress(vulkan, "vkQueuePresentKHR");
    p_vkCreateSemaphore = (PFN_vkCreateSemaphore)GetProcAddress(vulkan, "vkCreateSemaphore");
    p_vkDestroySemaphore = (PFN_vkDestroySemaphore)GetProcAddress(vulkan, "vkDestroySemaphore");
    p_vkCreateFence = (PFN_vkCreateFence)GetProcAddress(vulkan, "vkCreateFence");
    p_vkDestroyFence = (PFN_vkDestroyFence)GetProcAddress(vulkan, "vkDestroyFence");
    p_vkWaitForFences = (PFN_vkWaitForFences)GetProcAddress(vulkan, "vkWaitForFences");
    p_vkResetFences = (PFN_vkResetFences)GetProcAddress(vulkan, "vkResetFences");
    p_vkCreateSwapchainKHR = (PFN_vkCreateSwapchainKHR)GetProcAddress(vulkan, "vkCreateSwapchainKHR");
    p_vkDestroySwapchainKHR = (PFN_vkDestroySwapchainKHR)GetProcAddress(vulkan, "vkDestroySwapchainKHR");
    p_vkGetSwapchainImagesKHR = (PFN_vkGetSwapchainImagesKHR)GetProcAddress(vulkan, "vkGetSwapchainImagesKHR");
    p_vkAcquireNextImageKHR = (PFN_vkAcquireNextImageKHR)GetProcAddress(vulkan, "vkAcquireNextImageKHR");
    p_vkCreateImageView = (PFN_vkCreateImageView)GetProcAddress(vulkan, "vkCreateImageView");
    p_vkDestroyImageView = (PFN_vkDestroyImageView)GetProcAddress(vulkan, "vkDestroyImageView");
    p_vkCreateRenderPass = (PFN_vkCreateRenderPass)GetProcAddress(vulkan, "vkCreateRenderPass");
    p_vkDestroyRenderPass = (PFN_vkDestroyRenderPass)GetProcAddress(vulkan, "vkDestroyRenderPass");
    p_vkCreateFramebuffer = (PFN_vkCreateFramebuffer)GetProcAddress(vulkan, "vkCreateFramebuffer");
    p_vkDestroyFramebuffer = (PFN_vkDestroyFramebuffer)GetProcAddress(vulkan, "vkDestroyFramebuffer");
    p_vkCmdBeginRenderPass = (PFN_vkCmdBeginRenderPass)GetProcAddress(vulkan, "vkCmdBeginRenderPass");
    p_vkCmdEndRenderPass = (PFN_vkCmdEndRenderPass)GetProcAddress(vulkan, "vkCmdEndRenderPass");
    p_vkCmdBindPipeline = (PFN_vkCmdBindPipeline)GetProcAddress(vulkan, "vkCmdBindPipeline");
    p_vkCmdDraw = (PFN_vkCmdDraw)GetProcAddress(vulkan, "vkCmdDraw");

    // Critical: get the function pointers for loading extensions
    p_vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)GetProcAddress(vulkan, "vkGetInstanceProcAddr");
    p_vkGetDeviceProcAddr = (PFN_vkGetDeviceProcAddr)GetProcAddress(vulkan, "vkGetDeviceProcAddr");
    p_vkDeviceWaitIdle = (PFN_vkDeviceWaitIdle)GetProcAddress(vulkan, "vkDeviceWaitIdle");
    p_vkDestroyCommandPool = (PFN_vkDestroyCommandPool)GetProcAddress(vulkan, "vkDestroyCommandPool");

    return p_vkCreateInstance != nullptr && p_vkGetInstanceProcAddr != nullptr && p_vkGetDeviceProcAddr != nullptr;
}

static void LoadExtensionFunctions() {
    // Instance-level extensions
    p_vkGetPhysicalDeviceSurfaceSupportKHR = (PFN_vkGetPhysicalDeviceSurfaceSupportKHR)p_vkGetInstanceProcAddr(s_instance, "vkGetPhysicalDeviceSurfaceSupportKHR");
    p_vkDestroySurfaceKHR = (PFN_vkDestroySurfaceKHR)p_vkGetInstanceProcAddr(s_instance, "vkDestroySurfaceKHR");
    p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR = (PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR)p_vkGetInstanceProcAddr(s_instance, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
    p_vkGetPhysicalDeviceSurfaceFormatsKHR = (PFN_vkGetPhysicalDeviceSurfaceFormatsKHR)p_vkGetInstanceProcAddr(s_instance, "vkGetPhysicalDeviceSurfaceFormatsKHR");
    p_vkGetPhysicalDeviceSurfacePresentModesKHR = (PFN_vkGetPhysicalDeviceSurfacePresentModesKHR)p_vkGetInstanceProcAddr(s_instance, "vkGetPhysicalDeviceSurfacePresentModesKHR");
    p_vkCreateWin32SurfaceKHR = (PFN_vkCreateWin32SurfaceKHR)p_vkGetInstanceProcAddr(s_instance, "vkCreateWin32SurfaceKHR");
    p_vkCreateCoreWindowSurfaceKHR = (PFN_vkCreateCoreWindowSurfaceKHR)p_vkGetInstanceProcAddr(s_instance, "vkCreateCoreWindowSurfaceKHR");

    // Device-level extensions (if needed after device creation)
    // p_vkQueuePresentKHR = (PFN_vkQueuePresentKHR)p_vkGetDeviceProcAddr(s_device, "vkQueuePresentKHR");
}

static bool Load(HMODULE (*loadfn)(const wchar_t*), void (*logfn)(const char*)) {
    s_log = logfn;
    loadfn(L"dxil.dll");
    loadfn(L"z-1.dll");
    loadfn(L"spirv_to_dxil.dll");
    s_vulkan = loadfn(L"vulkan_dzn.dll");
    if (!s_vulkan) { Log("vulkan FATAL vulkan_dzn.dll load failed"); return false; }
    if (!LoadVulkanCoreFunctions(s_vulkan)) { Log("vulkan FATAL core entry resolve failed"); return false; }
    Log("vulkan core entries resolved");
    return true;
}

static bool CreateInstance() {
    VkApplicationInfo app_info; ZeroMemory(&app_info, sizeof(app_info));
    app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app_info.pApplicationName = "BanditLauncher";
    app_info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    app_info.pEngineName = "VulkanBackend";
    app_info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    app_info.apiVersion = VK_API_VERSION_1_3;

    const char* extensions[] = {
        VK_KHR_SURFACE_EXTENSION_NAME,
        VK_KHR_WIN32_SURFACE_EXTENSION_NAME,
        VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME,
    };

    VkInstanceCreateInfo ci; ZeroMemory(&ci, sizeof(ci));
    ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ci.pApplicationInfo = &app_info;
    ci.enabledExtensionCount = sizeof(extensions) / sizeof(extensions[0]);
    ci.ppEnabledExtensionNames = extensions;

    VkResult res = p_vkCreateInstance(&ci, nullptr, &s_instance);
    if (res != VK_SUCCESS) {
        Log("vkCreateInstance failed: %d", res);
        return false;
    }

    // Load extension function pointers
    LoadExtensionFunctions();

    Log("Vulkan instance created");
    return true;
}

static bool PickPhysicalDevice() {
    uint32_t count = 0;
    p_vkEnumeratePhysicalDevices(s_instance, &count, nullptr);
    if (count == 0) {
        Log("No physical devices found");
        return false;
    }

    std::vector<VkPhysicalDevice> devices(count);
    p_vkEnumeratePhysicalDevices(s_instance, &count, devices.data());

    // Pick first device that supports graphics queue
    for (auto& dev : devices) {
        uint32_t qcount = 0;
        p_vkGetPhysicalDeviceQueueFamilyProperties(dev, &qcount, nullptr);
        std::vector<VkQueueFamilyProperties> qprops(qcount);
        p_vkGetPhysicalDeviceQueueFamilyProperties(dev, &qcount, qprops.data());

        for (uint32_t i = 0; i < qcount; ++i) {
            if (qprops[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                // Check surface support
                VkBool32 supported = VK_FALSE;
                p_vkGetPhysicalDeviceSurfaceSupportKHR(dev, i, s_surface, &supported);
                if (supported) {
                    s_physical = dev;
                    s_queue_family = i;
                    Log("Selected physical device with queue family %d", i);
                    return true;
                }
            }
        }
    }

    Log("No suitable physical device with surface support");
    return false;
}

static bool CreateDevice() {
    float priority = 1.0f;
    VkDeviceQueueCreateInfo qci; ZeroMemory(&qci, sizeof(qci));
    qci.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    qci.queueFamilyIndex = s_queue_family;
    qci.queueCount = 1;
    qci.pQueuePriorities = &priority;

    const char* extensions[] = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME,
    };

    VkDeviceCreateInfo ci; ZeroMemory(&ci, sizeof(ci));
    ci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    ci.queueCreateInfoCount = 1;
    ci.pQueueCreateInfos = &qci;
    ci.enabledExtensionCount = sizeof(extensions) / sizeof(extensions[0]);
    ci.ppEnabledExtensionNames = extensions;

    VkResult res = p_vkCreateDevice(s_physical, &ci, nullptr, &s_device);
    if (res != VK_SUCCESS) {
        Log("vkCreateDevice failed: %d", res);
        return false;
    }

    p_vkGetDeviceQueue(s_device, s_queue_family, 0, &s_queue);

    // Load device-level extension functions
    p_vkQueuePresentKHR = (PFN_vkQueuePresentKHR)p_vkGetDeviceProcAddr(s_device, "vkQueuePresentKHR");

    Log("Vulkan device created");
    return true;
}

static bool CreateSurface(HWND hwnd, HINSTANCE hinstance) {
    VkWin32SurfaceCreateInfoKHR sci;
    ZeroMemory(&sci, sizeof(sci));
    sci.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
    sci.hinstance = hinstance;
    sci.hwnd = hwnd;

    VkResult res = p_vkCreateWin32SurfaceKHR(s_instance, &sci, nullptr, &s_surface);
    if (res != VK_SUCCESS) {
        Log("vkCreateWin32SurfaceKHR failed: %d", res);
        return false;
    }
    Log("Vulkan surface created");
    return true;
}

static bool CreateSwapchain(uint32_t width, uint32_t height) {
    VkSurfaceCapabilitiesKHR caps;
    p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR(s_physical, s_surface, &caps);

    uint32_t format_count = 0;
    p_vkGetPhysicalDeviceSurfaceFormatsKHR(s_physical, s_surface, &format_count, nullptr);
    std::vector<VkSurfaceFormatKHR> formats(format_count);
    p_vkGetPhysicalDeviceSurfaceFormatsKHR(s_physical, s_surface, &format_count, formats.data());

    uint32_t present_mode_count = 0;
    p_vkGetPhysicalDeviceSurfacePresentModesKHR(s_physical, s_surface, &present_mode_count, nullptr);
    std::vector<VkPresentModeKHR> present_modes(present_mode_count);
    p_vkGetPhysicalDeviceSurfacePresentModesKHR(s_physical, s_surface, &present_mode_count, present_modes.data());

    VkSurfaceFormatKHR format = formats[0];
    VkPresentModeKHR present_mode = VK_PRESENT_MODE_FIFO_KHR;
    for (auto& pm : present_modes) {
        if (pm == VK_PRESENT_MODE_MAILBOX_KHR) { present_mode = pm; break; }
    }

    VkExtent2D extent = caps.currentExtent;
    if (extent.width == UINT32_MAX) {
        extent.width = width;
        extent.height = height;
    }

    s_image_count = caps.minImageCount + 1;
    if (caps.maxImageCount > 0 && s_image_count > caps.maxImageCount) {
        s_image_count = caps.maxImageCount;
    }

    VkSwapchainCreateInfoKHR sci; ZeroMemory(&sci, sizeof(sci));
    sci.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    sci.surface = s_surface;
    sci.minImageCount = s_image_count;
    sci.imageFormat = format.format;
    sci.imageColorSpace = format.colorSpace;
    sci.imageExtent = extent;
    sci.imageArrayLayers = 1;
    sci.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    sci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    sci.preTransform = caps.currentTransform;
    sci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    sci.presentMode = present_mode;
    sci.clipped = VK_TRUE;

    VkResult res = p_vkCreateSwapchainKHR(s_device, &sci, nullptr, &s_swapchain);
    if (res != VK_SUCCESS) {
        Log("vkCreateSwapchainKHR failed: %d", res);
        return false;
    }

    uint32_t img_count = 0;
    p_vkGetSwapchainImagesKHR(s_device, s_swapchain, &img_count, nullptr);
    std::vector<VkImage> images(img_count);
    p_vkGetSwapchainImagesKHR(s_device, s_swapchain, &img_count, images.data());

    s_image_views.resize(img_count);
    for (uint32_t i = 0; i < img_count; ++i) {
        VkImageViewCreateInfo ivci; ZeroMemory(&ivci, sizeof(ivci));
        ivci.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        ivci.image = images[i];
        ivci.viewType = VK_IMAGE_VIEW_TYPE_2D;
        ivci.format = format.format;
        ivci.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        ivci.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        ivci.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        ivci.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        ivci.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        ivci.subresourceRange.baseMipLevel = 0;
        ivci.subresourceRange.levelCount = 1;
        ivci.subresourceRange.baseArrayLayer = 0;
        ivci.subresourceRange.layerCount = 1;

        VkResult ires = p_vkCreateImageView(s_device, &ivci, nullptr, &s_image_views[i]);
        if (ires != VK_SUCCESS) {
            Log("vkCreateImageView %d failed: %d", i, ires);
            return false;
        }
    }

    Log("Vulkan swapchain created with %d images", img_count);
    return true;
}

static bool CreateRenderPass() {
    VkAttachmentDescription att; ZeroMemory(&att, sizeof(att));
    att.format = VK_FORMAT_B8G8R8A8_UNORM;
    att.samples = VK_SAMPLE_COUNT_1_BIT;
    att.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    att.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    att.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    att.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    att.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference color_ref; ZeroMemory(&color_ref, sizeof(color_ref));
    color_ref.attachment = 0;
    color_ref.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass; ZeroMemory(&subpass, sizeof(subpass));
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &color_ref;

    VkSubpassDependency dep; ZeroMemory(&dep, sizeof(dep));
    dep.srcSubpass = VK_SUBPASS_EXTERNAL;
    dep.dstSubpass = 0;
    dep.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dep.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dep.srcAccessMask = 0;
    dep.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

    VkRenderPassCreateInfo rpci; ZeroMemory(&rpci, sizeof(rpci));
    rpci.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    rpci.attachmentCount = 1;
    rpci.pAttachments = &att;
    rpci.subpassCount = 1;
    rpci.pSubpasses = &subpass;
    rpci.dependencyCount = 1;
    rpci.pDependencies = &dep;

    VkResult res = p_vkCreateRenderPass(s_device, &rpci, nullptr, &s_render_pass);
    if (res != VK_SUCCESS) {
        Log("vkCreateRenderPass failed: %d", res);
        return false;
    }
    return true;
}

static bool CreateFramebuffers() {
    s_framebuffers.resize(s_image_views.size());
    for (size_t i = 0; i < s_image_views.size(); ++i) {
        VkImageView attachments[] = { s_image_views[i] };
        VkFramebufferCreateInfo fbci; ZeroMemory(&fbci, sizeof(fbci));
        fbci.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        fbci.renderPass = s_render_pass;
        fbci.attachmentCount = 1;
        fbci.pAttachments = attachments;
        fbci.width = 1920; // TODO: get from swapchain
        fbci.height = 1080;
        fbci.layers = 1;

        VkResult res = p_vkCreateFramebuffer(s_device, &fbci, nullptr, &s_framebuffers[i]);
        if (res != VK_SUCCESS) {
            Log("vkCreateFramebuffer %zu failed: %d", i, res);
            return false;
        }
    }
    return true;
}

static bool CreateCommandObjects() {
    VkCommandPoolCreateInfo cpci; ZeroMemory(&cpci, sizeof(cpci));
    cpci.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    cpci.queueFamilyIndex = s_queue_family;
    cpci.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;

    VkResult res = p_vkCreateCommandPool(s_device, &cpci, nullptr, &s_cmd_pool);
    if (res != VK_SUCCESS) {
        Log("vkCreateCommandPool failed: %d", res);
        return false;
    }

    VkCommandBufferAllocateInfo cbai; ZeroMemory(&cbai, sizeof(cbai));
    cbai.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    cbai.commandPool = s_cmd_pool;
    cbai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cbai.commandBufferCount = 1;

    res = p_vkAllocateCommandBuffers(s_device, &cbai, &s_cmd_buffer);
    if (res != VK_SUCCESS) {
        Log("vkAllocateCommandBuffers failed: %d", res);
        return false;
    }

    VkSemaphoreCreateInfo sci; ZeroMemory(&sci, sizeof(sci));
    sci.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    p_vkCreateSemaphore(s_device, &sci, nullptr, &s_image_avail);
    p_vkCreateSemaphore(s_device, &sci, nullptr, &s_render_finished);

    VkFenceCreateInfo fci; ZeroMemory(&fci, sizeof(fci));
    fci.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fci.flags = VK_FENCE_CREATE_SIGNALED_BIT;
    p_vkCreateFence(s_device, &fci, nullptr, &s_fence);

    return true;
}

static bool Initialize(HWND hwnd, HINSTANCE hinstance, uint32_t width, uint32_t height) {
    if (!CreateInstance()) return false;
    if (!CreateSurface(hwnd, hinstance)) return false;
    if (!PickPhysicalDevice()) return false;
    if (!CreateDevice()) return false;
    if (!CreateSwapchain(width, height)) return false;
    if (!CreateRenderPass()) return false;
    if (!CreateFramebuffers()) return false;
    if (!CreateCommandObjects()) return false;

    s_active = true;
    Log("Vulkan backend initialized");
    return true;
}

static void RenderFrame() {
    if (!s_active) return;

    p_vkWaitForFences(s_device, 1, &s_fence, VK_TRUE, UINT64_MAX);
    p_vkResetFences(s_device, 1, &s_fence);

    uint32_t image_index = 0;
    VkResult res = p_vkAcquireNextImageKHR(s_device, s_swapchain, UINT64_MAX, s_image_avail, VK_NULL_HANDLE, &image_index);
    if (res == VK_ERROR_OUT_OF_DATE_KHR) {
        // Need to recreate swapchain
        Log("Swapchain out of date");
        return;
    } else if (res != VK_SUCCESS && res != VK_SUBOPTIMAL_KHR) {
        Log("vkAcquireNextImageKHR failed: %d", res);
        return;
    }

    VkCommandBufferBeginInfo cbbi; ZeroMemory(&cbbi, sizeof(cbbi));
    cbbi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    cbbi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    p_vkBeginCommandBuffer(s_cmd_buffer, &cbbi);

    VkRenderPassBeginInfo rpbi; ZeroMemory(&rpbi, sizeof(rpbi));
    rpbi.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    rpbi.renderPass = s_render_pass;
    rpbi.framebuffer = s_framebuffers[image_index];
    rpbi.renderArea.offset = { 0, 0 };
    rpbi.renderArea.extent = { 1920, 1080 }; // TODO: get from swapchain
    VkClearValue clear = {};
    clear.color.float32[0] = 0.1f;
    clear.color.float32[1] = 0.1f;
    clear.color.float32[2] = 0.1f;
    clear.color.float32[3] = 1.0f;
    rpbi.clearValueCount = 1;
    rpbi.pClearValues = &clear;

    p_vkCmdBeginRenderPass(s_cmd_buffer, &rpbi, VK_SUBPASS_CONTENTS_INLINE);
    // Draw commands would go here
    p_vkCmdEndRenderPass(s_cmd_buffer);

    p_vkEndCommandBuffer(s_cmd_buffer);

    VkPipelineStageFlags wait_stages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
    VkSubmitInfo si; ZeroMemory(&si, sizeof(si));
    si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    si.waitSemaphoreCount = 1;
    si.pWaitSemaphores = &s_image_avail;
    si.pWaitDstStageMask = wait_stages;
    si.commandBufferCount = 1;
    si.pCommandBuffers = &s_cmd_buffer;
    si.signalSemaphoreCount = 1;
    si.pSignalSemaphores = &s_render_finished;

    p_vkQueueSubmit(s_queue, 1, &si, s_fence);

    VkPresentInfoKHR pi; ZeroMemory(&pi, sizeof(pi));
    pi.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    pi.waitSemaphoreCount = 1;
    pi.pWaitSemaphores = &s_render_finished;
    pi.swapchainCount = 1;
    pi.pSwapchains = &s_swapchain;
    pi.pImageIndices = &image_index;

    p_vkQueuePresentKHR(s_queue, &pi);
}

static void Shutdown() {
    if (!s_active) return;
    p_vkDeviceWaitIdle(s_device);

    p_vkDestroyFence(s_device, s_fence, nullptr);
    p_vkDestroySemaphore(s_device, s_render_finished, nullptr);
    p_vkDestroySemaphore(s_device, s_image_avail, nullptr);
    p_vkDestroyCommandPool(s_device, s_cmd_pool, nullptr);
    for (auto fb : s_framebuffers) p_vkDestroyFramebuffer(s_device, fb, nullptr);
    p_vkDestroyRenderPass(s_device, s_render_pass, nullptr);
    for (auto iv : s_image_views) p_vkDestroyImageView(s_device, iv, nullptr);
    p_vkDestroySwapchainKHR(s_device, s_swapchain, nullptr);
    p_vkDestroyDevice(s_device, nullptr);
    p_vkDestroySurfaceKHR(s_instance, s_surface, nullptr);
    p_vkDestroyInstance(s_instance, nullptr);

    s_vulkan = nullptr;
    s_instance = VK_NULL_HANDLE;
    s_physical = VK_NULL_HANDLE;
    s_device = VK_NULL_HANDLE;
    s_active = false;
}

} // namespace vulkanb
