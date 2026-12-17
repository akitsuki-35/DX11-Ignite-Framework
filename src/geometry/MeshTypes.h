/*============================================================
*	@file	 : MeshTypes.h
*	@brief	 : メッシュタイプ管理
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/07/26
*	@updated : 2026/12/16
*============================================================*/
#pragma once

#include "Elements.h"
#include <array>
#include <cstdint>
#include <vector>

/*============================================================
*	@namespace	: MeshType
*	@brief		: メッシュタイプのユーティリティ定義
*============================================================*/
namespace MeshType {
/*--------------------------------------------------
	板ポリゴン
----------------------------------------------------*/
	namespace Plane {
		// メッシュピボット列挙体
		enum class Pivot : uint8_t
		{
			Center,
			CenterTop,
			CenterBottom,
			LeftTop,
			LeftBottom,
			RightTop,
			RightBottom,
			
			Count
		};

		// メッシュ方向列挙体
		enum class Axis  : uint8_t
		{
			XY,
			XZ,
			YZ,
			
			Count
		};

		// 初期化用構造体
		struct DESC
		{
			Pivot Pivot{ Pivot::Center };
			Axis Axis{ Axis::XZ };
			uint32_t Divisions{ 0 };
		};

		// 頂点データ
		struct DATA
		{
			std::vector<Element::VERTEX3D> Vertices{};
			std::vector<uint32_t> Indices{};
		};

		// 板ポリゴン生成
		DATA Create(const DESC& desc);
	}

/*--------------------------------------------------
	凹凸地形
----------------------------------------------------*/
	namespace Unevenness {
		// 初期化用構造体
		struct DESC
		{
			// 縦・横の頂点数
			uint32_t Row{ 10 };
			uint32_t Column{ 10 };

			// メッシュの縦幅・横幅
			float Width{ 10.0f };
			float Depth{ 10.0f };

			// 高低差
			float Height{ 1.0f };

			// 凹凸の間隔
			float Frequency{ 0.5f };
		};

		// 地形データ
		struct DATA
		{
			std::vector<Element::VERTEX3D> Vertices{};
			std::vector<uint32_t> Indices{};
		};

		// 凹凸地形生成
		DATA Create(const DESC& desc);

		// 指定したXZ座標のYを取得
		bool GetHeight(const DESC& desc, float x, float z, float& height);
	}

/*--------------------------------------------------
	リング
----------------------------------------------------*/
	namespace Ring {
		struct DESC
		{
			float Radius{ 20.0f };
			float Width{ 0.1f };
			uint32_t Segments{ 64 };
			DirectX::XMFLOAT4 Diffuse{ 1.0f, 1.0f, 1.0f, 1.0f };
		};

		struct DATA
		{
			std::vector<Element::VERTEX3D> Vertices{};
			std::vector<uint32_t> Indices{};
		};

		DATA Create(const DESC& desc);
	}
}