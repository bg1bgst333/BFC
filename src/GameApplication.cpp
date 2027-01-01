// ヘッダのインクルード
// 独自のヘッダ
#include "GameApplication.h"	// CGameApplication

// コンストラクタCGameApplication
CGameApplication::CGameApplication() : CGraphicalApplication() {

	// 初期化.
	m_x = 0;
	m_y = 0;
	m_vx = 1;
	m_vy = 1;
	m_hbrBackground = NULL;	// m_hbrBackgroundをNULLで初期化.(Renderで初回に作成する.)

}

// 終了処理関数ExitInstance.
int CGameApplication::ExitInstance() {

	// ブラシの後始末.
	if (m_hbrBackground != NULL) {	// m_hbrBackgroundがNULLでない場合.(作成済みの場合.)

		// ブラシの破棄
		DeleteObject(m_hbrBackground);	// DeleteObjectでm_hbrBackgroundを破棄.
		// 破棄後はハンドルをNULLに戻しておく.
		m_hbrBackground = NULL;

	}

	// 親クラスのExitInstanceを呼ぶ.
	return CGraphicalApplication::ExitInstance();

}

// メインループ処理関数MainProc.
void CGameApplication::MainProc() {

	// 入力処理
	Input();

	// ロジック処理
	Logic();

	// 描画処理
	Render();

}

// 入力処理関数Input.
void CGameApplication::Input() {

	// キー入力で描画位置を動かす.
	if (GetAsyncKeyState(VK_LEFT) & 0x8000) {
		m_x -= 1;
	}
	if (GetAsyncKeyState(VK_RIGHT) & 0x8000) {
		m_x += 1;
	}
	if (GetAsyncKeyState(VK_UP) & 0x8000) {
		m_y -= 1;
	}
	if (GetAsyncKeyState(VK_DOWN) & 0x8000) {
		m_y += 1;
	}

}

// ロジック処理関数Logic.
void CGameApplication::Logic() {

	// クライアント領域のサイズ取得.
	RECT rc = {0};
	GetClientRect(m_pMainWnd->m_hWnd, &rc);

	// 速度の分進める.
	m_x += m_vx;
	m_y += m_vy;

	// 画面端で跳ねる.
	if (m_x < 0 || m_x > rc.right - rc.left - 50) {
		m_vx = -m_vx;
	}
	if (m_y < 0 || m_y > rc.bottom - rc.top - 25) {
		m_vy = -m_vy;
	}

}

// 描画処理関数Render.
void CGameApplication::Render() {

	// クライアント領域のサイズ取得.
	RECT rc = {0};
	GetClientRect(m_pMainWnd->m_hWnd, &rc);

	// ウィンドウがリサイズされてバックバッファのサイズと合わなくなっていたら, 作り直す.
	if (rc.right - rc.left != m_iBackBufferWidth || rc.bottom - rc.top != m_iBackBufferHeight) {
		DestroyBackBuffer();	// DestroyBackBufferで古いバックバッファを破棄.
		CreateBackBuffer();	// CreateBackBufferで新しいサイズのバックバッファを作成.
	}

	// バックバッファを背景色で塗りつぶす.(前フレームの描画を消す.)
	// 白のままだとTransparentBltで白を透過してもBitBltとの見た目の違いが分からないため, 水色で塗りつぶす.
	if (m_hbrBackground == NULL) {	// まだ作成していない場合.
		m_hbrBackground = CreateSolidBrush(RGB(200, 220, 255));	// CreateSolidBrushで水色のブラシを作成.(ExitInstanceでDeleteObjectする.)
	}
	FillRect(m_hBackBufferDC, &rc, m_hbrBackground);

	// スプライトをバックバッファに描画.
	m_Sprite.m_x = 100;	// スプライトの描画位置X座標を100にする.
	m_Sprite.m_y = 80;	// スプライトの描画位置Y座標を80にする.
	m_Sprite.Draw(m_hBackBufferDC);	// CSprite::Drawでバックバッファに描画.

	// GetWidthとGetHeightで取得したサイズを、スプライトの下に文字で表示する.
	// GetHeightで取得した高さを使って、スプライトの足元(描画位置Y + 高さ)を求める.
	int nBottom = m_Sprite.m_y + m_Sprite.GetHeight();	// nBottomはスプライトの足元のY座標.

	// 足元の位置に赤い床線を引く.
	HPEN hPen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));	// CreatePenで赤い線のペンを作成.
	HPEN hOldPen = (HPEN)SelectObject(m_hBackBufferDC, hPen);	// SelectObjectでペンを選択.(元のペンはhOldPenに保存.)
	MoveToEx(m_hBackBufferDC, 0, nBottom, NULL);	// MoveToExで線の左端(0, nBottom)へ移動.
	LineTo(m_hBackBufferDC, rc.right, nBottom);	// LineToで線の右端(rc.right, nBottom)まで線を引く.
	SelectObject(m_hBackBufferDC, hOldPen);	// SelectObjectで元のペンに戻す.
	DeleteObject(hPen);	// DeleteObjectで作成したペンを破棄.

	// 床線の下に、足元の座標と計算の内訳を表示する.
	TCHAR tszBuffer[128];	// 表示文字列を組み立てるバッファtszBuffer.
	wsprintf(tszBuffer, _T("bottom = %d (y %d + height %d)"), nBottom, m_Sprite.m_y, m_Sprite.GetHeight());	// wsprintfで足元と内訳の文字列を組み立てる.
	SetBkMode(m_hBackBufferDC, TRANSPARENT);	// SetBkModeで文字の背景を透明にする.
	TextOut(m_hBackBufferDC, 100, nBottom + 10, tszBuffer, lstrlen(tszBuffer));	// TextOutで文字列を描画.

	// バックバッファの内容を画面へ一括転送.
	HDC hDC = GetDC(m_pMainWnd->m_hWnd);
	BitBlt(hDC, 0, 0, rc.right - rc.left, rc.bottom - rc.top, m_hBackBufferDC, 0, 0, SRCCOPY);
	ReleaseDC(m_pMainWnd->m_hWnd, hDC);

}
