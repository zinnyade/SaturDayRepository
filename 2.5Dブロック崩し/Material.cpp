#include "Material.h"
Material::Material()
{
	Initialize();
}

void Material::Initialize()
{
	material = {};
	material.Diffuse = GetColorF(1.0f, 1.0f, 1.0f,1.0f);
	material.Ambient = GetColorF(0.5f, 0.5f, 0.5f, 1.0f);
	material.Specular = GetColorF(1.0f, 1.0f, 1.0f, 1.0f);
	material.Emissive = GetColorF(0.0f, 0.0f, 0.0f, 1.0f);
	material.Power = 20.0f;
}

void Material::Apply() const
{
	SetMaterialParam(material);
}

void Material::SetDiffuse(float r, float g, float b)
{
	material.Diffuse = GetColorF(r, g, b, 1.0f);
}

void Material::SetAmbient(float r, float g, float b)
{
	material.Ambient = GetColorF(r, g, b, 1.0f);
}

void Material::SetSpecular(float r, float g, float b)
{
	material.Specular = GetColorF(r, g, b, 1.0f);
}

void Material::SetEmissive(float r, float g, float b)
{
	material.Emissive = GetColorF(r, g, b, 1.0f);
}

void Material::SetPower(float power)
{
	material.Power = power;
}