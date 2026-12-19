// ルートシグネチャクラス

#pragma once
class RootSignature final{
public:
	RootSignature() = default;

	~RootSignature();
	
	// ルートシグネチャを作成する
	// DirectX DirectXクラスのインスタンス
	[[nodiscard]] bool create(const DirectX& device) noexcept;

	// ルートシグネチャを取得する
	[[nodiscard]] ID3D12RootSignature* get() const noexcept;

private:
	ID3D12RootSignature* rootSignature_{};  ///ルートシグネチャ
};

