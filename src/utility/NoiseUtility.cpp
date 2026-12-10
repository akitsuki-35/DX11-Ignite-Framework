/*============================================================
*	@file	 : NoiseUtility.cpp
*	@brief	 : ランダム数値関連ユーティリティ
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/12/10
*	@updated : 2026/12/10
*============================================================*/
#include "NoiseUtility.h"
#include <cmath>
#include <cstdint>

float Utility::Noise::PerlinNoise(float x)
{
    // 格子点
    int x0 = static_cast<int>(std::floor(x));
    int x1 = x0 + 1;

    // 格子内の位置
    float t = x - static_cast<float>(x0);

    // 5次補間
    float u = t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);

    // 格子点ごとの勾配を決定
    auto Gradient = [](int x) -> float{
            uint32_t h = static_cast<uint32_t>(x);
            h ^= h >> 16;
            h *= 0x7feb352dU;
            h ^= h >> 15;
            h *= 0x846ca68bU;
            h ^= h >> 16;

            return (h & 1U) ? 1.0f : -1.0f;
        };

    // 格子点からの距離と勾配の内積
    float n0 = Gradient(x0) * t;
    float n1 = Gradient(x1) * (t - 1.0f);

    // 滑らかに補間
    return n0 + (n1 - n0) * u;
}
