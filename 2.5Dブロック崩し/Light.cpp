#include "Light.h"
#include "DxLib.h"

void Light::Initialize() const
{
	// 3Dモデルの前後関係を正しく描画するためのZバッファを有効にする
	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);

	//ライティングを有効にし、全体を明るくする
	SetUseLighting(TRUE);
	SetLightEnable(TRUE);
	SetGlobalAmbientLight(GetColorF(0.8f, 0.8f, 0.8f, 1.0f));
}