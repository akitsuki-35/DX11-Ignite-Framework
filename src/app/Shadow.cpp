/*============================================================
*	@file	 : Shadow.cpp
*	@brief	 : シャドウ
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/08/15
*	@updated : 2026/12/16
*============================================================*/
#include "Shadow.h"
#include "SpriteRenderer.h"
#include "MeshTypes.h"

using namespace MeshType;

void Shadow::Initialize()
{
	_mRenderer = AddComponent<SpriteRenderer>(this);

	_mRenderer->GetMesh().CreatePlane(Plane::Pivot::Center, Plane::Axis::XZ);
	mTransform.SetScale({ 3.0f, 3.0f, 3.0f });

	_mRenderer->LoadTexture("assets\\textures\\shadow.png")->LoadShader("Unlit")->SetLayer(Layer::Alpha)->SetBlendState(Blend::Multiply);
	
	GameObject::Initialize();
}

void Shadow::Finalize()
{
	GameObject::Finalize();
}

void Shadow::Update(double deltaTime)
{
	GameObject::Update(deltaTime);
}

void Shadow::Draw() const
{
	GameObject::Draw();
}

void Shadow::SetAlpha(const float& alpha)
{
	_mRenderer->SetAlpha(alpha);
}