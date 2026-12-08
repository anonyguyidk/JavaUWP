#pragma once
#include <windows.h>
#include <vulkan/vulkan.h>
#include <cstdio>
#include <cstdarg>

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

// Function pointers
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

// WSI extensions
static PFN_vkGetPhysicalDeviceSurfaceSupportKHR p_vkGetPhysicalDeviceSurfaceSupportKHR = nullptr;
static PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR = nullptr;
static PFN_vkGetPhysicalDeviceSurfaceFormatsKHR p_vkGetPhysicalDeviceSurfaceFormatsKHR = nullptr;
static PFN_vkGetPhysicalDeviceSurfacePresentModesKHR p_vkGetPhysicalDeviceSurfacePresentModesKHR = nullptr;
static PFN_vkCreateWin32SurfaceKHR p_vkCreateWin32SurfaceKHR = nullptr;
static PFN_vkCreateCoreWindowSurfaceKHR p_vkCreateCoreWindowSurfaceKHR = nullptr;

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

static bool LoadVulkanFunctions(HMODULE vulkan) {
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

    p_vkGetPhysicalDeviceSurfaceSupportKHR = (PFN_vkGetPhysicalDeviceSurfaceSupportKHR)GetProcAddress(vulkan, "vkGetPhysicalDeviceSurfaceSupportKHR");
    p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR = (PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR)GetProcAddress(vulkan, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
    p_vkGetPhysicalDeviceSurfaceFormatsKHR = (PFN_vkGetPhysicalDeviceSurfaceFormatsKHR)GetProcAddress(vulkan, "vkGetPhysicalDeviceSurfaceFormatsKHR");
    p_vkGetPhysicalDeviceSurfacePresentModesKHR = (PFN_vkGetPhysicalDeviceSurfacePresentModesKHR)GetProcAddress(vulkan, "vkGetPhysicalDeviceSurfacePresentModesKHR");
    p_vkCreateWin32SurfaceKHR = (PFN_vkCreateWin32SurfaceKHR)GetProcAddress(vulkan, "vkCreateWin32SurfaceKHR");
    p_vkCreateCoreWindowSurfaceKHR = (PFN_vkCreateCoreWindowSurfaceKHR)GetProcAddress(vulkan, "vkCreateCoreWindowSurfaceKHR");

    return p_vkCreateInstance != nullptr;
}

static bool Load(HMODULE (*loadfn)(const wchar_t*), void (*logfn)(const char*)) {
    s_log = logfn;
    loadfn(L"dxil.dll");
    loadfn(L"z-1.dll");
    loadfn(L"spirv_to_dxil.dll");
    s_vulkan = loadfn(L"vulkan_dzn.dll");
    if (!s_vulkan) { Log("vulkan FATAL vulkan_dzn.dll load failed"); return false; }
    if (!LoadVulkanFunctions(s_vulkan)) { Log("vulkan FATAL entry resolve failed"); return false; }
    Log("vulkan entries resolved");
    return true;
}

static bool CreateInstance() {
    VkApplicationInfo app_info = {};
    app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app_info.pApplicationName = "BanditLauncher";
    app_info.apiVersion = VK_API_VERSION_1_2;

    const char* extensions[] = {
        VK_KHR_SURFACE_EXTENSION_NAME,
        VK_KHR_WIN32_SURFACE_EXTENSION_NAME,
        VK_EXT_DEBUG_UTILS_EXTENSION_NAME
    };

    VkInstanceCreateInfo create_info = {};
    create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    create_info.pApplicationInfo = &app_info;
    create_info.enabledExtensionCount = 3;
    create_info.ppEnabledExtensionNames = extensions;

    VkResult res = p_vkCreateInstance(&create_info, nullptr, &s_instance);
    if (res != VK_SUCCESS) { Log("vkCreateInstance failed: %d", res); return false; }

    // Load instance functions
    auto GetInstanceProc = [](const char* name) {
        return (PFN_vkVoidFunction)GetProcAddress(s_vulkan, name);
    };

    // Actually use vkGetInstanceProcAddr from dzn
    PFN_vkGetInstanceProcAddr fpGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)GetProcAddress(s_vulkan, "vkGetInstanceProcAddr");
    if (!fpGetInstanceProcAddr) { Log("vkGetInstanceProcAddr not found"); return false; }

#define LOAD_INSTANCE_PROC(name) name = (PFN_##name)fpGetInstanceProcAddr(s_instance, #name)
    LOAD_INSTANCE_PROC(vkEnumeratePhysicalDevices);
    LOAD_INSTANCE_PROC(vkGetPhysicalDeviceProperties);
    LOAD_INSTANCE_PROC(vkGetPhysicalDeviceQueueFamilyProperties);
    LOAD_INSTANCE_PROC(vkCreateDevice);
    LOAD_INSTANCE_PROC(vkDestroyDevice);
    LOAD_INSTANCE_PROC(vkGetDeviceQueue);
    LOAD_INSTANCE_PROC(vkCreateCommandPool);
    LOAD_INSTANCE_PROC(vkAllocateCommandBuffers);
    LOAD_INSTANCE_PROC(vkBeginCommandBuffer);
    LOAD_INSTANCE_PROC(vkEndCommandBuffer);
    LOAD_INSTANCE_PROC(vkQueueSubmit);
    LOAD_INSTANCE_PROC(vkQueuePresentKHR);
    LOAD_INSTANCE_PROC(vkCreateSemaphore);
    LOAD_INSTANCE_PROC(vkDestroySemaphore);
    LOAD_INSTANCE_PROC(vkCreateFence);
    LOAD_INSTANCE_PROC(vkDestroyFence);
    LOAD_INSTANCE_PROC(vkWaitForFences);
    LOAD_INSTANCE_PROC(vkResetFences);
    LOAD_INSTANCE_PROC(vkCreateSwapchainKHR);
    LOAD_INSTANCE_PROC(vkDestroySwapchainKHR);
    LOAD_INSTANCE_PROC(vkGetSwapchainImagesKHR);
    LOAD_INSTANCE_PROC(vkAcquireNextImageKHR);
    LOAD_INSTANCE_PROC(vkCreateImageView);
    LOAD_INSTANCE_PROC(vkDestroyImageView);
    LOAD_INSTANCE_PROC(vkCreateRenderPass);
    LOAD_INSTANCE_PROC(vkDestroyRenderPass);
    LOAD_INSTANCE_PROC(vkCreateFramebuffer);
    LOAD_INSTANCE_PROC(vkDestroyFramebuffer);
    LOAD_INSTANCE_PROC(vkCmdBeginRenderPass);
    LOAD_INSTANCE_PROC(vkCmdEndRenderPass);
    LOAD_INSTANCE_PROC(vkCmdBindPipeline);
    LOAD_INSTANCE_PROC(vkCmdDraw);
    LOAD_INSTANCE_PROC(vkGetPhysicalDeviceSurfaceSupportKHR);
    LOAD_INSTANCE_PROC(vkGetPhysicalDeviceSurfaceCapabilitiesKHR);
    LOAD_INSTANCE_PROC(vkGetPhysicalDeviceSurfaceFormatsKHR);
    LOAD_INSTANCE_PROC(vkGetPhysicalDeviceSurfacePresentModesKHR);
    LOAD_INSTANCE_PROC(vkCreateWin32SurfaceKHR);
    LOAD_INSTANCE_PROC(vkCreateCoreWindowSurfaceKHR);
#undef LOAD_INSTANCE_PROC

    return true;
}

static bool SelectPhysicalDevice() {
    uint32_t count = 0;
    p_vkEnumeratePhysicalDevices(s_instance, &count, nullptr);
    if (count == 0) { Log("No physical devices"); return false; }
    std::vector<VkPhysicalDevice> devices(count);
    p_vkEnumeratePhysicalDevices(s_instance, &count, devices.data());

    for (uint32_t i = 0; i < count; i++) {
        VkPhysicalDeviceProperties props;
        p_vkGetPhysicalDeviceProperties(devices[i], &props);
        Log("GPU %u: %s (type=%d)", i, props.deviceName, props.deviceType);
        if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ||
            props.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) {
            s_physical = devices[i];
            Log("Selected GPU %u", i);
            break;
        }
    }
    if (!s_physical) s_physical = devices[0];

    // Find queue family with graphics + present
    uint32_t qcount = 0;
    p_vkGetPhysicalDeviceQueueFamilyProperties(s_physical, &qcount, nullptr);
    std::vector<VkQueueFamilyProperties> qprops(qcount);
    p_vkGetPhysicalDeviceQueueFamilyProperties(s_physical, &qcount, qprops.data());

    for (uint32_t i = 0; i < qcount; i++) {
        VkBool32 present = VK_FALSE;
        p_vkGetPhysicalDeviceSurfaceSupportKHR(s_physical, i, s_surface, &present);
        if ((qprops[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) && present) {
            s_queue_family = i;
            break;
        }
    }
    return s_queue_family != UINT32_MAX;
}

static bool CreateDevice() {
    float priority = 1.0f;
    VkDeviceQueueCreateInfo qinfo = {};
    qinfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    qinfo.queueFamilyIndex = s_queue_family;
    qinfo.queueCount = 1;
    qinfo.pQueuePriorities = &priority;

    const char* device_exts[] = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };
    VkDeviceCreateInfo dinfo = {};
    dinfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    dinfo.queueCreateInfoCount = 1;
    dinfo.pQueueCreateInfos = &qinfo;
    dinfo.enabledExtensionCount = 1;
    dinfo.ppEnabledExtensionNames = device_exts;

    VkResult res = p_vkCreateDevice(s_physical, &dinfo, nullptr, &s_device);
    if (res != VK_SUCCESS) { Log("vkCreateDevice failed: %d", res); return false; }

    p_vkGetDeviceQueue(s_device, s_queue_family, 0, &s_queue);
    return true;
}

static bool CreateSurface(HWND coreWindow) {
    // Use CoreWindow surface for UWP
    VkCoreWindowSurfaceCreateInfoKHR surf_info = {};
    surf_info.sType = VK_STRUCTURE_TYPE_CORE_WINDOW_SURFACE_CREATE_INFO_KHR;
    surf_info.pNext = nullptr;
    surf_info.hwnd = coreWindow;

    VkResult res = p_vkCreateCoreWindowSurfaceKHR(s_instance, &surf_info, nullptr, &s_surface);
    if (res != VK_SUCCESS) {
        Log("vkCreateCoreWindowSurfaceKHR failed: %d, trying Win32", res);
        VkWin32SurfaceCreateInfoKHR win32_info = {};
        win32_info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
        win32_info.hinstance = GetModuleHandle(nullptr);
        win32_info.hwnd = coreWindow;
        res = p_vkCreateWin32SurfaceKHR(s_instance, &win32_info, nullptr, &s_surface);
        if (res != VK_SUCCESS) { Log("vkCreateWin32SurfaceKHR failed: %d", res); return false; }
    }
    Log("Vulkan surface created");
    return true;
}

static bool CreateSwapchain(int width, int height) {
    VkSurfaceCapabilitiesKHR caps;
    p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR(s_physical, s_surface, &caps);

    VkSurfaceFormatKHR format = { VK_FORMAT_B8G8R8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR };
    VkPresentModeKHR present_mode = VK_PRESENT_MODE_FIFO_KHR;

    VkSwapchainCreateInfoKHR swap_info = {};
    swap_info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    swap_info.surface = s_surface;
    swap_info.minImageCount = caps.minImageCount + 1;
    swap_info.imageFormat = format.format;
    swap_info.imageColorSpace = format.colorSpace;
    swap_info.imageExtent = { (uint32_t)width, (uint32_t)height };
    swap_info.imageArrayLayers = 1;
    swap_info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    swap_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    swap_info.preTransform = caps.currentTransform;
    swap_info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    swap_info.presentMode = present_mode;
    swap_info.clipped = VK_TRUE;
    swap_info.oldSwapchain = VK_NULL_HANDLE;

    VkResult res = p_vkCreateSwapchainKHR(s_device, &swap_info, nullptr, &s_swapchain);
    if (res != VK_SUCCESS) { Log("vkCreateSwapchainKHR failed: %d", res); return false; }

    p_vkGetSwapchainImagesKHR(s_device, s_swapchain, &s_image_count, nullptr);
    std::vector<VkImage> images(s_image_count);
    p_vkGetSwapchainImagesKHR(s_device, s_swapchain, &s_image_count, images.data());

    // Create image views
    s_image_views.resize(s_image_count);
    for (uint32_t i = 0; i < s_image_count; i++) {
        VkImageViewCreateInfo iv_info = {};
        iv_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        iv_info.image = images[i];
        iv_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
        iv_info.format = format.format;
        iv_info.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
        p_vkCreateImageView(s_device, &iv_info, nullptr, &s_image_views[i]);
    }

    // Render pass
    VkAttachmentDescription color_att = {};
    color_att.format = format.format;
    color_att.samples = VK_SAMPLE_COUNT_1_BIT;
    color_att.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    color_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    color_att.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    color_att.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    color_att.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    color_att.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference color_ref = { 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkSubpassDescription subpass = {};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &color_ref;

    VkRenderPassCreateInfo rp_info = {};
    rp_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    rp_info.attachmentCount = 1;
    rp_info.pAttachments = &color_att;
    rp_info.subpassCount = 1;
    rp_info.pSubpasses = &subpass;

    p_vkCreateRenderPass(s_device, &rp_info, nullptr, &s_render_pass);

    // Framebuffers
    s_framebuffers.resize(s_image_count);
    for (uint32_t i = 0; i < s_image_count; i++) {
        VkFramebufferCreateInfo fb_info = {};
        fb_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        fb_info.renderPass = s_render_pass;
        fb_info.attachmentCount = 1;
        fb_info.pAttachments = &s_image_views[i];
        fb_info.width = width;
        fb_info.height = height;
        fb_info.layers = 1;
        p_vkCreateFramebuffer(s_device, &fb_info, nullptr, &s_framebuffers[i]);
    }

    // Command pool
    VkCommandPoolCreateInfo cp_info = {};
    cp_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    cp_info.queueFamilyIndex = s_queue_family;
    cp_info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    p_vkCreateCommandPool(s_device, &cp_info, nullptr, &s_cmd_pool);

    // Command buffer
    VkCommandBufferAllocateInfo cb_info = {};
    cb_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    cb_info.commandPool = s_cmd_pool;
    cb_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cb_info.commandBufferCount = 1;
    p_vkAllocateCommandBuffers(s_device, &cb_info, &s_cmd_buffer);

    // Sync
    VkSemaphoreCreateInfo sem_info = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    p_vkCreateSemaphore(s_device, &sem_info, nullptr, &s_image_avail);
    p_vkCreateSemaphore(s_device, &sem_info, nullptr, &s_render_finished);
    VkFenceCreateInfo fence_info = { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, nullptr, VK_FENCE_CREATE_SIGNALED_BIT };
    p_vkCreateFence(s_device, &fence_info, nullptr, &s_fence);

    Log("Swapchain created: %u images", s_image_count);
    return true;
}

static bool Initialize(HWND coreWindow, int width, int height) {
    if (!CreateInstance()) return false;
    if (!CreateSurface(coreWindow)) return false;
    if (!SelectPhysicalDevice()) return false;
    if (!CreateDevice()) return false;
    if (!CreateSwapchain(width, height)) return false;

    s_active = true;
    Log("Vulkan backend initialized");
    return true;
}

static bool Present() {
    p_vkWaitForFences(s_device, 1, &s_fence, VK_TRUE, UINT64_MAX);
    p_vkResetFences(s_device, 1, &s_fence);

    uint32_t image_index;
    VkResult res = p_vkAcquireNextImageKHR(s_device, s_swapchain, UINT64_MAX, s_image_avail, VK_NULL_HANDLE, &image_index);
    if (res == VK_ERROR_OUT_OF_DATE_KHR || res == VK_SUBOPTIMAL_KHR) {
        // Recreate swapchain (simplified - just return false for now)
        return false;
    }

    VkCommandBufferBeginInfo cb_begin = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
    p_vkBeginCommandBuffer(s_cmd_buffer, &cb_begin);

    VkRenderPassBeginInfo rp_begin = {};
    rp_begin.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    rp_begin.renderPass = s_render_pass;
    rp_begin.framebuffer = s_framebuffers[image_index];
    rp_begin.renderArea = { {0,0}, {(uint32_t)g_window_width, (uint32_t)g_window_height} };
    VkClearValue clear = { {{0.0f, 0.0f, 0.0f, 1.0f}} };
    rp_begin.clearValueCount = 1;
    rp_begin.pClearValues = &clear;

    p_vkCmdBeginRenderPass(s_cmd_buffer, &rp_begin, VK_SUBPASS_CONTENTS_INLINE);
    // Draw commands would go here
    p_vkCmdEndRenderPass(s_cmd_buffer);

    p_vkEndCommandBuffer(s_cmd_buffer);

    VkSubmitInfo submit = {};
    submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit.waitSemaphoreCount = 1;
    submit.pWaitSemaphores = &s_image_avail;
    VkPipelineStageFlags wait_stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    submit.pWaitDstStageMask = &wait_stage;
    submit.commandBufferCount = 1;
    submit.pCommandBuffers = &s_cmd_buffer;
    submit.signalSemaphoreCount = 1;
    submit.pSignalSemaphores = &s_render_finished;

    p_vkQueueSubmit(s_queue, 1, &submit, s_fence);

    VkPresentInfoKHR present = {};
    present.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    present.waitSemaphoreCount = 1;
    present.pWaitSemaphores = &s_render_finished;
    present.swapchainCount = 1;
    present.pSwapchains = &s_swapchain;
    present.pImageIndices = &image_index;

    res = p_vkQueuePresentKHR(s_queue, &present);
    if (res == VK_ERROR_OUT_OF_DATE_KHR || res == VK_SUBOPTIMAL_KHR) {
        // Recreate swapchain
    }

    s_current_frame = (s_current_frame + 1) % s_image_count;
    return res == VK_SUCCESS;
}

static void Shutdown() {
    if (!s_active) return;
    p_vkWaitForFences(s_device, 1, &s_fence, VK_TRUE, UINT64_MAX);

    p_vkDestroyFence(s_device, s_fence, nullptr);
    p_vkDestroySemaphore(s_device, s_image_avail, nullptr);
    p_vkDestroySemaphore(s_device, s_render_finished, nullptr);
    p_vkDestroyCommandPool(s_device, s_cmd_pool, nullptr);

    for (auto fb : s_framebuffers) p_vkDestroyFramebuffer(s_device, fb, nullptr);
    for (auto iv : s_image_views) p_vkDestroyImageView(s_device, iv, nullptr);
    p_vkDestroyRenderPass(s_device, s_render_pass, nullptr);
    p_vkDestroySwapchainKHR(s_device, s_swapchain, nullptr);
    p_vkDestroyDevice(s_device, nullptr);
    p_vkDestroyInstance(s_instance, nullptr);

    s_active = false;
}

} // namespace vulkanb
