#pragma once
#include <cstdint>
#include <cstddef>

typedef void* PHIDP_PREPARSED_DATA;
typedef int32_t NTSTATUS;
#ifndef HIDP_STATUS_SUCCESS
#define HIDP_STATUS_SUCCESS 0x00110000
#endif

typedef struct _HIDD_ATTRIBUTES {
    uint32_t Size;
    uint16_t VendorID;
    uint16_t ProductID;
    uint16_t VersionNumber;
} HIDD_ATTRIBUTES, *PHIDD_ATTRIBUTES;

typedef struct _HIDP_CAPS {
    uint16_t Usage;
    uint16_t UsagePage;
    uint16_t InputReportByteLength;
    uint16_t OutputReportByteLength;
    uint16_t FeatureReportByteLength;
    uint16_t Reserved[17];
    uint16_t NumberLinkCollectionNodes;
    uint16_t NumberInputButtonCaps;
    uint16_t NumberInputValueCaps;
    uint16_t NumberInputDataIndices;
    uint16_t NumberOutputButtonCaps;
    uint16_t NumberOutputValueCaps;
    uint16_t NumberOutputDataIndices;
    uint16_t NumberFeatureButtonCaps;
    uint16_t NumberFeatureValueCaps;
    uint16_t NumberFeatureDataIndices;
} HIDP_CAPS, *PHIDP_CAPS;

static inline int HidD_GetAttributes(void*, PHIDD_ATTRIBUTES a) {
    if (a) { a->VendorID = 0; a->ProductID = 0; a->VersionNumber = 0; }
    return 0;
}
static inline int HidD_GetPreparsedData(void*, PHIDP_PREPARSED_DATA* p) {
    if (p) *p = nullptr;
    return 0;
}
static inline int HidD_FreePreparsedData(PHIDP_PREPARSED_DATA) { return 1; }
static inline NTSTATUS HidP_GetCaps(PHIDP_PREPARSED_DATA, PHIDP_CAPS) { return -1; }
