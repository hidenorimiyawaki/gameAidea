// EnemyCreateTool.cpp : アプリケーションのクラス動作を定義します。
//

#include "stdafx.h"
#include "EnemyCreateTool.h"
#include "MainFrm.h"

#include "ChildFrm.h"
#include "EnemyCreateToolDoc.h"
#include "EnemyCreateToolView.h"
#include ".\enemycreatetool.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CEnemyCreateToolApp

BEGIN_MESSAGE_MAP(CEnemyCreateToolApp, CWinApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	// 標準のファイル基本ドキュメント コマンド
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// 標準の印刷セットアップ コマンド
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()


// CEnemyCreateToolApp コンストラクション

CEnemyCreateToolApp::CEnemyCreateToolApp()
{
	// TODO: この位置に構築用コードを追加してください。
	// ここに InitInstance 中の重要な初期化処理をすべて記述してください。
}


// 唯一の CEnemyCreateToolApp オブジェクトです。

CEnemyCreateToolApp theApp;

// CEnemyCreateToolApp 初期化

BOOL CEnemyCreateToolApp::InitInstance()
{
	// アプリケーション　マニフェストが　visual スタイルを有効にするために、
	// ComCtl32.dll バージョン 6　以降の使用を指定する場合は、
	// Windows XP に　InitCommonControls() が必要です。さもなければ、ウィンドウ作成はすべて失敗します。
	InitCommonControls();

	CWinApp::InitInstance();

	// OLE ライブラリを初期化します。
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}
	AfxEnableControlContainer();
	// 標準初期化
	// これらの機能を使わずに、最終的な実行可能ファイルのサイズを縮小したい場合は、
	// 以下から、不要な初期化ルーチンを
	// 削除してください。
	// 設定が格納されているレジストリ キーを変更します。
	// TODO: この文字列を、会社名または組織名などの、
	// 適切な文字列に変更してください。
	SetRegistryKey(_T("アプリケーション ウィザードで生成されたローカル アプリケーション"));
	LoadStdProfileSettings(4);  // 標準の INI ファイルのオプションをロードします (MRU を含む)
	// アプリケーション用のドキュメント テンプレートを登録します。ドキュメント テンプレート
	//  はドキュメント、フレーム ウィンドウとビューを結合するために機能します。
	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_EnemyCreateToolTYPE,
		RUNTIME_CLASS(CEnemyCreateToolDoc),
		RUNTIME_CLASS(CChildFrame), // カスタム MDI 子フレーム
		RUNTIME_CLASS(CEnemyCreateToolView));
	if (!pDocTemplate)
		return FALSE;
	AddDocTemplate(pDocTemplate);
	// メイン MDI フレーム ウィンドウを作成します。
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame || !pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_pMainWnd = pMainFrame;
	// 接尾辞が存在する場合にのみ DragAcceptFiles を呼び出します。
	//  MDI アプリケーションでは、この呼び出しは、m_pMainWnd を設定した直後に発生しなければなりません。
	// DDE、file open など標準のシェル コマンドのコマンドラインを解析します。
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);
	// コマンド ラインで指定されたディスパッチ コマンドです。アプリケーションが
	// /RegServer、/Register、/Unregserver または /Unregister で起動された場合、 False を返します。
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;


	//------------------自己初期化------------------------------S

	// DirectX初期化
	Dx.Initialize(m_pMainWnd->m_hWnd);							// DirectX初期化呼び出し

	// ダイアログ作成
	StatusDialog.Create(IDD_STATUSDIALOG, m_pMainWnd);

	// グリッドのための各種ブラシ・ペン初期化
	CursolBrush.CreateStockObject(HOLLOW_BRUSH);				// グリッド・カーソル用の中抜きブラシ
	CursolPen.CreatePen(PS_SOLID,2,RGB(255,255,0));				// カーソルを描画するためのペン(デフォルトで黄色)
	GlidPen.CreatePen(PS_SOLID,2,RGB(255,0,0));				// グリッド(大枠)としてのペンを作成(デフォルトで白、色の変更可能)
	HollowGlidPen.CreatePen(PS_SOLID,1,RGB(80,80,80));			// グリッド(間の線)としてのペンを作成(デフォルトで灰色、色の変更不可能)

	// アイドル時間に使用するタイマー初期化
	time = bftime = anime_time = frame_count = 0;				// 各時間管理変数初期化
	// 各種保存用データを一気に初期化
	for(int i = 0; i < MAX_DATA;i++){							// データの最大数だけ
		frame_data[i] = 0;										// 保存用の表示する時間を初期化
		next_frame[i] = 0;										// 保存用の次に参照するデータを初期化
		attach_kukei[i] = 0;									// 保存用の参照する矩形の番号用データを初期化
	}

	// 移動テスト判定フラグ初期化
	move_test = 0;

	// アニメーション用のフラグ＋描画フラグ初期化
	animation_flg = draw_flg = OFF;								// 描画系のフラグをOFFで初期化

	// グリッドの初期幅設定
	GLID_WIDTH = GLID_HEIGHT = 16;								// グリッドの幅を16×16で初期化

	t_point = -1;

	// 一発目描画用フラグ立て
	draw_flg = TRUE;

	// 一発目の描画
	DrawExec();													// 描画

	//------------------自己初期化------------------------------E

	// メイン ウィンドウが初期化されたので、表示と更新を行います。
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();

	return TRUE;
}



// アプリケーションのバージョン情報に使われる CAboutDlg ダイアログ

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// ダイアログ データ
	enum { IDD = IDD_ABOUTBOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート

// 実装
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()

// ダイアログを実行するためのアプリケーション コマンド
void CEnemyCreateToolApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

void CEnemyCreateToolApp::DrawExec()
{
	// メインウィンドウに最終目的としての画面を描画

	CRect	clrect;													// クライアント領域のサイズ用変数
	HDC		hdc;													// デバイスコンテキスト変数
	CPoint	work;													// 座標用変数(ワーク)
	UINT	i;														// カウンタ用変数

	hdc = GetDC(m_pMainWnd->m_hWnd);								// デバイスコンテキスト取得
	SelectObject(hdc,GlidPen);										// グリッド用のペン選択
	SelectObject(hdc,CursolBrush);									// 中抜きブラシ選択

	Dx.Render();													// DirectXの描画を呼び出し
/*
	if(GlidFlg == ON)
	{
		// 横幅用グリッドの描画										// グリッドは表示するのか？ならば
		for(i = 0;i < (Dx.mainbord.ita.Width / GLID_WIDTH) +1 ;i++){// グリッドとして引かねばならない分ループ
			work.x = GLID_WIDTH * i + 128;							// グリッドの引くべき位置を設定(X座標)
			work.y = 0;												// グリッドの引くべき位置を設定(Y座標)
			if((i % 4) == 0){										// グリッドが太枠として引かねばならないならば
				SelectObject(hdc,GlidPen);							// グリッド用のペンを設定
			}
			else{													// そうでないならば
				SelectObject(hdc,HollowGlidPen);					// 灰色ペンを設定
			}
			MoveToEx(hdc,work.x,work.y,NULL);						// で、引き始めの位置に移動
			work.y = Dx.mainbord.ita.Height;						// 引き終わりの位置を設定し
			LineTo(hdc,work.x,work.y);								// 線を引く
		}

		// 縦幅用グリッドの描画
		for(i = 0;i < (Dx.mainbord.ita.Height / GLID_HEIGHT) +1 ;i++){// グリッドとして引かねばならない分ループ
			work.x = 128;											// グリッドの引くべき位置を設定(X座標)
			work.y = GLID_HEIGHT * i;								// グリッドの引くべき位置を設定(Y座標)
			if((i % 4) == 0){										// グリッドが太枠として引かねばならないならば
				SelectObject(hdc,GlidPen);							// グリッド用のペンを設定
			}
			else{													// そうでないならば
				SelectObject(hdc,HollowGlidPen);					// 灰色ペンを設定
			}
			MoveToEx(hdc,work.x,work.y,NULL);						// で、引き始めの位置に移動
			work.x = Dx.mainbord.ita.Width + 128;					// 引き終わりの位置を設定し
			LineTo(hdc,work.x,work.y);								// 線を引く
		}
	}
*/
	// フィールド描画
	SelectObject(hdc,CursolPen);									// カーソル枠用ペン設定
	Rectangle(hdc,80,60,720,540);									// 画面フィールド境界線描画



	if( point_cnt > 0 )
	{
		// 線を描画
		if( point_cnt > 1 )
		{
			for( i = 0; i < point_cnt; i++ )
			{
				if( i >= point_cnt ) continue;
				if( i+1 >= point_cnt ) continue;
				MoveToEx(hdc,point[i].x,point[i].y,NULL);
				LineTo(hdc,point[i+1].x,point[i+1].y);
			}
		}
		
		SelectObject(hdc,GlidPen); 
		// 点を描画
		for( i = 0; i < point_cnt; i++ )
		{
			Rectangle(hdc,point[i].x-1,point[i].y-1,point[i].x+2,point[i].y+2);
		}
	}

	ReleaseDC(m_pMainWnd->m_hWnd,hdc);								// 用済みなのでデバイスコンテキスト開放


}
void CEnemyCreateToolApp::DrawExecEx()
{
	// メインウィンドウにワークとしての画面(グリッドキャッシュ用)を描画してからグリッドキャッシュに渡す

	HDC		hdc;													// デバイスコンテキスト変数
	CDC		pDC;													// デバイスコンテキストの受け取り用変数

	hdc = GetDC(m_pMainWnd->m_hWnd);								// デバイスコンテキスト取得

	pDC.Attach(hdc);												// デバイスコンテキストをCDCクラスに手渡す
	Dx.WorkRender();												// DirectXでメインウィンドウに描画する
	StatusDialog.memDC.BitBlt(0,0,180,180,&pDC,466,330,SRCCOPY);	// 描画したものをグリッドダイアログの仮想Bitmapに渡す
//	StatusDialog.DrawExec();										// 仮想Bitmapを実際の領域に貼り付け描画
	DrawExec();														// メインウィンドウがえらいことになってるから正式描画

	hdc = pDC.Detach();												// CDCが受け取ったデバイスコンテキストを返す

	ReleaseDC(m_pMainWnd->m_hWnd,hdc);								// デバイスコンテキスト開放
	
}
// CEnemyCreateToolApp メッセージ ハンドラ


BOOL CEnemyCreateToolApp::OnIdle(LONG lCount)
{
	// TODO : ここに特定なコードを追加するか、もしくは基本クラスを呼び出してください。
	// 描画フラグがONであるならば描画(基本的にダイアログを出したときにシステム描画として呼び出される)
//	int work;

	// 再描画要請がでてたら描画更新する
	if(draw_flg == 1)
	{
		DrawExec();
		draw_flg = 0;
	}

	return CWinApp::OnIdle(lCount);
}
