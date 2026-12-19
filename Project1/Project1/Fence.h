#pragma once
#include "DirectX12.h"
#include "Descriptor_heap.h"

class Fence
{
public:
	ID3D12Fence* CreateFence(ID3D12Device* device, ID3D12CommandQueue* commandQueue);

	void RenderFrame(IDXGISwapChain3* swapChain, ID3D12Fence* fence, HANDLE fenceEvent, UINT64& fenceValue, ID3D12CommandQueue* commandQueue, ID3D12GraphicsCommandList* commandList, ID3D12DescriptorHeap* rtvHeap, ID3D12Resource* renderTargets[2], UINT rtvDescriptorSize, ID3D12CommandAllocator* commandAllocators[2]);


};

