// Source exposure: mixed (names from the community PDB table; the pinned image listing).
// Code origin: original; written from the listing and community PDB names.
// Adapted bodies: none
// 0x8fd4e0 ThirdPersonState::End
#include "ThirdPersonState_8fd920.h"

// Leaves third-person mode: restores the free-rotation offsets, detaches the camera from the
// controls, releases the animated camera object and clears the transition offset.
void ThirdPersonState::End()
{
    if (!stateNotActive) {
        unkD4 = g_freeRotationDefault[0];
        unkD8 = g_freeRotationDefault[1];
    }
    else {
        stateNotActive = false;
    }

    if (g_someUnk) {
        if (Function7af690(g_someUnk, animationRotation)) {
            Function7af3e0(g_someUnk, animationRotation);
        }
    }

    NiPointer* const held = &unkA0;
    if (held->ptr) {
        *held = nullptr;
    }

    unkCC = 0;
}
