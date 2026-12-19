#pragma once
#include "DirectX12.h"
class Descriptor_heap
{

public:
	ID3D12DescriptorHeap* CreateDescriptorHeap(ID3D12Device* device, IDXGISwapChain3* swapChain);

	// レンダーターゲット作成例
	ID3D12Resource* renderTargets[2]; // スワップチェーンでバッファが二つあるのでダブルバッファで

	void CreateRenderTarget(ID3D12Device* device, IDXGISwapChain3* swapChain, ID3D12DescriptorHeap* rtvHeap, UINT rtvDescriptorSize);

	// コマンドアロケータ作成例
	ID3D12CommandAllocator* commandAllocators[2];

	void CreateAllocator(ID3D12Device* device);

	ID3D12GraphicsCommandList* CreateCommandList(ID3D12Device* device, ID3D12CommandAllocator* commandAllocators[2], IDXGISwapChain3* swapChain, ID3D12CommandQueue* commandQueue);

};

