/*============================================================
*	@file	 : ModelRenderer.cpp
*	@brief	 : モデル描画コンポーネント
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/08/01
*	@updated : 2026/12/15
*============================================================*/
#include "ModelRenderer.h"
#include "Animator.h"
#include "ModelManager.h"
#include "Model.h"
#include "TextureManager.h"
#include "Texture.h"
#include "DeviceManager.h"
#include "D3D11Config.h"
#include "BufferManager.h"
#include "GameObject.h"
#include "FileUtility.h"
#include "Instancing.h"

void ModelRenderer::Draw() const
{
	if (!_mModel) return;

    Renderer::Begin();

    if (!mCulling) {
        D3D11::DeviceManager::getInstance().SetRasterizerState(D3D11::RenderState::Raster::NoCull);
    }

    Bind();

    // ワールド行列セット
	D3D11::BufferManager::getInstance().SetWorldMatrix(getWorldMatrix());

    /*------------------------------------------------------------
	    ボーン行列セット
    ------------------------------------------------------------*/
    if (_mModel->GetSkeleton().GetBoneCount() > 0) {
        // Animatorコンポーネントが存在する場合、
        // AnimatorコンポーネントのSkeletonをボーン行列に送る
        // （同一モデルの別オブジェクトが一律アニメーションになるのを防ぐ）
        auto animator = _mOwner->GetComponent<Animator>();
        if (animator) {
            D3D11::BufferManager::getInstance().SetBoneMatrices(animator->GetSkeleton());
        }
        else {
            // Animatorコンポーネントがない場合も、前回のボーン行列が参照されないよう
            // モデル自身のSkeletonを送る
            D3D11::BufferManager::getInstance().SetBoneMatrices(_mModel->GetSkeleton());
        }
    }

    // インスタンス描画使用設定
    const bool isInstanced = IsDrawInstanced();

    if (isInstanced) {
        // インスタンスを必要に応じてGPUに転送
        if (!_mInstancing->Upload()) {
            Renderer::End();
            return;
        }

        // インスタンスデータを設定
        _mInstancing->Bind();
    }

    for (auto& mesh : _mModel->mMeshes)
    {
        mesh.Bind();

        // マテリアル設定
        for (auto& subset : mesh.mSubsets)
        {
            Element::MATERIAL material{};
            material.Diffuse = _mModel->mMaterials[subset.MaterialIndex].Material.Diffuse;

            material.Diffuse.x *= mColor.x;
            material.Diffuse.y *= mColor.y;
            material.Diffuse.z *= mColor.z;
            material.Diffuse.w *= mColor.w;

            if (mTextures.Albedo || _mModel->mMaterials[subset.MaterialIndex].Material.TextureEnable) {
                // 埋め込みテクスチャまたは外部テクスチャが存在
                material.TextureEnable = true;
            }
            else {
                // 埋め込みテクスチャまたは外部テクスチャが存在しない
                material.TextureEnable = false;
            }
            
            // マテリアルのセット
            D3D11::BufferManager::getInstance().SetMaterial(material);

            // パラメータ設定
            D3D11::BufferManager::getInstance().SetParameter(mParameter);

            if (mTextures.Albedo) {
                // 外部テクスチャを使用して描画
                mTextures.Albedo->Bind();
            }
            else if (material.TextureEnable) {
                // 埋め込みテクスチャを使用して描画
                _mModel->mMaterials[subset.MaterialIndex]._Texture->Bind();
            }

            // マップテクスチャをセット
            setMapTextures();

            if (isInstanced) {
                // 同一Meshをインスタンス数分描画
                mesh.DrawInstanced(subset, _mInstancing->GetCount());
            }
            else {
                // 通常メッシュ描画
                mesh.Draw(subset);
            }
        }
    }

    if (!mCulling) {
        D3D11::DeviceManager::getInstance().SetRasterizerState(D3D11::RenderState::Raster::Solid);
    }

    Renderer::End();
}

DirectX::XMMATRIX ModelRenderer::getWorldMatrix() const
{
    // ワールド行列取得
    return _mOwner->GetTransform().GetWorldMatrix();
}

ModelRenderer* ModelRenderer::LoadModel(const char* fileName, const bool& isAnimLoad)
{
    _mModel = ModelManager::getInstance().Load(fileName, isAnimLoad);

    // モデルディレクトリ取得
    mDirectory = Utility::File::getDirectoryPath(fileName);

    return this;
}

ModelRenderer* ModelRenderer::LoadTexture(std::string textureName, TextureType type, bool isMip)
{
    // 指定タイプにテクスチャをロード
    switch (type)
    {
    case TextureType::Albedo:
        mTextures.Albedo = TextureManager::getInstance().Load(
            converttoTexturePath(textureName).c_str(), isMip);
        break;

    case TextureType::Normal:
        mTextures.Normal = TextureManager::getInstance().Load(
            converttoTexturePath(textureName).c_str(), isMip);
        break;

    case TextureType::Roughness:
        mTextures.Roughness = TextureManager::getInstance().Load(
            converttoTexturePath(textureName).c_str(), isMip);
        break;

    case TextureType::Metalness:
        mTextures.Metalness = TextureManager::getInstance().Load(
            converttoTexturePath(textureName).c_str(), isMip);
        break;

    case TextureType::Ramp:
        mTextures.Rump = TextureManager::getInstance().Load(
            converttoTexturePath(textureName).c_str(), isMip);
        break;

    default:
        break;
    }

    return this;
}

ModelRenderer* ModelRenderer::SetCulling(const bool& isCulling)
{
    mCulling = isCulling;
    return this;
}

void ModelRenderer::setMapTextures() const
{
    // 法線マップ
    if (mTextures.Normal) {
        mTextures.Normal->Bind(1);
    }

    // ざらつき
    if (mTextures.Roughness) {
        mTextures.Roughness->Bind(2);
    }

    // 金属感
    if (mTextures.Metalness) {
        mTextures.Metalness->Bind(3);
    }

    // セルシェーディング明るさ値
    if (mTextures.Rump) {
        mTextures.Rump->Bind(4);
    }
}

std::string ModelRenderer::converttoTexturePath(const std::string& textureName)
{
    // テクスチャファイル名からパスを生成

    // モデルと同ディレクトリから参照
    // モデル用テクスチャを1ディレクトリに集結するため、複数ディレクトリの参照は原則不可
    std::string texturePath = mDirectory.string() + textureName;

    return texturePath;
}