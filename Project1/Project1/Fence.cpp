#include "Fence.h"

ID3D12Fence* Fence::CreateFence(ID3D12Device* device, ID3D12CommandQueue* commandQueue)
{
	// フェンスの生成例
	ID3D12Fence* fence;
	UINT64 fenceValue = 0;
	HANDLE fenceEvent;

	// フェンスの生成
	device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence));
	// フェンスイベントの生成
	fenceEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);

	// 別の場所に移動させるらしい
	// GPU で行われているコマンドリストの処理が全て終わったら 1 になるように設定する
	fenceValue = 1;
	commandQueue->Signal(fence, fenceValue);

	// まだ 1 になっていない（GPU処理が終わっていない）
	if (fence->GetCompletedValue() < fenceValue)
	{
		// フェンス値が 1 に達したら fenceEvent をシグナル状態にする
		fence->SetEventOnCompletion(fenceValue, fenceEvent);
		// fenceEvent がシグナル状態になるまで CPU を止める
		WaitForSingleObject(fenceEvent, INFINITE);
	}

	return fence;
}

UINT64 fenceValues[2] = { 0, 0 };
UINT currentBackBuffer;

void Fence::RenderFrame(IDXGISwapChain3* swapChain, ID3D12Fence* fence, HANDLE fenceEvent, UINT64& fenceValue, ID3D12CommandQueue* commandQueue, ID3D12GraphicsCommandList* commandList, ID3D12DescriptorHeap* rtvHeap, ID3D12Resource* renderTargets[2], UINT rtvDescriptorSize, ID3D12CommandAllocator* commandAllocators[2])
{
	// 現在のバックバッファインデックスを取得
	currentBackBuffer = swapChain->GetCurrentBackBufferIndex();

	// 現在のバッファのGPU処理完了を待機
	UINT64 completeValue = fence->GetCompletedValue();
	if (completeValue < fenceValues[currentBackBuffer])
	{
		fence->SetEventOnCompletion(fenceValues[currentBackBuffer], fenceEvent);
		WaitForSingleObject(fenceEvent, INFINITE);
	}

	// コマンド記録・実行

	// ※ アロケータのリセット前に、子のアロケータを使ったコマンドの
	//    GPU 実行完了をフェンスで待機しておくこと(後述)
	// コマンドアロケータとコマンドリストをリセット
	commandAllocators[currentBackBuffer]->Reset();
	commandList->Reset(commandAllocators[currentBackBuffer], nullptr);

	// レンダーターゲットを「絵を描く状態」に変更する（リソースバリア）
	D3D12_RESOURCE_BARRIER barrier = {};
	barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
	barrier.Transition.pResource = renderTargets[currentBackBuffer];
	barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
	barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
	commandList->ResourceBarrier(1, &barrier);

	// レンダーターゲットの取得
	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = rtvHeap->GetCPUDescriptorHandleForHeapStart();
	rtvHandle.ptr += currentBackBuffer * rtvDescriptorSize;

	// 画面クリア（青色）
	float clearColor[] = { 0.0f, 0.0f, 1.0f, 1.0f };
	commandList->ClearRenderTargetView(rtvHandle, clearColor, 0, nullptr);

	// レンダーターゲットを「絵を出す状態」に変更する（リソースバリア）
	barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
	barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;
	commandList->ResourceBarrier(1, &barrier);

	// コマンドリストをクローズ
	commandList->Close();

	// ここまでやって「画面をクリアする」のコマンドリストが完成する

	// 「画面をクリアする」コマンドリストを実行 → GPU が記録内容の実行を開始する
	commandQueue->ExecuteCommandLists(1, (ID3D12CommandList**)&commandList);

	// 現在のバッファの新しいフェンス値を設定
	fenceValues[currentBackBuffer] = ++fenceValue;
	commandQueue->Signal(fence, fenceValues[currentBackBuffer]);

	// スワップチェーン数
	swapChain->Present(1, 0);
}