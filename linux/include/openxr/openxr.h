#pragma once
#include <stdint.h>
typedef uint64_t XrInstance;
typedef uint64_t XrSystemId;
typedef uint64_t XrSession;
typedef uint64_t XrSpace;
typedef uint64_t XrSwapchain;
typedef int32_t XrResult;
typedef int32_t XrStructureType;
typedef enum XrSessionState { XR_SESSION_STATE_UNKNOWN = 0 } XrSessionState;
typedef struct XrSwapchainImageVulkanKHR { XrStructureType type; void* next; void* image; } XrSwapchainImageVulkanKHR;
typedef struct XrFrameState { XrStructureType type; void* next; int64_t predictedDisplayTime; int64_t predictedDisplayPeriod; int32_t shouldRender; } XrFrameState;
typedef struct XrExtensionProperties { XrStructureType type; void* next; char extensionName[128]; uint32_t extensionVersion; } XrExtensionProperties;
#define XR_NULL_HANDLE 0ULL
#define XR_NULL_SYSTEM_ID 0ULL
#define XR_TYPE_FRAME_STATE 44
#define XR_FAILED(x) ((x) < 0)
static inline XrResult xrEnumerateInstanceExtensionProperties(const char*, uint32_t, uint32_t* n, XrExtensionProperties*) { if (n) *n = 0; return 0; }
