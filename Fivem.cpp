// language: C++, file: Fivem.cpp
// Replaces CameraMove. Also corrects the vertical offset between perspectives,
// which the old body ignored by writing one value into both.
#include "../FivemSDK/Fivem.hpp"
#include <string>

void CheatLog(const char* msg);

#include "cam_guard.hpp"

using namespace Cheat;

static Cheat::Cam::Guard g_cam_guard;

void CFiveFramework::CameraMove(Vector3D WorldPosition, int SmoothHorizontal, int SmoothVertical)
{
    auto FollowPedCamera = pCamGameplayDirector ? pCamGameplayDirector->GetFollowPedCamera() : nullptr;
    if (!FollowPedCamera)
        return;

    Vector3D crosspos = FollowPedCamera->GetCrosshairPosition();
    Vector3D ViewAngles = FollowPedCamera->GetViewAngles();

    Vector3D Direction = WorldPosition - crosspos;
    const float Distance = Direction.Length();
    if (Distance < 0.001f)
        return;

    Vector3D AimAngles = { Direction.x / Distance, Direction.y / Distance, Direction.z / Distance };
    Vector3D CamDelta = AimAngles - ViewAngles;

    Vector3D FinalAngles = ViewAngles;
    if (SmoothHorizontal > 0) {
        FinalAngles.x += CamDelta.x / (float)SmoothHorizontal;
        FinalAngles.y += CamDelta.y / (float)SmoothHorizontal;
    }
    else {
        FinalAngles.x += CamDelta.x;
        FinalAngles.y += CamDelta.y;
    }
    if (SmoothVertical > 0) {
        FinalAngles.z += CamDelta.z / (float)SmoothVertical;
    }
    else {
        FinalAngles.z += CamDelta.z;
    }

    // Third person sits at a different pitch: carry the live difference instead of
    // reusing the first-person value (the old body aimed high in third person).
    Vector3D ThirdAngles = FinalAngles;
    ThirdAngles.z -= (ViewAngles.z - FollowPedCamera->GetThirdpersonViewAngles().z);

    const char* reason = "";
    if (!g_cam_guard.apply((uint64_t)FollowPedCamera, FinalAngles, ThirdAngles, &reason))
    {
        static DWORD lastLog = 0;
        if (GetTickCount() - lastLog > 1000)
        {
            lastLog = GetTickCount();
            CheatLog((std::string("aim: ") + reason).c_str());
        }
    }
}