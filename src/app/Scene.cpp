/*============================================================
*	@file	 : Scene.cpp
*	@brief	 : シーン基底クラス
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/08/15
*	@updated : 2026/12/07
*============================================================*/
#include "Scene.h"
#include "DeviceManager.h"
#include "BufferManager.h"
#include "D3D11Config.h"
#include "Camera.h"
#include <algorithm>

void Scene::Finalize()
{
	for (const auto& obj : _mGameObjects) {
		obj->Finalize();
	}

	_mGameObjects.clear();
}

void Scene::Update(double deltaTime)
{
	// ポーズ中は処理しない
	if (mPause) return;

	for (const auto& obj : _mGameObjects) {
		obj->Update(deltaTime);
	}

	// ヒットストップ中はオブジェクトを削除しない
	if (!mHitStop) {
		// ゲームオブジェクト削除
		_mGameObjects.remove_if([](const auto& object) {
			return object->Destroy();
			});
	}
}

void Scene::Draw() const
{
	// 初期処理
	LayerQueue layerQueue{};
	drawBegin(layerQueue);

	// レイヤー順に描画
	drawObjects(layerQueue, false);
	drawObjects(layerQueue, true);
}

void Scene::Draw(const bool& ui) const
{
	// 初期処理
	LayerQueue layerQueue{};
	drawBegin(layerQueue);

	// 描画
	if (!ui) {
		drawObjects(layerQueue, false);
	}
	else {
		drawObjects(layerQueue, true);
	}
}

void Scene::drawBegin(Scene::LayerQueue& layerQueue) const
{
	D3D11::DeviceManager::getInstance().SetSamplerState(D3D11::RenderState::Sampler::Anisotropic);

	// オブジェクトを収集してソート
	collectObjects(layerQueue);
	sort(layerQueue);

	// ライトをセット
	D3D11::BufferManager::getInstance().SetLight(mLight);
}

void Scene::drawObjects(const LayerQueue& layerQueue, const bool& ui) const
{
	auto& dm = D3D11::DeviceManager::getInstance();

	// ライトをセット
	D3D11::BufferManager::getInstance().SetLight(mLight);

	// レイヤー順に描画
	for (size_t layer = 0; layer < LAYER; layer++) {
		// フラグがオンならUIだけを、オフならUI以外を描画
		if ((layer == static_cast<size_t>(Layer::UI)) != ui) {
			continue;
		}

		// レイヤー別の深度ステート
		if (layer == static_cast<size_t>(Layer::World)) {
			dm.SetDepthStencilState(D3D11::RenderState::Depth::Enable);
		}
		else if (layer == static_cast<size_t>(Layer::Alpha)) {
			dm.SetDepthStencilState(D3D11::RenderState::Depth::TestOnly);
		}
		else if (layer == static_cast<size_t>(Layer::UI)) {
			dm.SetDepthStencilState(D3D11::RenderState::Depth::Disable);
		}

		for (auto* obj : layerQueue[layer]) {
			obj->Draw();
		}

		// 深度ステートを有効に戻す
		dm.SetDepthStencilState(D3D11::RenderState::Depth::Enable);
	}
}

void Scene::collectObjects(LayerQueue& layerQueue) const
{
	// レイヤー別にオブジェクトを詰める
	for (const auto& obj : _mGameObjects) {
		if (auto* renderer = obj->GetComponent<Renderer>()) {
			size_t layer = static_cast<size_t>(renderer->GetSortKey().layer);
			layerQueue[layer].push_back(obj.get());
		}
	}
}

void Scene::sort(LayerQueue& layerQueue) const
{
	// Zソート処理
	// 2Dオブジェクトには適用しない
	auto camera = GetGameObject<Camera>();
	if (camera) {
		Vector3 forward = camera->GetForward();
		Vector3 position = camera->GetTransform().GetPosition();
		for (size_t layer = 0; layer < LAYER; layer++) {
			if (layer == static_cast<size_t>(Layer::UI)) {
				continue;
			}

			for (auto* obj : layerQueue[layer]) {
				auto* renderer = obj->GetComponent<Renderer>();
				renderer->CalcCameraZ(position, forward);
			}

			std::stable_sort(layerQueue[layer].begin(), layerQueue[layer].end(),
				[](GameObject* a, GameObject* b) {
					return a->GetComponent<Renderer>()->GetSortKey().Zdepth >
						b->GetComponent<Renderer>()->GetSortKey().Zdepth; });
		}

		// カメラ行列セット
		camera->CalcProjection();
		camera->SetMatrix();
	}
}

#ifndef NDEBUG
void Scene::Debug()
{
	// デバッグ表示を描画
	for (const auto& obj : _mGameObjects) {
		obj->Debug();
	}
}
#endif