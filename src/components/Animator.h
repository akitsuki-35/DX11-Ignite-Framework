/*============================================================
*	@file	 : Animator.h
*	@brief	 : アニメーションコンポーネント
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/08/07
*	@updated : 2026/12/23
*============================================================*/
#pragma once

#include "Component.h"
#include "Animation.h"
#include "Skeleton.h"
#include "BoneTransform.h"
#include <string>
#include <unordered_map>

/*------------------------------------------------------------
	前方宣言
------------------------------------------------------------*/
class Animation;

/*============================================================
*	@class	: Animator
*	@brief	: アニメーションコンポーネント
*============================================================*/
class Animator final : public Component
{
    // アニメーション構造体
    struct ANIMATION
    {
        std::string Name{};
        Animation* _Animation{};
        double ElapsedTime{};
        double PlaySpeed{};
        bool IsLoop{ true };
    };

    // 揺れもの（スプリングボーン）
    struct SPRING
    {
        float CurrentPitch{};
        float TargetPitch{};
        float PitchVelocity{};

        float CurrentRoll{};
        float TargetRoll{};
        float RollVelocity{};

        // 前フレームの親ノード回転
        Quaternion PrevRotation{ 0.0f, 0.0f, 0.0f, 1.0f };

        // 前フレ―ムの親回転を保存済みか
        bool RotationInitialized{};
    };

private:
    // アニメーション
    ANIMATION mCurrent{};
    ANIMATION mNext{};

    // スケルトン
    // アニメーションはオブジェクトで独立して扱うため、モデルから実体をコピー
    Skeleton mSkeleton{};

    // ブレンド関連
    float mBlendWeight{};
    double mBlendTime{};
    double mBlendDuration{};

    // ノードテーブル
    std::unordered_map<std::string, std::vector<int>> mNodeTable{};

    // スプリングボーン関連
    std::vector<SPRING> mSprings{};
    Vector3 mPrevPosition{};
    bool mPositionInitialized{};

public:
    Animator(GameObject* owner);

    void Finalize() override;

    // 更新
    void Update(double deltaTime) override;

    // アニメーション読み込み
    Animator* Load(std::string keyName, const char* fileName, const bool& isSet = false);

    // アニメーションをセット
    void Set(const std::string& keyName, const bool& isLoop = true, const double& duration = 0.25, bool restart = false, const double& playSpeed = 1.00);

    // 経過時間取得
    double GetTime() const { return mCurrent.ElapsedTime; }

    // 現在アニメーションの総フレーム数を取得
    double GetDuration() const;

    // 指定アニメーションが再生中か？
    bool IsPlaying(std::string keyName) const;

    // アニメーション再生が完了したか？
    bool IsFinished(std::string keyName) const;

    // ブレンド中？
    bool IsBlending(std::string keyName) const;

    // Animatorコンポーネントが存在するオブジェクトの場合、
    // 描画時にAnimatorコンポーネントのSkeletonをボーン行列に送る
    Skeleton& GetSkeleton() { return mSkeleton; }

    // アニメーションの現在の経過時間（フレーム）を取得
    int GetCurrentFrame() const;

    // 指定ノードの座標取得
    Vector3 GetNodePosition(const std::string& nodeName) const;

    // アニメーション取得
    Animation* GetCurrentAnim() const { return mCurrent._Animation; }

private:
    // 単一アニメーションの更新
    void updateCurrent(double deltaTime);

    // ブレンドありの更新
    void updateBlend(double deltaTime);

    // 共通のアニメーションループ処理
    void looping(ANIMATION& animation);

    // モデルのスケルトンをセット
    bool setSkeleton();

    // ノード対応を解決
    void generateNodeTable(const std::string& keyName, const Animation* animation);

    // ボーン更新
    void updateBoneTransform(const Animation::CHANNEL& channel, int nodeIndex, double time);

    // ボーンアニメーション計算
    BoneTransform calculateBoneTransform(const Animation::CHANNEL& channel, double time);
    Vector3 calculatePosition(const std::vector<Animation::KEY_POSITION>& keys, double time);
    Quaternion calculateRotation(const std::vector<Animation::KEY_ROTATION>& keys, double time);
    Vector3 calculateScale(const std::vector<Animation::KEY_SCALE>& keys, double time);

    // アニメーションブレンド
    void animBlend(const double& duration);

    // スプリングボーン関連
    void initSpring();
    void updateSpring(const float& dt);

    // 指定ノードのグローバル行列取得
    const DirectX::XMFLOAT4X4* getNodeGlobalMatrix(const std::string& nodeName) const;
};