//シェーダクラス

#include "shader.h"
#include <cassert>
#include <string>

#include<d3dcompiler.h>
#pragma comment(lib,"d3dcompiler.lib")

Shader::~Shader() {
	if (vertexShader_) {
		vertexShader_->Release();
		vertexShader_ = nullptr;
	}

	if (pixelShader_) {
		pixelShader_->Release();
		pixelShader_ = nullptr;
	}
}

[[nodiscard]] bool Shader::create(const DirectX& directx) noexcept {
	const std::string filePath = "asset/shader.hlsl";
	const std::wstring temp = std::wstring(filePath.begin(), filePath.end());

	ID3DBlob* error{};

	auto res = D3DCompileFromFile(temp.data(), nullptr, nullptr, "vs", "vs_5_0", D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &vertexShader_, &error);

}