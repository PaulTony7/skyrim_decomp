// Source exposure: mixed (names from the community PDB table; the pinned image listing).
// Code origin: original; written from the listing and community PDB names.
// ThirdPersonState, ThirdPersonState::sub_14084F780, ThirdPersonState::End: CRASHLOGGER_PDB(59818@2026.10.24)
// gDefaultZoomOffset, unk00, savedPosX, savedPosY, savedPosZ, posX, posY, posZ, currentZoomOffset, targetZoomOffset, unk7C, savedZoomOffset: GUESS
// unk20, unkA0, unkC0, unkCC, unkD0, unkD4, unkD8, freeRotationIterMoved, stateNotActive, g_someUnk, g_freeRotationDefault, Function7af690, Function7af3e0: GUESS(low); members and globals the End body uses
// NiAVObject, NiPointer: GUESS(low); stand-ins for the reference-counted camera object at 0xA0
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

extern float gDefaultZoomOffset;
extern float g_freeRotationDefault[2];  // the pair End copies at 0xD4 and 0xD8
extern void* g_someUnk;  // GUESS(low); the global the End body checks before detaching

class NiAVObject
{
public:
    virtual void DeleteThis();  // slot 01 (the release calls vtable offset 8)
};

class NiPointer
{
public:
    NiPointer() : ptr(nullptr) {}
    NiPointer(const NiPointer& a_other) : ptr(a_other.ptr)
    {
        if (ptr) {
            _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(reinterpret_cast<char*>(ptr) + 0x8), 1);
        }
    }
    explicit NiPointer(NiAVObject* a_ptr) : ptr(a_ptr) {}

    NiPointer& operator=(NiAVObject* a_ptr)
    {
        NiAVObject* const previous = ptr;
        ptr = a_ptr;
        if (previous) {
            if (_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(reinterpret_cast<char*>(previous) + 0x8), -1) == 1) {
                previous->DeleteThis();
            }
        }
        return *this;
    }

    NiAVObject* ptr;
};

bool Function7af690(void* a_owner, void* a_key);  // GUESS(low); callee at 0x7af690
void Function7af3e0(void* a_owner, void* a_key);  // GUESS(low); callee at 0x7af3e0

class ThirdPersonState
{
public:
    void sub_14084F780(bool a_keepCurrentZoom, bool a_resetSavedZoom);
    void End();

    std::uint8_t unk00[0x20];
    std::uint8_t animationRotation[4];  // 20
    std::uint8_t unk24[0x5C - 0x24];
    float savedPosX;
    float savedPosY;
    float savedPosZ;
    float posX;
    float posY;
    float posZ;
    float currentZoomOffset;
    float targetZoomOffset;
    std::uint8_t unk7C[0x8];
    float savedZoomOffset;
    std::uint8_t unk88[0xA0 - 0x88];
    NiPointer unkA0;  // A0
    std::uint8_t unkA8[0xC0 - 0xA8];
    std::uint64_t unkC0;  // C0
    std::uint8_t unkC8[0xCC - 0xC8];
    std::uint32_t unkCC;  // CC
    std::uint32_t unkD0;  // D0
    float unkD4;  // D4
    float unkD8;  // D8
    bool freeRotationIterMoved;  // DC
    std::uint8_t unkDD[0xDF - 0xDD];  // DD
    bool stateNotActive;         // DF
};

static_assert(offsetof(ThirdPersonState, savedPosX) == 0x5C, "savedPosX offset");
static_assert(offsetof(ThirdPersonState, posX) == 0x68, "posX offset");
static_assert(offsetof(ThirdPersonState, currentZoomOffset) == 0x74, "currentZoomOffset offset");
static_assert(offsetof(ThirdPersonState, targetZoomOffset) == 0x78, "targetZoomOffset offset");
static_assert(offsetof(ThirdPersonState, savedZoomOffset) == 0x84, "savedZoomOffset offset");
static_assert(offsetof(ThirdPersonState, unkCC) == 0xCC, "unkCC offset");
static_assert(offsetof(ThirdPersonState, stateNotActive) == 0xDF, "stateNotActive offset");
