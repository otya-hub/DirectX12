#pragma once
#pragma comment(lib, "d3d12.lib")  // Directx12 の本体処理を利用するために必要なライブラリ
#pragma comment(lib, "dxgi.lib")   // 画面への表示や管理を行う機能を利用するためのライブラリ
#pragma comment(lib, "dxguid.lib") // Directx12 オブジェクトを利用するために必要なライブラリ

#include <d3d12.h>   // Directx12 本体を利用するためのヘッダ
#include <dxgi1_4.h> // Windows グラフィックス基盤機能を利用するためのヘッダ

class DirectX12
{
	void EnableDebugLayer();

	IDXGIFactory4* CreateFactory();

	IDXGIAdapter1* GetHardwareAdapter(IDXGIFactory4* factory);

	ID3D12Device* CreateD3D12Device(IDXGIFactory4* factory, IDXGIAdapter1* adapter);

	ID3D12CommandQueue* CreateCommandQueue(ID3D12Device* device);

	IDXGISwapChain3* CreateSwapChain(IDXGIFactory4* factory, ID3D12CommandQueue* commandQueue, HWND hwnd);
};

