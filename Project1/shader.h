//シェーダクラス

#pragma once
#include "DirectX.h"
class Shader final
{
public:
	 Shader() = default;

	 ~Shader();

	 [[nodiscard]] bool create(const DirectX& directx)noexcept;

	 [[nodiscard]] ID3DBlob* vertexShader() const noexcept;

	 [[nodiscard]] ID3DBlob* pixelShader() const noexcept;

private:
	ID3DBlob* vertexShader_{}; /// 頂点シェーダ
	ID3DBlob* pixelShader_{};  /// ピクセルシェーダ
};

