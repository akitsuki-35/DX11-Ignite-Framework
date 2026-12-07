/*============================================================
*	@file	 : SpriteRenderer.cpp
*	@brief	 : 板ポリゴン描画コンポーネント
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/08/13
*	@updated : 2026/12/07
*============================================================*/
#include "SpriteRenderer.h"
#include "Texture.h"
#include "TextureManager.h"
#include "BufferManager.h"
#include "GameObject.h"
#include "Instancing.h"

void SpriteRenderer::Draw() const
{
	if (!_mTexture) {
        return;
    }

	Renderer::Begin();

	Bind();

	D3D11::BufferManager::getInstance().SetWorldMatrix(getWorldMatrix());

	// マテリアル設定
	Element::MATERIAL material{};
	material.Diffuse = mColor;
	material.TextureEnable = static_cast<bool>(_mTexture != nullptr);
	D3D11::BufferManager::getInstance().SetMaterial(material);

	// パラメータ設定
	D3D11::BufferManager::getInstance().SetParameter(mParameter);

	mMesh.Bind();

	// テクスチャ設定
	if (material.TextureEnable) {
		_mTexture->Bind();

		// 法線マップ
		if (_mNormalTexture) {
			_mNormalTexture->Bind(1);
		}
	}

	if (IsDrawInstanced()) {
		// インスタンスを必要に応じてGPUに転送
		if (!_mInstancing->Upload()) {
			Renderer::End();
			return;
		}

		// インスタンスデータを設定
		_mInstancing->Bind();

		// 同一スプライトをインスタンス数分描画
		mMesh.DrawInstanced(_mInstancing->GetCount());

		// SRVをクリア
		_mInstancing->Unbind();
	}
	else {
		// 通常のメッシュ描画
		mMesh.Draw();
	}

	Renderer::End();
}

DirectX::XMMATRIX SpriteRenderer::getWorldMatrix() const
{
	// ワールド行列取得
	return _mOwner->GetTransform().GetWorldMatrix();
}

SpriteRenderer* SpriteRenderer::LoadTexture(const char* fileName, bool isNormal, bool isMip)
{
	// テクスチャ読み込み
	if (!isNormal) {
		_mTexture = TextureManager::getInstance().Load(fileName, isMip);
	}
	else {
		_mNormalTexture = TextureManager::getInstance().Load(fileName, isMip);
	}

	return this;
}

SpriteRenderer* SpriteRenderer::SetTexture(Texture* texture)
{
	_mTexture = texture;
	return this;
}
