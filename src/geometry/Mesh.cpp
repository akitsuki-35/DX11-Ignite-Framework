/*============================================================
*	@file	 : Mesh.cpp
*	@brief	 : ポリゴンメッシュ
*
* 　@author  : @akitsuki-35（https://github.com/akitsuki-35）
* 　@date	 : 2026/07/24
*	@updated : 2026/12/06
*============================================================*/
#include "Mesh.h"
#include "DeviceManager.h"
#include "Elements.h"
#include <cassert>
using namespace DirectX;

bool Mesh::CreatePlane(MeshType::Plane::Pivot pivot, MeshType::Plane::Axis axis, uint32_t divisions)
{
	reset();

	mType = Type::Plane;

	// 頂点情報定義
	MeshType::Plane::DESC desc{};
	desc.Pivot = pivot;
	desc.Axis = axis;
	desc.Divisions = divisions;

	MeshType::Plane::DATA data = MeshType::Plane::Create(desc);

	if (data.Vertices.empty() || data.Indices.empty()) {
		return false;
	}

	// 頂点バッファ生成
	D3D11_BUFFER_DESC vertexDesc{};
	vertexDesc.Usage = D3D11_USAGE_DEFAULT;
	vertexDesc.ByteWidth = sizeof(Element::VERTEX3D) * static_cast<UINT>(data.Vertices.size());
	vertexDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vertexDesc.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA vertexData{};
	vertexData.pSysMem = data.Vertices.data();

	D3D11::DeviceManager::getInstance().GetDevice()->CreateBuffer(&vertexDesc, &vertexData, _mVertexBuffer.GetAddressOf());
	assert(_mVertexBuffer);

	// インデックスバッファ生成
	D3D11_BUFFER_DESC indexDesc{};
	indexDesc.Usage = D3D11_USAGE_DEFAULT;
	indexDesc.ByteWidth = sizeof(uint32_t) * static_cast<UINT>(data.Indices.size());
	indexDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	indexDesc.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA indexData{};
	indexData.pSysMem = data.Indices.data();

	D3D11::DeviceManager::getInstance().GetDevice()->CreateBuffer(&indexDesc, &indexData, _mIndexBuffer.GetAddressOf());
	assert(_mIndexBuffer);

	mVertexCount = static_cast<uint32_t>(data.Vertices.size());
	mIndexCount = static_cast<uint32_t>(data.Indices.size());
	mIndexed = true;

	return true;
}

bool Mesh::CreateUnevenness(const MeshType::Unevenness::DESC& desc)
{
	reset();

	mType = Type::Unevenness;

	// 頂点・インデックス情報定義
	MeshType::Unevenness::DATA data = MeshType::Unevenness::Create(desc);

	if (data.Vertices.empty() || data.Indices.empty()) {
		return false;
	}

	// 頂点バッファ生成
	D3D11_BUFFER_DESC vertexDesc{};
	vertexDesc.Usage = D3D11_USAGE_DEFAULT;
	vertexDesc.ByteWidth = sizeof(Element::VERTEX3D) * static_cast<UINT>(data.Vertices.size());
	vertexDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vertexDesc.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA vertexData{};
	vertexData.pSysMem = data.Vertices.data();

	D3D11::DeviceManager::getInstance().GetDevice()->CreateBuffer(&vertexDesc, &vertexData, _mVertexBuffer.GetAddressOf());
	assert(_mVertexBuffer);

	// インデックスバッファ生成
	D3D11_BUFFER_DESC indexDesc{};
	indexDesc.Usage = D3D11_USAGE_DEFAULT;
	indexDesc.ByteWidth = sizeof(uint32_t) * static_cast<UINT>(data.Indices.size());
	indexDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	indexDesc.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA indexData{};
	indexData.pSysMem = data.Indices.data();

	D3D11::DeviceManager::getInstance().GetDevice()->CreateBuffer(&indexDesc, &indexData, _mIndexBuffer.GetAddressOf());
	assert(_mIndexBuffer);

	// 描画情報を保持
	mVertexCount = static_cast<uint32_t>(data.Vertices.size());
	mIndexCount = static_cast<uint32_t>(data.Indices.size());

	mIndexed = true;

	return true;
}

bool Mesh::CreateRing(const MeshType::Ring::DESC& desc)
{
	reset();
	mType = Type::Ring;

	MeshType::Ring::DATA data = MeshType::Ring::Create(desc);

	if (data.Vertices.empty() || data.Indices.empty()) {
		return false;
	}

	D3D11_BUFFER_DESC vertexDesc{};
	vertexDesc.Usage = D3D11_USAGE_DEFAULT;
	vertexDesc.ByteWidth = sizeof(Element::VERTEX3D) * static_cast<UINT>(data.Vertices.size());
	vertexDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA vertexData{};
	vertexData.pSysMem = data.Vertices.data();

	HRESULT hr = D3D11::DeviceManager::getInstance().GetDevice()->CreateBuffer(&vertexDesc, &vertexData, _mVertexBuffer.GetAddressOf());

	if (FAILED(hr)) {
		reset();
		return false;
	}

	D3D11_BUFFER_DESC indexDesc{};
	indexDesc.Usage = D3D11_USAGE_DEFAULT;
	indexDesc.ByteWidth = sizeof(uint32_t) * static_cast<UINT>(data.Indices.size());
	indexDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

	D3D11_SUBRESOURCE_DATA indexData{};
	indexData.pSysMem = data.Indices.data();

	hr = D3D11::DeviceManager::getInstance().GetDevice()->CreateBuffer(&indexDesc, &indexData, _mIndexBuffer.GetAddressOf());

	if (FAILED(hr)) {
		reset();
		return false;
	}

	mVertexCount = static_cast<uint32_t>(data.Vertices.size());
	mIndexCount = static_cast<uint32_t>(data.Indices.size());
	mIndexed = true;

	return true;
}

void Mesh::Bind() const
{
	ID3D11Buffer* vertexBuffer = _mVertexBuffer.Get();

	// 頂点バッファ設定
	UINT stride = sizeof(Element::VERTEX3D);
	UINT offset = 0;
	D3D11::DeviceManager::getInstance().GetContext()->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);

	if (mIndexed) {
		D3D11::DeviceManager::getInstance().GetContext()->IASetIndexBuffer(_mIndexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
	}

	// プリミティブトポロジ設定
	switch (mType) {
	case Type::Plane:
		D3D11::DeviceManager::getInstance().GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		break;

	case Type::Unevenness:
		D3D11::DeviceManager::getInstance().GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		break;

	case Type::Ring:
		D3D11::DeviceManager::getInstance().GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		break;
	}

}

void Mesh::Draw() const
{
	// 描画命令発行
	if (mIndexed) {
		D3D11::DeviceManager::getInstance().GetContext()->DrawIndexed(mIndexCount, 0, 0);
	}
	else {
		D3D11::DeviceManager::getInstance().GetContext()->Draw(mVertexCount, 0);
	}
}

void Mesh::DrawInstanced(uint32_t instance) const
{
	// 描画対象が存在しない場合は描画しない
	if (instance == 0) {
		return;
	}

	ID3D11DeviceContext* context = D3D11::DeviceManager::getInstance().GetContext();

	if (mIndexed) {
		// インデックスを使用する
		context->DrawIndexedInstanced(mIndexCount,instance, 0, 0, 0);
	}
	else {
		// インデックスを使用しない
		context->DrawInstanced(mVertexCount, instance, 0, 0);
	}
}

void Mesh::reset()
{
	_mVertexBuffer.Reset();
	_mIndexBuffer.Reset();

	mVertexCount = 0;
	mIndexCount = 0;
	mIndexed = false;
}