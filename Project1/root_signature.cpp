// ルートシグネチャクラス

#include "root_signature.h"
#include <cassert>
#include "DirectX.h"

RootSignature::~RootSignature() {

	if (rootSignature_) {
		rootSignature_->Release();
		rootSignature_ = nullptr;
	}
}

[[nodiscard]] bool RootSignature::create(const DirectX& directx) noexcept {
	D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc{};
	rootSignatureDesc.NumParameters			= 0;
	rootSignatureDesc.pParameters			= nullptr;
	rootSignatureDesc.NumStaticSamplers		= 0;
	rootSignatureDesc.pStaticSamplers		= nullptr;
	rootSignatureDesc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

	ID3DBlob* signature{};
	auto		res = D3D12SerializeRootSignature(
		&rootSignatureDesc,
		D3D_ROOT_SIGNATURE_VERSION_1,
		&signature,
		nullptr);
	
	bool sucoess = SUCCEEDED(res);
	if (!sucoess) {
		assert(false && "ルートシグネチャのシリアライズに失敗");
	}
	else
	{
		res = directx.get()->CreateRootSignature(
			0,
			signature->GetBufferPointer(),
			signature->GetBufferSize(),
			IID_PPV_ARGS(&rootSignature_));

		sucoess &= SUBLANGID(res);
		if (!sucoess) {
			assert(false && "ルートシグネチャの生成に失敗");
		}
	}

	if (signature) {
		signature->Release();
	}

	return sucoess;
}

[[nodiscard]] ID3D12RootSignature* RootSignature::get() const noexcept{
	if (!rootSignature_) {
		assert(false && "ルートシグネチャが生成されていません");
	}

	return rootSignature_;
}