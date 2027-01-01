// 二重インクルード防止
#ifndef __SPRITE_H__
#define __SPRITE_H__

// ヘッダのインクルード
// 独自のヘッダ
#include "Bitmap.h"	// CBitmap

// スプライトクラスCSprite
class CSprite{

	// publicメンバ
	public:

		// publicメンバ変数
		int m_x;	// 描画位置X座標m_x.
		int m_y;	// 描画位置Y座標m_y.

		// publicメンバ関数
		// コンストラクタ・デストラクタ
		CSprite();	// コンストラクタCSprite()
		virtual ~CSprite();	// デストラクタ~CSprite()
		// メンバ関数
		virtual BOOL Load(HINSTANCE hInstance, LPCTSTR lpctszFileName);	// 画像読込関数Load.
		virtual void Draw(HDC hDC);	// 描画関数Draw.
		virtual BOOL LoadMask(HINSTANCE hInstance, LPCTSTR lpctszFileName);	// マスク画像読込関数LoadMask.(本体と同じ幅・高さのマスクのときだけTRUEを返す.)
		virtual void DrawMasked(HDC hDC);	// マスク付き描画関数DrawMasked.(マスクの白い部分だけを描画し, 黒い部分は背景を残す.)
		int GetWidth();	// 幅取得関数GetWidth.(Loadで取得してキャッシュしたm_iWidthを返す.)
		int GetHeight();	// 高さ取得関数GetHeight.(Loadで取得してキャッシュしたm_iHeightを返す.)

	// privateメンバ
	private:

		// privateメンバ変数
		// メンバ変数
		CBitmap m_Bitmap;	// CBitmapオブジェクトm_Bitmap.
		CBitmap m_Mask;	// マスク画像用のCBitmapオブジェクトm_Mask.
		COLORREF m_crTransparent;	// 透過色として使うCOLORREF型メンバ変数m_crTransparent.(Loadでビットマップの左上(0, 0)の色をサンプリングして格納する.)
		int m_iWidth;	// ビットマップの幅m_iWidth.(Loadで一度だけ取得してキャッシュしておく.)
		int m_iHeight;	// ビットマップの高さm_iHeight.(Loadで一度だけ取得してキャッシュしておく.)

};

#endif
