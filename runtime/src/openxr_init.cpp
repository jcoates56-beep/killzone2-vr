#include <string>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <unknwn.h>
#include <vulkan/vulkan.h>
#include <openxr/openxr.h>
#define XR_USE_GRAPHICS_API_VULKAN 1
#define XR_USE_PLATFORM_XLIB 1
#include <openxr/openxr_platform.h>
#include <cstdio>
#include <cstring>
#include <vector>

namespace {
XrInstance g_instance = XR_NULL_HANDLE;
XrSystemId g_system_id = XR_NULL_SYSTEM_ID;
XrSession g_session = XR_NULL_HANDLE;
XrSessionState g_session_state = XR_SESSION_STATE_UNKNOWN;
XrSpace g_stage_space = XR_NULL_HANDLE;
XrSwapchain g_swapchain = XR_NULL_HANDLE;
uint32_t g_swapchain_width = 0;
uint32_t g_swapchain_height = 0;
uint32_t g_swapchain_array_size = 0;
std::vector<XrSwapchainImageVulkanKHR> g_swapchain_images;
XrFrameState g_frame_state{XR_TYPE_FRAME_STATE};
bool g_frame_begun = false;
uint32_t g_acquired_swapchain_index = 0;
bool g_swapchain_acquired = false;

bool has_extension(XrInstance inst, const char* name) {
    uint32_t count = 0;
    if (XR_FAILED(xrEnumerateInstanceExtensionProperties(nullptr, 0, &count, nullptr)) || count == 0) {
        return false;
    }
    std::vector<XrExtensionProperties> exts(count, {XR_TYPE_EXTENSION_PROPERTIES});
    if (XR_FAILED(xrEnumerateInstanceExtensionProperties(nullptr, count, &count, exts.data()))) {
        return false;
    }
    for (const auto& e : exts) {
        if (std::strcmp(e.extensionName, name) == 0) {
            return true;
        }
    }
    return false;
}
} // namespace

extern "C" XrInstance kz_openxr_get_instance() {
    return g_instance;
}

extern "C" void kz_openxr_shutdown() {
    g_swapchain_images.clear();
    if (g_swapchain != XR_NULL_HANDLE) {
        xrDestroySwapchain(g_swapchain);
        g_swapchain = XR_NULL_HANDLE;
    }
    g_swapchain_width = 0;
    g_swapchain_height = 0;
    g_swapchain_array_size = 0;
    if (g_stage_space != XR_NULL_HANDLE) {
        xrDestroySpace(g_stage_space);
        g_stage_space = XR_NULL_HANDLE;
    }
    if (g_session != XR_NULL_HANDLE) {
        xrDestroySession(g_session);
        g_session = XR_NULL_HANDLE;
    }
    g_session_state = XR_SESSION_STATE_UNKNOWN;
    if (g_instance != XR_NULL_HANDLE) {
        xrDestroyInstance(g_instance);
        g_instance = XR_NULL_HANDLE;
    }
    g_system_id = XR_NULL_SYSTEM_ID;
}

extern "C" XrSession kz_openxr_get_session() {
    return g_session;
}

extern "C" XrSpace kz_openxr_get_stage_space() {
    return g_stage_space;
}

extern "C" XrSessionState kz_openxr_get_session_state() {
    return g_session_state;
}

extern "C" bool kz_openxr_create_swapchains(void* vkDevicePtr, int64_t colorFormat, int64_t depthFormat, uint32_t width, uint32_t height) {
    if (g_session == XR_NULL_HANDLE || !vkDevicePtr || width == 0 || height == 0) {
        return false;
    }
    uint32_t view_count = 0;
    if (XR_FAILED(xrEnumerateViewConfigurationViews(g_instance, g_system_id, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 0, &view_count, nullptr)) || view_count == 0) {
        return false;
    }
    std::vector<XrViewConfigurationView> view_cfg(view_count, {XR_TYPE_VIEW_CONFIGURATION_VIEW});
    if (XR_FAILED(xrEnumerateViewConfigurationViews(g_instance, g_system_id, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, view_count, &view_count, view_cfg.data()))) {
        return false;
    }
    uint32_t swap_count = 0;
    if (XR_FAILED(xrEnumerateSwapchainFormats(g_session, 0, &swap_count, nullptr)) || swap_count == 0) {
        return false;
    }
    std::vector<int64_t> formats(swap_count);
    if (XR_FAILED(xrEnumerateSwapchainFormats(g_session, swap_count, &swap_count, formats.data()))) {
        return false;
    }
    int64_t chosen_color = formats[0];
    for (int64_t f : formats) {
        if (f == colorFormat) {
            chosen_color = f;
            break;
        }
    }
    XrSwapchainCreateInfo sci{XR_TYPE_SWAPCHAIN_CREATE_INFO};
    sci.usageFlags = XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT | XR_SWAPCHAIN_USAGE_TRANSFER_DST_BIT;
    sci.format = chosen_color;
    sci.sampleCount = 1;
    sci.width = width ? width : view_cfg[0].recommendedImageRectWidth;
    sci.height = height ? height : view_cfg[0].recommendedImageRectHeight;
    sci.faceCount = 1;
    sci.arraySize = view_count;
    sci.mipCount = 1;
    XrSwapchain swap = XR_NULL_HANDLE;
    XrResult res = xrCreateSwapchain(g_session, &sci, &swap);
    if (XR_FAILED(res) || swap == XR_NULL_HANDLE) {
        std::printf("[openxr] xrCreateSwapchain failed: %d\n", static_cast<int>(res));
        return false;
    }
    (void)depthFormat;
    uint32_t img_count = 0;
    if (XR_FAILED(xrEnumerateSwapchainImages(swap, 0, &img_count, nullptr)) || img_count == 0) {
        xrDestroySwapchain(swap);
        return false;
    }
    std::vector<XrSwapchainImageVulkanKHR> images(img_count, {XR_TYPE_SWAPCHAIN_IMAGE_VULKAN_KHR});
    if (XR_FAILED(xrEnumerateSwapchainImages(swap, img_count, &img_count, reinterpret_cast<XrSwapchainImageBaseHeader*>(images.data())))) {
        xrDestroySwapchain(swap);
        return false;
    }
    if (g_swapchain != XR_NULL_HANDLE) {
        xrDestroySwapchain(g_swapchain);
    }
    g_swapchain = swap;
    g_swapchain_width = sci.width;
    g_swapchain_height = sci.height;
    g_swapchain_array_size = sci.arraySize;
    g_swapchain_images = std::move(images);
    (void)vkDevicePtr;
    std::printf("[openxr] swapchain created (%ux%u, layers=%u, images=%u, fmt=%lld)\n", sci.width, sci.height, sci.arraySize, img_count, static_cast<long long>(chosen_color));
    return true;
}

extern "C" bool kz_openxr_wait_begin_frame(int64_t* outPredictedDisplayTime, bool* outShouldRender) {
    if (g_session == XR_NULL_HANDLE || g_frame_begun) {
        return false;
    }
    XrFrameWaitInfo wait_info{XR_TYPE_FRAME_WAIT_INFO};
    XrFrameState state{XR_TYPE_FRAME_STATE};
    XrResult res = xrWaitFrame(g_session, &wait_info, &state);
    if (XR_FAILED(res)) {
        static int err_n = 0; if (err_n++ < 5) std::printf("[openxr] xrWaitFrame failed: %d\n", (int)res);
        return false;
    }
    static bool last_sr = false; if (state.shouldRender != last_sr) { last_sr = state.shouldRender; std::printf("[openxr] shouldRender -> %d\n", (int)state.shouldRender); std::fflush(stdout); }
    g_frame_state = state;
    XrFrameBeginInfo begin_info{XR_TYPE_FRAME_BEGIN_INFO};
    res = xrBeginFrame(g_session, &begin_info);
    if (XR_FAILED(res)) {
        return false;
    }
    g_frame_begun = true;
    if (outPredictedDisplayTime) {
        *outPredictedDisplayTime = static_cast<int64_t>(state.predictedDisplayTime);
    }
    if (outShouldRender) {
        *outShouldRender = state.shouldRender == XR_TRUE;
    }
    return true;
}

extern "C" bool kz_openxr_locate_views(int64_t displayTime, uint32_t* outViewCount, float* outPoses14, float* outFovs8) {
    if (g_session == XR_NULL_HANDLE || g_stage_space == XR_NULL_HANDLE || !outViewCount || !outPoses14 || !outFovs8) {
        return false;
    }
    XrViewLocateInfo locate_info{XR_TYPE_VIEW_LOCATE_INFO};
    locate_info.viewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
    locate_info.displayTime = displayTime > 0 ? static_cast<XrTime>(displayTime) : g_frame_state.predictedDisplayTime;
    locate_info.space = g_stage_space;

    XrViewState view_state{XR_TYPE_VIEW_STATE};
    std::vector<XrView> views(2, {XR_TYPE_VIEW});
    uint32_t count = 0;
    XrResult res = xrLocateViews(g_session, &locate_info, &view_state, static_cast<uint32_t>(views.size()), &count, views.data());
    if (XR_FAILED(res) || count == 0) {
        return false;
    }
    uint32_t n = count < 2 ? count : 2;
    for (uint32_t i = 0; i < n; ++i) {
        const auto& pose = views[i].pose;
        outPoses14[i * 7 + 0] = pose.position.x;
        outPoses14[i * 7 + 1] = pose.position.y;
        outPoses14[i * 7 + 2] = pose.position.z;
        outPoses14[i * 7 + 3] = pose.orientation.x;
        outPoses14[i * 7 + 4] = pose.orientation.y;
        outPoses14[i * 7 + 5] = pose.orientation.z;
        outPoses14[i * 7 + 6] = pose.orientation.w;

        const auto& fov = views[i].fov;
        outFovs8[i * 4 + 0] = fov.angleLeft;
        outFovs8[i * 4 + 1] = fov.angleRight;
        outFovs8[i * 4 + 2] = fov.angleUp;
        outFovs8[i * 4 + 3] = fov.angleDown;
    }
    *outViewCount = n;
    return true;
}

extern "C" bool kz_openxr_release_swapchain_image();

extern "C" bool kz_openxr_end_frame(int64_t displayTime, uint32_t layerCount, const void* layersPtr);

extern "C" bool kz_openxr_end_frame_stereo(int64_t displayTime, const float* poses14, const float* fovs8, uint32_t viewCount) {
    if (g_session == XR_NULL_HANDLE || g_swapchain == XR_NULL_HANDLE || g_stage_space == XR_NULL_HANDLE || !g_frame_begun) {
        return false;
    }
    if (!g_frame_state.shouldRender || !poses14 || !fovs8 || viewCount == 0) {
        return kz_openxr_end_frame(displayTime, 0, nullptr);
    }
    static const bool use_proj = (getenv("KZ_XR_PROJECTION") != nullptr);
    if (!use_proj) {
        XrCompositionLayerQuad quad{XR_TYPE_COMPOSITION_LAYER_QUAD};
        quad.space = g_stage_space;
        quad.eyeVisibility = XR_EYE_VISIBILITY_BOTH;
        quad.subImage.swapchain = g_swapchain;
        quad.subImage.imageArrayIndex = 0;
        quad.subImage.imageRect.offset = {0, 0};
        quad.subImage.imageRect.extent = {
            static_cast<int32_t>(g_swapchain_width),
            static_cast<int32_t>(g_swapchain_height)
        };
        quad.pose.orientation = {0.0f, 0.0f, 0.0f, 1.0f};
        quad.pose.position = {0.0f, 0.0f, -2.5f};
        quad.size = {3.2f, 1.8f};
        const XrCompositionLayerBaseHeader* layers[1] = {
            reinterpret_cast<const XrCompositionLayerBaseHeader*>(&quad)
        };
        return kz_openxr_end_frame(displayTime, 1, layers);
    }
    uint32_t n = viewCount < 2 ? viewCount : 2;
    XrCompositionLayerProjectionView proj_views[2]{};
    for (uint32_t i = 0; i < n; ++i) {
        proj_views[i].type = XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW;
        proj_views[i].next = nullptr;
        proj_views[i].pose.position.x = poses14[i * 7 + 0];
        proj_views[i].pose.position.y = poses14[i * 7 + 1];
        proj_views[i].pose.position.z = poses14[i * 7 + 2];
        proj_views[i].pose.orientation.x = poses14[i * 7 + 3];
        proj_views[i].pose.orientation.y = poses14[i * 7 + 4];
        proj_views[i].pose.orientation.z = poses14[i * 7 + 5];
        proj_views[i].pose.orientation.w = poses14[i * 7 + 6];
        proj_views[i].fov.angleLeft = fovs8[i * 4 + 0];
        proj_views[i].fov.angleRight = fovs8[i * 4 + 1];
        proj_views[i].fov.angleUp = fovs8[i * 4 + 2];
        proj_views[i].fov.angleDown = fovs8[i * 4 + 3];
        proj_views[i].subImage.swapchain = g_swapchain;
        proj_views[i].subImage.imageArrayIndex = (g_swapchain_array_size > 1) ? i : 0;
        proj_views[i].subImage.imageRect.offset = {0, 0};
        proj_views[i].subImage.imageRect.extent = {
            static_cast<int32_t>(g_swapchain_width),
            static_cast<int32_t>(g_swapchain_height)
        };
    }
    XrCompositionLayerProjection layer{XR_TYPE_COMPOSITION_LAYER_PROJECTION};
    layer.space = g_stage_space;
    layer.viewCount = n;
    layer.views = proj_views;
    const XrCompositionLayerBaseHeader* layers[1] = {
        reinterpret_cast<const XrCompositionLayerBaseHeader*>(&layer)
    };
    return kz_openxr_end_frame(displayTime, 1, layers);
}

extern "C" bool kz_openxr_end_frame(int64_t displayTime, uint32_t layerCount, const void* layersPtr) {
    if (g_session == XR_NULL_HANDLE || !g_frame_begun) {
        return false;
    }
    const auto* layers = reinterpret_cast<const XrCompositionLayerBaseHeader* const*>(layersPtr);
    XrFrameEndInfo end_info{XR_TYPE_FRAME_END_INFO};
    end_info.displayTime = displayTime > 0 ? static_cast<XrTime>(displayTime) : g_frame_state.predictedDisplayTime;
    end_info.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
    end_info.layerCount = (layers && layerCount > 0) ? layerCount : 0;
    end_info.layers = end_info.layerCount > 0 ? layers : nullptr;
    if (g_swapchain_acquired) {
        kz_openxr_release_swapchain_image();
    }
    XrResult res = xrEndFrame(g_session, &end_info);
    static int end_logs = 0; if (XR_FAILED(res) || end_logs < 3) { ++end_logs; std::printf("[openxr] xrEndFrame res=%d layers=%u shouldRender=%d\n", (int)res, end_info.layerCount, (int)g_frame_state.shouldRender); std::fflush(stdout); }
    g_frame_begun = false;
    return XR_SUCCEEDED(res);
}

extern "C" bool kz_openxr_acquire_wait_swapchain_image(uint32_t* outImageIndex, uint64_t* outVkImageHandle) {
    if (g_session == XR_NULL_HANDLE || g_swapchain == XR_NULL_HANDLE || g_swapchain_acquired) {
        return false;
    }
    XrSwapchainImageAcquireInfo acq_info{XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO};
    uint32_t index = 0;
    XrResult res = xrAcquireSwapchainImage(g_swapchain, &acq_info, &index);
    if (XR_FAILED(res)) {
        return false;
    }
    XrSwapchainImageWaitInfo wait_info{XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO};
    wait_info.timeout = XR_INFINITE_DURATION;
    res = xrWaitSwapchainImage(g_swapchain, &wait_info);
    if (XR_FAILED(res)) {
        XrSwapchainImageReleaseInfo rel_info{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
        xrReleaseSwapchainImage(g_swapchain, &rel_info);
        return false;
    }
    g_acquired_swapchain_index = index;
    g_swapchain_acquired = true;
    if (outImageIndex) {
        *outImageIndex = g_acquired_swapchain_index;
    }
    if (outVkImageHandle) {
        *outVkImageHandle = (index < g_swapchain_images.size())
            ? reinterpret_cast<uint64_t>(g_swapchain_images[index].image)
            : 0ULL;
    }
    return true;
}

extern "C" bool kz_openxr_release_swapchain_image() {
    if (g_swapchain == XR_NULL_HANDLE || !g_swapchain_acquired) {
        return false;
    }
    XrSwapchainImageReleaseInfo rel_info{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
    XrResult res = xrReleaseSwapchainImage(g_swapchain, &rel_info);
    g_swapchain_acquired = false;
    return XR_SUCCEEDED(res);
}

extern "C" bool kz_openxr_get_swapchain_extent(uint32_t* outWidth, uint32_t* outHeight, uint32_t* outArraySize) {
    if (g_swapchain == XR_NULL_HANDLE || !outWidth || !outHeight || !outArraySize) {
        return false;
    }
    *outWidth = g_swapchain_width;
    *outHeight = g_swapchain_height;
    *outArraySize = g_swapchain_array_size;
    return true;
}

extern "C" bool kz_openxr_poll_events() {
    if (g_instance == XR_NULL_HANDLE) {
        return false;
    }
    bool session_running = (g_session_state == XR_SESSION_STATE_SYNCHRONIZED ||
                            g_session_state == XR_SESSION_STATE_VISIBLE ||
                            g_session_state == XR_SESSION_STATE_FOCUSED);
    XrEventDataBuffer event{};
    while (true) {
        event.type = XR_TYPE_EVENT_DATA_BUFFER;
        event.next = nullptr;
        XrResult res = xrPollEvent(g_instance, &event);
        if (res == XR_EVENT_UNAVAILABLE) {
            break;
        }
        if (XR_FAILED(res)) {
            break;
        }
        if (event.type == XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED) {
            const auto* state_ev = reinterpret_cast<const XrEventDataSessionStateChanged*>(&event);
            g_session_state = state_ev->state;
            std::printf("[openxr] session state -> %d\n", static_cast<int>(g_session_state));
            std::fflush(stdout);
            if (g_session != XR_NULL_HANDLE) {
                if (g_session_state == XR_SESSION_STATE_READY) {
                    XrSessionBeginInfo begin_info{XR_TYPE_SESSION_BEGIN_INFO};
                    begin_info.primaryViewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
                    if (XR_SUCCEEDED(xrBeginSession(g_session, &begin_info))) {
                        session_running = true;
                    }
                } else if (g_session_state == XR_SESSION_STATE_STOPPING) {
                    xrEndSession(g_session);
                    session_running = false;
                } else if (g_session_state == XR_SESSION_STATE_EXITING ||
                           g_session_state == XR_SESSION_STATE_LOSS_PENDING) {
                    session_running = false;
                }
            }
        }
    }
    return session_running;
}

extern "C" bool kz_openxr_probe_instance();
extern "C" bool kz_openxr_ensure_session(void* vkInstancePtr, void* vkPhysicalDevicePtr, void* vkDevicePtr, uint32_t queueFamilyIndex) {
    if (g_session != XR_NULL_HANDLE) {
        return true;
    }
    if (!vkInstancePtr || !vkPhysicalDevicePtr || !vkDevicePtr) {
        return false;
    }

    VkInstance vkInstance = *reinterpret_cast<VkInstance*>(vkInstancePtr);
    VkPhysicalDevice vkPhys = *reinterpret_cast<VkPhysicalDevice*>(vkPhysicalDevicePtr);
    VkDevice vkDev = *reinterpret_cast<VkDevice*>(vkDevicePtr);
    if (vkInstance == VK_NULL_HANDLE || vkPhys == VK_NULL_HANDLE) {
        return false;
    }

    if (g_instance == XR_NULL_HANDLE) {
        if (!kz_openxr_probe_instance()) {
            return false;
        }
    }

    if (g_system_id == XR_NULL_SYSTEM_ID) {
        XrSystemGetInfo sysInfo{XR_TYPE_SYSTEM_GET_INFO};
        sysInfo.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
        XrResult sysRes = xrGetSystem(g_instance, &sysInfo, &g_system_id);
        if (XR_FAILED(sysRes) || g_system_id == XR_NULL_SYSTEM_ID) {
            std::printf("[openxr] xrGetSystem(HMD) failed in ensure_session: %d\n", static_cast<int>(sysRes));
            std::fflush(stdout);
            return false;
        }
    }

    XrGraphicsBindingVulkanKHR binding{XR_TYPE_GRAPHICS_BINDING_VULKAN_KHR};
    binding.instance = vkInstance;
    binding.physicalDevice = vkPhys;
    binding.device = vkDev;
    binding.queueFamilyIndex = queueFamilyIndex;
    binding.queueIndex = 0;

    XrSessionCreateInfo createInfo{XR_TYPE_SESSION_CREATE_INFO};
    createInfo.next = &binding;
    createInfo.systemId = g_system_id;

    XrSession session = XR_NULL_HANDLE;
    XrResult res = xrCreateSession(g_instance, &createInfo, &session);
    if (XR_FAILED(res) || session == XR_NULL_HANDLE) {
        std::printf("[openxr] xrCreateSession failed: %d\n", static_cast<int>(res));
        std::fflush(stdout);
        return false;
    }

    XrReferenceSpaceCreateInfo spaceInfo{XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
    spaceInfo.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_STAGE;
    spaceInfo.poseInReferenceSpace.orientation.w = 1.0f;
    XrSpace space = XR_NULL_HANDLE;
    res = xrCreateReferenceSpace(session, &spaceInfo, &space);
    if (XR_FAILED(res)) {
        spaceInfo.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
        res = xrCreateReferenceSpace(session, &spaceInfo, &space);
    }
    if (XR_FAILED(res) || space == XR_NULL_HANDLE) {
        std::printf("[openxr] xrCreateReferenceSpace failed: %d\n", static_cast<int>(res));
        std::fflush(stdout);
        xrDestroySession(session);
        return false;
    }

    g_session = session;
    g_stage_space = space;
    g_session_state = XR_SESSION_STATE_IDLE;
    std::printf("[openxr] session created (queueFamily=%u)\n", queueFamilyIndex);
    std::fflush(stdout);
    return true;
}
extern "C" bool kz_openxr_probe_instance() {
    if (g_instance != XR_NULL_HANDLE) {
        return true;
    }

    const char* requested_exts[2] = {};
    uint32_t ext_count = 0;
    if (has_extension(XR_NULL_HANDLE, XR_KHR_VULKAN_ENABLE2_EXTENSION_NAME)) {
        requested_exts[ext_count++] = XR_KHR_VULKAN_ENABLE2_EXTENSION_NAME;
    } else if (has_extension(XR_NULL_HANDLE, XR_KHR_VULKAN_ENABLE_EXTENSION_NAME)) {
        requested_exts[ext_count++] = XR_KHR_VULKAN_ENABLE_EXTENSION_NAME;
    }

    XrApplicationInfo appInfo{};
    std::snprintf(appInfo.applicationName, XR_MAX_APPLICATION_NAME_SIZE, "K2XPC");
    appInfo.applicationVersion = 1;
    std::snprintf(appInfo.engineName, XR_MAX_ENGINE_NAME_SIZE, "KZ2");
    appInfo.engineVersion = 1;
    appInfo.apiVersion = XR_API_VERSION_1_0;

    XrInstanceCreateInfo createInfo{XR_TYPE_INSTANCE_CREATE_INFO};
    createInfo.applicationInfo = appInfo;
    createInfo.enabledExtensionCount = ext_count;
    createInfo.enabledExtensionNames = ext_count > 0 ? requested_exts : nullptr;

    XrInstance instance = XR_NULL_HANDLE;
    XrResult res = xrCreateInstance(&createInfo, &instance);
    if (XR_FAILED(res) || instance == XR_NULL_HANDLE) {
        std::printf("[openxr] xrCreateInstance failed: %d\n", static_cast<int>(res));
        return false;
    }

    XrInstanceProperties props{XR_TYPE_INSTANCE_PROPERTIES};
    if (XR_SUCCEEDED(xrGetInstanceProperties(instance, &props))) {
        std::printf("[openxr] runtime: %s\n", props.runtimeName);
    }

    XrSystemGetInfo sysInfo{XR_TYPE_SYSTEM_GET_INFO};
    sysInfo.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
    XrSystemId sysId = XR_NULL_SYSTEM_ID;
    res = xrGetSystem(instance, &sysInfo, &sysId);
    if (XR_FAILED(res)) {
        std::printf("[openxr] xrGetSystem(HMD) failed: %d\n", static_cast<int>(res));
    } else {
        XrSystemProperties sysProps{XR_TYPE_SYSTEM_PROPERTIES};
        xrGetSystemProperties(instance, sysId, &sysProps);
        std::printf("[openxr] hmd: %s\n", sysProps.systemName);
    }

    g_instance = instance;
    g_system_id = sysId;

    if (g_system_id != XR_NULL_SYSTEM_ID) {
        PFN_xrGetVulkanGraphicsRequirements2KHR pfnReq2 = nullptr;
        if (XR_SUCCEEDED(xrGetInstanceProcAddr(g_instance, "xrGetVulkanGraphicsRequirements2KHR", reinterpret_cast<PFN_xrVoidFunction*>(&pfnReq2))) && pfnReq2) {
            XrGraphicsRequirementsVulkan2KHR req{XR_TYPE_GRAPHICS_REQUIREMENTS_VULKAN2_KHR};
            if (XR_SUCCEEDED(pfnReq2(g_instance, g_system_id, &req))) {
                std::printf("[openxr] vulkan2 api req: %u.%u..%u.%u\n",
                            XR_VERSION_MAJOR(req.minApiVersionSupported),
                            XR_VERSION_MINOR(req.minApiVersionSupported),
                            XR_VERSION_MAJOR(req.maxApiVersionSupported),
                            XR_VERSION_MINOR(req.maxApiVersionSupported));
            }
        } else {
            PFN_xrGetVulkanGraphicsRequirementsKHR pfnReq1 = nullptr;
            if (XR_SUCCEEDED(xrGetInstanceProcAddr(g_instance, "xrGetVulkanGraphicsRequirementsKHR", reinterpret_cast<PFN_xrVoidFunction*>(&pfnReq1))) && pfnReq1) {
                XrGraphicsRequirementsVulkanKHR req{XR_TYPE_GRAPHICS_REQUIREMENTS_VULKAN_KHR};
                if (XR_SUCCEEDED(pfnReq1(g_instance, g_system_id, &req))) {
                    std::printf("[openxr] vulkan1 api req: %u.%u..%u.%u\n",
                                XR_VERSION_MAJOR(req.minApiVersionSupported),
                                XR_VERSION_MINOR(req.minApiVersionSupported),
                                XR_VERSION_MAJOR(req.maxApiVersionSupported),
                                XR_VERSION_MINOR(req.maxApiVersionSupported));
                }
            }
        }
    }

    return true;
}

extern "C" bool kz_openxr_get_vulkan_device(void* vkInstancePtr, void* outPhysicalDevicePtr) {
    if (g_instance == XR_NULL_HANDLE || !vkInstancePtr || !outPhysicalDevicePtr) {
        std::printf("[openxr] get_vulkan_device guard failed (inst=%p vkInstPtr=%p outPtr=%p)\n",
                    (void*)g_instance, vkInstancePtr, outPhysicalDevicePtr);
        std::fflush(stdout);
        return false;
    }
    if (g_system_id == XR_NULL_SYSTEM_ID) {
        XrSystemGetInfo sysInfo{XR_TYPE_SYSTEM_GET_INFO};
        sysInfo.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
        XrResult sysRes = xrGetSystem(g_instance, &sysInfo, &g_system_id);
        if (XR_FAILED(sysRes) || g_system_id == XR_NULL_SYSTEM_ID) {
            std::printf("[openxr] xrGetSystem(HMD) failed in get_vulkan_device: %d\n", static_cast<int>(sysRes));
            std::fflush(stdout);
            return false;
        }
    }
    VkInstance vkInstance = *reinterpret_cast<VkInstance*>(vkInstancePtr);
    VkPhysicalDevice* outDev = reinterpret_cast<VkPhysicalDevice*>(outPhysicalDevicePtr);
    *outDev = VK_NULL_HANDLE;

    PFN_xrGetVulkanGraphicsDevice2KHR pfnDev2 = nullptr;
    XrResult rProc2 = xrGetInstanceProcAddr(g_instance, "xrGetVulkanGraphicsDevice2KHR", reinterpret_cast<PFN_xrVoidFunction*>(&pfnDev2));
    XrResult rDev2 = XR_ERROR_FUNCTION_UNSUPPORTED;
    if (XR_SUCCEEDED(rProc2) && pfnDev2) {
        XrVulkanGraphicsDeviceGetInfoKHR info{XR_TYPE_VULKAN_GRAPHICS_DEVICE_GET_INFO_KHR};
        info.systemId = g_system_id;
        info.vulkanInstance = vkInstance;
        rDev2 = pfnDev2(g_instance, &info, outDev);
        if (XR_SUCCEEDED(rDev2) && *outDev != VK_NULL_HANDLE) {
            std::printf("[openxr] get_vulkan_device2 ok (phys=%p)\n", (void*)*outDev);
            std::fflush(stdout);
            return true;
        }
    }

    PFN_xrGetVulkanGraphicsDeviceKHR pfnDev1 = nullptr;
    XrResult rProc1 = xrGetInstanceProcAddr(g_instance, "xrGetVulkanGraphicsDeviceKHR", reinterpret_cast<PFN_xrVoidFunction*>(&pfnDev1));
    XrResult rDev1 = XR_ERROR_FUNCTION_UNSUPPORTED;
    if (XR_SUCCEEDED(rProc1) && pfnDev1) {
        rDev1 = pfnDev1(g_instance, g_system_id, vkInstance, outDev);
        if (XR_SUCCEEDED(rDev1) && *outDev != VK_NULL_HANDLE) {
            std::printf("[openxr] get_vulkan_device1 ok (phys=%p)\n", (void*)*outDev);
            std::fflush(stdout);
            return true;
        }
    }
    std::printf("[openxr] get_vulkan_device failed (vkInst=%p sys=%llu proc2=%d r2=%d proc1=%d r1=%d phys=%p)\n",
                (void*)vkInstance, (unsigned long long)g_system_id,
                (int)rProc2, (int)rDev2, (int)rProc1, (int)rDev1, (void*)*outDev);
    std::fflush(stdout);
    return false;
}
extern "C" bool kz_openxr_create_vulkan_instance(const void* vkCreateInfoPtr, void* outVkInstancePtr, int32_t* outVkResult) {
    if (g_instance == XR_NULL_HANDLE || g_system_id == XR_NULL_SYSTEM_ID || !vkCreateInfoPtr || !outVkInstancePtr) {
        return false;
    }
    PFN_xrCreateVulkanInstanceKHR pfnCreate = nullptr;
    XrResult rProc = xrGetInstanceProcAddr(g_instance, "xrCreateVulkanInstanceKHR", reinterpret_cast<PFN_xrVoidFunction*>(&pfnCreate));
    if (XR_FAILED(rProc) || !pfnCreate) {
        std::printf("[openxr] xrCreateVulkanInstanceKHR unavailable: %d\n", (int)rProc);
        std::fflush(stdout);
        return false;
    }
    XrVulkanInstanceCreateInfoKHR info{XR_TYPE_VULKAN_INSTANCE_CREATE_INFO_KHR};
    info.systemId = g_system_id;
    info.createFlags = 0;
    info.pfnGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(vkGetInstanceProcAddr);
    info.vulkanCreateInfo = reinterpret_cast<const VkInstanceCreateInfo*>(vkCreateInfoPtr);
    info.vulkanAllocator = nullptr;

    VkInstance inst = VK_NULL_HANDLE;
    VkResult vkRes = VK_ERROR_INITIALIZATION_FAILED;
    XrResult xrRes = pfnCreate(g_instance, &info, &inst, &vkRes);
    if (outVkResult) *outVkResult = static_cast<int32_t>(vkRes);
    if (XR_FAILED(xrRes) || vkRes != VK_SUCCESS || inst == VK_NULL_HANDLE) {
        std::printf("[openxr] xrCreateVulkanInstanceKHR failed: xr=%d vk=%d inst=%p\n", (int)xrRes, (int)vkRes, (void*)inst);
        std::fflush(stdout);
        return false;
    }
    *reinterpret_cast<VkInstance*>(outVkInstancePtr) = inst;
    std::printf("[openxr] xrCreateVulkanInstanceKHR ok (inst=%p)\n", (void*)inst);
    std::fflush(stdout);
    return true;
}
extern "C" bool kz_openxr_create_vulkan_device(void* vkPhysicalDevicePtr, const void* vkDeviceCreateInfoPtr, void* outVkDevicePtr, int32_t* outVkResult) {
    if (g_instance == XR_NULL_HANDLE || g_system_id == XR_NULL_SYSTEM_ID || !vkPhysicalDevicePtr || !vkDeviceCreateInfoPtr || !outVkDevicePtr) {
        return false;
    }
    PFN_xrCreateVulkanDeviceKHR pfnCreate = nullptr;
    XrResult rProc = xrGetInstanceProcAddr(g_instance, "xrCreateVulkanDeviceKHR", reinterpret_cast<PFN_xrVoidFunction*>(&pfnCreate));
    if (XR_FAILED(rProc) || !pfnCreate) {
        std::printf("[openxr] xrCreateVulkanDeviceKHR unavailable: %d\n", (int)rProc);
        std::fflush(stdout);
        return false;
    }
    XrVulkanDeviceCreateInfoKHR info{XR_TYPE_VULKAN_DEVICE_CREATE_INFO_KHR};
    info.systemId = g_system_id;
    info.createFlags = 0;
    info.pfnGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(vkGetInstanceProcAddr);
    info.vulkanPhysicalDevice = *reinterpret_cast<VkPhysicalDevice*>(vkPhysicalDevicePtr);
    info.vulkanCreateInfo = reinterpret_cast<const VkDeviceCreateInfo*>(vkDeviceCreateInfoPtr);
    info.vulkanAllocator = nullptr;

    VkDevice dev = VK_NULL_HANDLE;
    VkResult vkRes = VK_ERROR_INITIALIZATION_FAILED;
    XrResult xrRes = pfnCreate(g_instance, &info, &dev, &vkRes);
    if (outVkResult) *outVkResult = static_cast<int32_t>(vkRes);
    if (XR_FAILED(xrRes) || vkRes != VK_SUCCESS || dev == VK_NULL_HANDLE) {
        std::printf("[openxr] xrCreateVulkanDeviceKHR failed: xr=%d vk=%d dev=%p\n", (int)xrRes, (int)vkRes, (void*)dev);
        std::fflush(stdout);
        return false;
    }
    *reinterpret_cast<VkDevice*>(outVkDevicePtr) = dev;
    std::printf("[openxr] xrCreateVulkanDeviceKHR ok (dev=%p)\n", (void*)dev);
    std::fflush(stdout);
    return true;
}
extern "C" void kz_openxr_append_vulkan_instance_extensions(void* outVecPtr) {
    if (g_instance == XR_NULL_HANDLE || g_system_id == XR_NULL_SYSTEM_ID || !outVecPtr) {
        std::printf("[openxr] append_vk_inst_exts skipped (inst=%p sys=%llu out=%p)\n",
                    (void*)g_instance, (unsigned long long)g_system_id, outVecPtr);
        std::fflush(stdout);
        return;
    }
    auto* outExts = reinterpret_cast<std::vector<std::string>*>(outVecPtr);
    PFN_xrGetVulkanInstanceExtensionsKHR pfnInst = nullptr;
    XrResult rProc = xrGetInstanceProcAddr(g_instance, "xrGetVulkanInstanceExtensionsKHR", reinterpret_cast<PFN_xrVoidFunction*>(&pfnInst));
    if (XR_FAILED(rProc) || !pfnInst) {
        std::printf("[openxr] append_vk_inst_exts proc failed: %d\n", (int)rProc);
        std::fflush(stdout);
        return;
    }
    uint32_t cap = 0;
    XrResult rCap = pfnInst(g_instance, g_system_id, 0, &cap, nullptr);
    if (XR_FAILED(rCap) || cap == 0) {
        std::printf("[openxr] append_vk_inst_exts cap failed: res=%d cap=%u\n", (int)rCap, cap);
        std::fflush(stdout);
        return;
    }
    std::string buf(cap, '\0');
    XrResult rBuf = pfnInst(g_instance, g_system_id, cap, &cap, buf.data());
    std::printf("[openxr] append_vk_inst_exts res=%d cap=%u exts=%s\n", (int)rBuf, cap, buf.c_str());
    std::fflush(stdout);
    if (XR_FAILED(rBuf)) return;
    size_t start = 0;
    while (start < buf.size()) {
        size_t end = buf.find(' ', start);
        if (end == std::string::npos) end = buf.size();
        if (end > start) outExts->emplace_back(buf.substr(start, end - start));
        start = end + 1;
    }
}
extern "C" void kz_openxr_log_vulkan_extensions(void* vkInstancePtr, void* vkPhysicalDevicePtr) {
    if (g_instance == XR_NULL_HANDLE || g_system_id == XR_NULL_SYSTEM_ID || !vkInstancePtr || !vkPhysicalDevicePtr) {
        std::printf("[openxr] log_vulkan_extensions skipped (inst=%p sys=%llu vkInst=%p vkPhys=%p)\n",
                    (void*)g_instance, (unsigned long long)g_system_id, vkInstancePtr, vkPhysicalDevicePtr);
        std::fflush(stdout);
        return;
    }
    VkInstance vkInst = *reinterpret_cast<VkInstance*>(vkInstancePtr);
    VkPhysicalDevice vkPhys = *reinterpret_cast<VkPhysicalDevice*>(vkPhysicalDevicePtr);
    PFN_xrGetVulkanInstanceExtensionsKHR pfnInst = nullptr;
    XrResult rProcInst = xrGetInstanceProcAddr(g_instance, "xrGetVulkanInstanceExtensionsKHR", reinterpret_cast<PFN_xrVoidFunction*>(&pfnInst));
    if (XR_SUCCEEDED(rProcInst) && pfnInst) {
        uint32_t cap = 0;
        XrResult rCap = pfnInst(g_instance, g_system_id, 0, &cap, nullptr);
        std::printf("[openxr] inst ext query: proc=%d capRes=%d cap=%u\n", (int)rProcInst, (int)rCap, cap);
        if (XR_SUCCEEDED(rCap) && cap > 0) {
            std::vector<char> buf(cap, '\0');
            XrResult rBuf = pfnInst(g_instance, g_system_id, cap, &cap, buf.data());
            std::printf("[openxr] req vk inst exts (res=%d): %s\n", (int)rBuf, buf.data());
        }
    } else {
        std::printf("[openxr] xrGetVulkanInstanceExtensionsKHR unavailable: proc=%d fn=%p\n", (int)rProcInst, (void*)pfnInst);
    }
    PFN_xrGetVulkanDeviceExtensionsKHR pfnDev = nullptr;
    XrResult rProcDev = xrGetInstanceProcAddr(g_instance, "xrGetVulkanDeviceExtensionsKHR", reinterpret_cast<PFN_xrVoidFunction*>(&pfnDev));
    if (XR_SUCCEEDED(rProcDev) && pfnDev) {
        uint32_t cap = 0;
        XrResult rCap = pfnDev(g_instance, g_system_id, 0, &cap, nullptr);
        std::printf("[openxr] dev ext query: proc=%d capRes=%d cap=%u\n", (int)rProcDev, (int)rCap, cap);
        if (XR_SUCCEEDED(rCap) && cap > 0) {
            std::vector<char> buf(cap, '\0');
            XrResult rBuf = pfnDev(g_instance, g_system_id, cap, &cap, buf.data());
            std::printf("[openxr] req vk dev exts (res=%d): %s\n", (int)rBuf, buf.data());
        }
    } else {
        std::printf("[openxr] xrGetVulkanDeviceExtensionsKHR unavailable: proc=%d fn=%p\n", (int)rProcDev, (void*)pfnDev);
    }
    (void)vkInst;
    (void)vkPhys;
    std::fflush(stdout);
}
