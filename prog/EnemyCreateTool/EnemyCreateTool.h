// EnemyCreateTool.h : EnemyCreateTool アプリケーションのメイン ヘッダー ファイル
//
#pragma once

#ifndef __AFXWIN_H__
	#error このファイルを PCH に含める前に、'stdafx.h' を含めてください。
#endif

#include "resource.h"       // メイン シンボル

// CEnemyCreateToolApp:
// このクラスの実装については、EnemyCreateTool.cpp を参照してください。
//

class CEnemyCreateToolApp : public CWinApp
{
public:
	CEnemyCreateToolApp();
	//---------------汎用的に使用、代入される変数---------------
	CDirectX			Dx;							// 汎用DirectXクラス定義から設定、描画までするクラスのインスタンス
	CPoint				start,end,now,work;			// 始点、終点、現在点、作業用点のためのポイントくらす
	s8					lbutton;					// マウスの左ボタンがクリックされたかの判定変数
	s8					fileload;					// 画像ファイルが読み込まれたかの判定変数
	u32					frame_data[MAX_DATA];		// アニメーションフレームの秒数データ(データ最大数分取得)
	int					next_frame[MAX_DATA];		// 次に参照するアニメーションのコマデータ(データ最大数分取得)
	int					attach_kukei[MAX_DATA];		// キャッシュの矩形と実際のデータとのかみ合わせデータ(データ最大数分取得)
	s8					draw_flg;					// ダイアログ呼んだからアイドル時間に描画してくださいなフラグ
	s16					data_cnt;					// 保存データの最大数
	UINT				bftime;						// アイドル時間判定の前のフレーム時間用データ
	UINT				time;						// アイドル時間判定の今のフレーム時間用データ
	CStatusDialog		StatusDialog;				// 最終データ(アニメーション関連)の設定をするダイアログのインスタンス


	//---------------キャッシュに関する変数---------------
	int					cash_cnt;					// キャッシュの最大数のためのカウンタ
	CPoint				cash_point[CASH_MAX];		// キャッシュの補足説明の文章を保存(キャッシュ最大数分取得)

	//---------------グリッドに関する変数---------------
	int					GLID_WIDTH,GLID_HEIGHT;		// グリッドの幅・高さを格納(16,32,64,128で大きさ固定)
//	CGliDTypeDialog		GlidTypeDialog;				// グリッドの幅・高さ、色を設定するダイアログのインスタンス
	CPen				CursolPen;					// 選択された矩形の描画のためのペン
	CPen				HollowGlidPen;				// グリッド本線間の薄い灰色の線のためのペン
	CPen				GlidPen;					// グリッド本線のためのペン(ダイアログで色を変化させられる)
	CBrush				CursolBrush;				// 各所に使われるための中ぬき色のペン
	int					GlidFlg;					// グリッドの表示・非表示のフラグ
	int					SnapFlg;					// グリッドにカーソルがフィットするかしないかのフラグ

	//---------------アニメーションに関する変数---------------
	int					animation_flg;				// アニメーション確認中かどうかフラグ
	int					anime_time;					// アニメーションしてる時間のカウンタ
	UINT				frame_count;				// アニメーションしてるフレームのカウンタ

	s8					move_test;

	//-------------- ポイントに関する変数 -------------------
	CPoint				point[MAX_POINT];			// キャラクタの設定ポイント
	u8					point_cnt;
	s16					t_point;

	//	CList				character[MAX_DATA];




	//---------------自己描画関数---------------
	void DrawExecEx();								// キャッシュに関連された絵の取得・描画のための関数
	void DrawExec();								// 一画面の描画(完成形)(DirectX＋MFCの描画)

// オーバーライド
public:
	virtual BOOL InitInstance();

// 実装
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnIdle(LONG lCount);
};

extern CEnemyCreateToolApp theApp;
