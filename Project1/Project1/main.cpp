#include "main.h"

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_KEYDOWN:        // キーが押されたとき
		// キー入力の処理をここに書く
		return 0;

	case WM_DESTROY:        // xボタンが押されたとき
		PostQuitMessage(0); // 「アプリを終了します」とWindowsに通知
		return 0;

	case WM_PAINT:          // ウィンドウの再描画が必要な時
		// 画面を更新する処理をここに書く
		return 0;
	}
	// 自分で処理しないメッセージはWindowsに任せる
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(
	HINSTANCE hInstance,      // アプリケーションの識別番号 
	HINSTANCE hPrevInstance,  // 基本使わなくていい
	LPSTR lpCmdLine,          // コマンドライン引数(起動時のオプション)
	int nCmdShow              // ウィンドウの表示方法(最大化、最小化など)
)
{
	// ここにメインの処理を書く
	// 1. ウィンドウクラス登録
	WNDCLASS wc{};

	wc.hInstance = hInstance;                      // アプリケーションインスタンス
	wc.lpszClassName = "GameWindow";               // ウィンドウクラス名
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);      // マウスカーソル
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); // 背景色
	wc.lpfnWndProc = WindowProc;                   // ウィンドウプロシージャを指定
	DirectX12 Debug();                             // DirectX12の変数
	Descriptor_heap Descheap();                    // Descriptor_heapの変数
	Fence fenceObj();                              // Fenceの変数

	RegisterClass(&wc);                            // Windowに登録

	// 2. ウィンドウ作成
	HWND hwnd = CreateWindow(
		"GameWindow",                 // ウィンドウクラス名
		"My Game",                    // ウィンドウタイトル
		WS_OVERLAPPEDWINDOW,          // ウィンドウスタイル
		CW_USEDEFAULT, CW_USEDEFAULT, // 位置(自動)
		800, 600,                     // サイズ(幅、高さ)
		NULL, NULL,                   // 親ウィンドウ、メニュー
		hInstance,                    // インスタンス
		NULL                          // 追加データ
	);

	ShowWindow(hwnd, nCmdShow);       // ウィンドウを表示
	Debug.EnableDebugLayer();
	Debug.CreateFactory();
	Debug.GetHardwareAdapter();
	Debug.CreateD3D12Device();
	Debug.CreateCommandQueue();
	Debug.CreateSwapChain();

	// 3. メッセージループ
	MSG msg{}; 
	while (GetMessage(&msg, NULL, 0, 0)) // メッセージが来るまで待機
	{
		TranslateMessage(&msg);          // キーボードメッセージを使いやすい形に変換
		DispatchMessage(&msg);           // 適切なウィンドウプロシージャに送信
	}
	
	return 0;
}

void End(IDXGISwapChain3* swapChain, ID3D12Fence* fence, HANDLE fenceEvent, ID3D12CommandQueue* commandQueue, ID3D12GraphicsCommandList* commandList, ID3D12DescriptorHeap* rtvHeap, ID3D12Resource* renderTargets[2], ID3D12CommandAllocator* commandAllocators[2], IDXGIFactory4* factory, IDXGIAdapter1* adapter, ID3D12Device* device)
{
	// GPU の処理完了をフェンスで待ってから解放する

		// 使い終わったオブジェクトを開放する
		// Release() を呼ぶと参照カウントが減り、0 になった時点でメモリが解放される
	CloseHandle(fenceEvent);
	fence->Release();
	commandList->Release();
	for (int i = 0; i < 2; i++)
	{
		commandAllocators[i]->Release();
		renderTargets[i]->Release();
	}
	rtvHeap->Release();
	swapChain->Release();
	commandQueue->Release();
	device->Release();
	adapter->Release();
	factory->Release();
}


