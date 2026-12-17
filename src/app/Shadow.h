/*============================================================
*	@file	 : Shadow.h
*	@brief	 : シャドウ
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/08/15
*	@updated : 2026/12/16
*============================================================*/
#pragma once

#include "GameObject.h"

/*------------------------------------------------------------
	前方宣言
------------------------------------------------------------*/
class SpriteRenderer;

/*============================================================
*	@class	: Shadow
*	@brief	: シャドウ
*============================================================*/
class Shadow: public GameObject
{
private:
	SpriteRenderer* _mRenderer{ nullptr };

public:
	Shadow() = default;

	void Initialize() override;
	void Finalize() override;
	void Update(double deltaTime) override;
	void Draw() const override;

	void SetAlpha(const float& alpha);
};