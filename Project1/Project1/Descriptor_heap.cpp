#include "Descriptor_heap.h"

// ディスクリプターヒープの作成例

ID3D12DescriptorHeap* Descriptor_heap::CreateDescriptorHeap(ID3D12Device* device, IDXGISwapChain3* swapChain)
{
	D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};
	rtvHeapDesc.NumDescriptors = 2; // スワップチェーンのバッファ数
	rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	rtvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE; // RTV用はシェーダから参照しない

	ID3D12DescriptorHeap* rtvHeap;
	device->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&rtvHeap));

	// RTVハンドルの取得例
	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = rtvHeap->GetCPUDescriptorHandleForHeapStart();
	UINT rtvDescriptorSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

	// 2番目のRTVハンドルの計算
	//rtvHandle.ptr += rtvDescriptorSize;

	return rtvHeap;
}

void Descriptor_heap::CreateRenderTarget(ID3D12Device* device, IDXGISwapChain3* swapChain, ID3D12DescriptorHeap* rtvHeap, UINT rtvDescriptorSize)
{

	for (int i = 0; i < 2; i++)
	{
		// スワップチェーンからバッファを取得
		swapChain->GetBuffer(i, IID_PPV_ARGS(&renderTargets[i]));

		// RTVハンドルの計算
		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = rtvHeap->GetCPUDescriptorHandleForHeapStart();
		rtvHandle.ptr += i * rtvDescriptorSize;

		// RTVの作成
		device->CreateRenderTargetView(renderTargets[i], nullptr, rtvHandle);
	}
}

void Descriptor_heap::CreateAllocator(ID3D12Device* device)
{
	for (int i = 0; i < 2; i++)
	{
		device->CreateCommandAllocator(
			D3D12_COMMAND_LIST_TYPE_DIRECT,
			IID_PPV_ARGS(&commandAllocators[i])
		);
	}
}

ID3D12GraphicsCommandList* Descriptor_heap::CreateCommandList(ID3D12Device* device, ID3D12CommandAllocator* commandAllocators[2], IDXGISwapChain3* swapChain, ID3D12CommandQueue* commandQueue)
{
	// コマンドリスト作成例
	ID3D12GraphicsCommandList* commandList;
	device->CreateCommandList(
		0,
		D3D12_COMMAND_LIST_TYPE_DIRECT,
		commandAllocators[0],  // 作成時は先頭のアロケータを指定
		nullptr,
		IID_PPV_ARGS(&commandList)
	);

	// 初期状態でクローズしておく
	commandList->Close();

	return commandList;
}
