#include "Camera.h"
#include "DxLib.h"

void Camera::Initialize() const
{
	// +Yを上方向として、ゲーム全体を正面から見る固定カメラ
	SetCameraPositionAndTarget_UpVecY(
		VGet(0.0f, 0.0f, -1100.0f),
		VGet(0.0f, 0.0f, 0.0f)
	);
}