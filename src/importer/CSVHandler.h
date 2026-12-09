/*============================================================
*	@file	 : CSVHandler.h
*	@brief	 : CSVファイル入出力
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/08/21
*	@updated : 2026/12/09
*============================================================*/
#pragma once

#include "Vector2.h"
#include "Vector3.h"
#include <string>
#include <vector>
#include <tuple>
#include <type_traits>
#include <utility>
#include <DirectXMath.h>

/*============================================================
*	@class	: CSVHandler
*	@brief	: CSVファイル入出力
*============================================================*/
class CSVHandler final
{
private:
	CSVHandler() = delete;

public:
	// データ行
	using Row = std::vector<std::string>;
	
	// 行内のデータ
	using Data = std::vector<Row>;

	// ロード
	static bool Load(const char* filePath, Data& data);

	// 出力
	static bool Export(const char* filePath, const Data& data);

	// データからの数値取得
	static std::string GetString(const Row& row, size_t index, const std::string& defaultValue = "");
	static int GetInt(const Row& row, size_t index, int defaultValue = 0);
	static float GetFloat(const Row& row, size_t index, float defaultValue = 0.0f);
	static double GetDouble(const Row& row, size_t index, double defaultValue = 0.0);

	/*------------------------------------------------------------
		構造体ロード用テンプレート関数
	------------------------------------------------------------*/
	// 構造体を渡してロード
	template<class T>static bool Load(const char* filePath, T& desc) {
		Data data{};

		// CSVを文字列配列として読み込む
		if (!Load(filePath, data)) {
			return false;
		}

		// 一時オブジェクトに格納
		// 読み込み失敗時の部分的な変更を防止する
		T temp{};

		// 読み込み位置
		size_t index = 0;

		// データ読み込み
		if (!ReadDesc(data, index, temp)) {
			return false;
		}

		// CSVの行数と読み込んだメンバ数を比較
		if (index != data.size()) {
			return false;
		}

		// 全メンバの読み込みに成功した場合だけ反映
		desc = std::move(temp);

		return true;
	}

	// 構造体メンバ読み込み
	template<class T>
	static bool ReadDesc(const Data& data, size_t& index, T& desc) {
		auto members = desc.Members();

		bool result = true;

		std::apply([&](auto&... member) {
			((result = result && ReadMember(data, index, member)), ...);
			}, members);

		return result;
	}

	// メンバ単位の読み込み
	template<class T>
	static bool ReadMember(const Data& data, size_t& index, T& value) {
		if constexpr (HasMembers<T>::value) {
			// ネスト構造体
			return ReadDesc(data, index, value);
		}
		else {
			// 通常のメンバ
			if (index >= data.size()) {
				return false;
			}

			return Read(data[index++], value);
		}
	}

	// 構造体メンバの型ごとの実データ読み込み
	// 渡された型で判別する
	template<class T>
	static bool Read(const Row& row, T& value) {
		// std::string
		if constexpr (std::is_same_v<T, std::string>) {
			value = GetString(row, 1);
		}

		// int
		else if constexpr (std::is_same_v<T, int>) {
			value = GetInt(row, 1);
		}

		// float
		else if constexpr (std::is_same_v<T, float>) {
			value = GetFloat(row, 1);
		}

		// double
		else if constexpr (std::is_same_v<T, double>) {
			value = GetDouble(row, 1);
		}

		// bool
		else if constexpr (std::is_same_v<T, bool>) {
			if (row.size() < 2) return false;

			if (row[1] == "true" || row[1] == "TRUE" || row[1] == "1") {
				value = true;
			}
			else if (row[1] == "false" || row[1] == "FALSE" || row[1] == "0") {
				value = false;
			}
			else {
				return false;
			}
		}

		// Vector2
		else if constexpr (std::is_same_v<T, Vector2>) {
			if (row.size() < 3) return false;

			value = { GetFloat(row, 1), GetFloat(row, 2) };
		}

		// Vector3
		else if constexpr (std::is_same_v<T, Vector3>) {
			if (row.size() < 4) return false;

			value = { GetFloat(row, 1), GetFloat(row, 2), GetFloat(row, 3) };
		}

		// XMFLOAT2
		else if constexpr (std::is_same_v<T, DirectX::XMFLOAT2>) {
			if (row.size() < 3) return false;

			value = { GetFloat(row, 1), GetFloat(row, 2) };
		}

		// XMFLOAT3
		else if constexpr (std::is_same_v<T, DirectX::XMFLOAT3>) {
			if (row.size() < 4) return false;

			value = { GetFloat(row, 1), GetFloat(row, 2), GetFloat(row, 3) };
		}

		// XMFLOAT4
		else if constexpr (std::is_same_v<T, DirectX::XMFLOAT4>) {
			if (row.size() < 5) return false;

			value = { GetFloat(row, 1), GetFloat(row, 2), GetFloat(row, 3), GetFloat(row, 4) };
		}

		// vector<std::string>
		else if constexpr (std::is_same_v<T, std::vector<std::string>>) {
			if (row.size() < 2) return false;

			value.clear();

			for (size_t i = 1; i < row.size(); i++) {
				if (row[i].empty()) {
					continue;
				}
				value.push_back(GetString(row, i));
			}
		}

		// vector<int>
		else if constexpr (std::is_same_v<T, std::vector<int>>) {
			if (row.size() < 2) return false;

			value.clear();

			for (size_t i = 1; i < row.size(); i++) {
				if (row[i].empty()) {
					continue;
				}
				value.push_back(GetInt(row, i));
			}
		}

		// vector<float>
		else if constexpr (std::is_same_v<T, std::vector<float>>) {
			if (row.size() < 2) return false;

			value.clear();

			for (size_t i = 1; i < row.size(); i++) {
				if (row[i].empty()) {
					continue;
				}
				value.push_back(GetFloat(row, i));
			}
		}

		// vector<double>
		else if constexpr (std::is_same_v<T, std::vector<double>>) {
			if (row.size() < 2) return false;

			value.clear();

			for (size_t i = 1; i < row.size(); i++) {
				if (row[i].empty()) {
					continue;
				}
				value.push_back(GetDouble(row, i));
			}
		}

		// vector<dool>
		else if constexpr (std::is_same_v<T, std::vector<bool>>) {
			value.clear();

			for (size_t i = 1; i < row.size(); i++) {
				if (row[i].empty()) {
					continue;
				}

				if (row[i] == "true" || row[i] == "TRUE" || row[i] == "1") {
					value.push_back(true);
				}
				else if (row[i] == "false" || row[i] == "FALSE" || row[i] == "0") {
					value.push_back(false);
				}
			}

			return true;
			}

		// vector<Vector2>
		else if constexpr (std::is_same_v<T, std::vector<Vector2>>) {
			if (row.size() < 2) return false;

			value.clear();

			for (size_t i = 1; i + 1 < row.size(); i += 3) {
				Vector2 vec{};
				vec.x = GetFloat(row, i);
				vec.y = GetFloat(row, i + 1);

				value.push_back(vec);
			}
		}

		// vector<Vector3>
		else if constexpr (std::is_same_v<T, std::vector<Vector3>>) {
			if (row.size() < 2) return false;

			value.clear();

			for (size_t i = 1; i + 2 < row.size(); i += 3) {
				Vector3 vec{};
				vec.x = GetFloat(row, i);
				vec.y = GetFloat(row, i + 1);
				vec.z = GetFloat(row, i + 2);

				value.push_back(vec);
			}
		}

		// 一致する型が存在しない
		else {
			return false;
		}

		return true;
	}

private:
	// 空白のトリム
	static std::string trim(const std::string& str);

	// Members()を持つ構造体を判定（構造体ネスト対応）
	template<class T, class = void>
	struct HasMembers : std::false_type {};

	template<class T>
	struct HasMembers<T, std::void_t<decltype(std::declval<T&>().Members())>>
		: std::true_type {};
};