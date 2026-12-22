/*============================================================
*	@file	 : Scene.h
*	@brief	 : シーン基底クラス
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2025/09/17
*	@updated : 2026/12/10
*============================================================*/
#pragma once

#include "GameObject.h"
#include "Elements.h"
#include "Renderer.h"
#include <array>
#include <list>
#include <vector>
#include <memory>

/*============================================================
*	@class	: Scene
*	@brief	: シーン基底クラス
*============================================================*/
class Scene
{
protected:
	// ゲームオブジェクト配列
	static inline std::list<std::unique_ptr<GameObject>> _mGameObjects{};

	// ポーズ・ヒットストップフラグ
	static inline bool mPause{ false };
	static inline bool mHitStop{ false };

	// トランジション中フラグ
	bool mTransitionWait{ false };

	// ライト
	static inline Element::LIGHT mLight{};

	// 風
	static inline Element::WIND mWind{};
	static inline bool mWindEnable{ true };

protected:
	// レイヤー別のキュー
	static constexpr size_t LAYER{ static_cast<size_t>(Layer::Count) };
	using LayerQueue = std::array<std::vector<GameObject*>, LAYER>;

public:
	virtual ~Scene() = default;

	virtual void Initialize() = 0;
	virtual void Finalize();
	virtual void Update(double deltaTime);
	virtual void Draw() const;

protected:
	void Draw(const bool& ui) const;

private:
	// 描画前処理
	void drawBegin(LayerQueue& layerQueue) const;

	// UIとUI以外を区別する描画
	void drawObjects(const LayerQueue& layerQueue, const bool& ui = false) const;

	// オブジェクト収集
	void collectObjects(LayerQueue& layerQueue) const;

	// 収集したオブジェクトをソート
	void sort(LayerQueue& layerQueue) const;

public:
#ifndef NDEBUG
	// デバッグ用
	virtual void Debug();
#endif

	// ポーズ・ヒットストップフラグ設定
	static void SetPause(const bool& isPause) { mPause = isPause; }
	static void SetHitStop(const bool& isHitStop) { mHitStop = isHitStop; };

	// ポーズ・ヒットストップフラグ取得
	static bool IsPause() { return mPause; }
	static bool IsHitStop() { return mHitStop; }

	// 風パラメータ取得
	static void SetWindEnable(const bool& isWind) { mWindEnable = isWind; }
	static bool IsWindEnable() { return mWindEnable; }
	static Element::WIND GetWind() { return mWind; }

	/*------------------------------------------------------------
		テンプレート関数
	------------------------------------------------------------*/
	// オブジェクト追加
	template <typename T, typename... Args>
	static T* AddGameObject(Args&&... args) {
		auto gameObject = std::make_unique<T>();
		gameObject->Initialize(std::forward<Args>(args)...);
		T* ptr = gameObject.get();
		_mGameObjects.push_back(std::move(gameObject));

		return ptr;
	}

	// オブジェクト取得（単体）
	template <typename T>
	static T* GetGameObject() {
		for (const auto& gameObject : _mGameObjects) {
			T* find = dynamic_cast<T*>(gameObject.get());
			if (find) return find;
		}
		return nullptr;
	}

	// オブジェクト取得（複数）
	template <typename T>
	static std::vector<T*> GetGameObjects() {
		std::vector<T*> objects{};
		for (const auto& gameObject : _mGameObjects) {
			T* find = dynamic_cast<T*>(gameObject.get());
			if (find != nullptr) {
				objects.push_back(find);
			}
		}
		return objects;
	}
};