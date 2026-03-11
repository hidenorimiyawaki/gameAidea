// StatusDialog.cpp : 実装ファイル
//

#include "stdafx.h"
#include "EnemyCreateTool.h"
#include "StatusDialog.h"
#include ".\statusdialog.h"


// CStatusDialog ダイアログ

IMPLEMENT_DYNAMIC(CStatusDialog, CDialog)
CStatusDialog::CStatusDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CStatusDialog::IDD, pParent)
	, m_Edit_Char_Type(0)
	, m_Edit_Attack_Type(0)
	, m_Edit_Move_Type(0)
	, m_Edit_Item_Type(0)
	, m_Edit_Hp(0)
	, m_Edit_Score(0)
	, m_Edit_Char_Num(0)
	, m_Edit_In_Frame(0)
	, m_Edit_Now_Point(0)
	, m_Edit_Total_Frame(0)
	, m_Edit_Point_X(0)
	, m_Edit_Point_Y(0)
	, m_Edit_Wait(0)
	, m_Edit_Frame(0)
{
}

CStatusDialog::~CStatusDialog()
{
}

void CStatusDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHARLIST, m_Char_List);
	DDX_Text(pDX, IDC_EDIT_CHAR_TYPE, m_Edit_Char_Type);
	DDX_Text(pDX, IDC_EDIT_ATTACK_TYPE, m_Edit_Attack_Type);
	DDX_Text(pDX, IDC_EDIT_MOVE_TYPE, m_Edit_Move_Type);
	DDX_Text(pDX, IDC_EDIT_ITEM_TYPE, m_Edit_Item_Type);
	DDX_Text(pDX, IDC_EDIT_HP, m_Edit_Hp);
	DDX_Text(pDX, IDC_EDIT_SCORE, m_Edit_Score);
	DDX_Control(pDX, IDC_COMBO_CHAR, m_Combo_Char);
	DDX_Control(pDX, IDC_COMBO_ATTACK, m_Combo_Attack);
	DDX_Control(pDX, IDC_COMBO_MOVE, m_Combo_Move);
	DDX_Control(pDX, IDC_COMBO_ITEM, m_Combo_Item);
	DDX_Text(pDX, IDC_EDIT_CHAR_NUM, m_Edit_Char_Num);
	DDX_Text(pDX, IDC_EDIT_IN_FRAME, m_Edit_In_Frame);
	DDX_Text(pDX, IDC_EDIT_NOW_POINT, m_Edit_Now_Point);
	DDX_Text(pDX, IDC_EDIT_TOTAL_FRAME, m_Edit_Total_Frame);
	DDX_Text(pDX, IDC_EDIT_POINT_X, m_Edit_Point_X);
	DDX_Text(pDX, IDC_EDIT_POINT_Y, m_Edit_Point_Y);
	DDX_Text(pDX, IDC_EDIT_WAIT, m_Edit_Wait);
	DDX_Text(pDX, IDC_EDIT_FRAME, m_Edit_Frame);
	DDX_Control(pDX, IDC_SCROLLBAR_CHAR, m_Scroll_Char);
	DDX_Control(pDX, IDC_SCROLL_POINT, m_Scroll_Point);
	DDX_Control(pDX, IDC_CHARWINDOW, m_Char_Window);
}


BEGIN_MESSAGE_MAP(CStatusDialog, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BUTTON_TEST, OnBnClickedButtonTest)
	ON_BN_CLICKED(IDC_BUTTON_STOP, OnBnClickedButtonStop)
	ON_BN_CLICKED(IDC_BUTTON_ADD_CHAR, OnBnClickedButtonAddChar)
	ON_BN_CLICKED(IDC_BUTTON_DELETE_CHAR, OnBnClickedButtonDeleteChar)
	ON_BN_CLICKED(IDC_BUTTON_INSERT, OnBnClickedButtonInsert)
	ON_WM_HSCROLL()
END_MESSAGE_MAP()


// CStatusDialog メッセージ ハンドラ

void CStatusDialog::OnBnClickedOk()
{
	// 念のためメッセージが飛んできても無視する
	return;

	//OnOK();
}

void CStatusDialog::OnBnClickedCancel()
{
	// 念のためメッセージが飛んできても無視する
	return;

	//OnCancel();
}

void CStatusDialog::OnBnClickedButtonTest()
{
	// 移動チェックの開始フラグを立てる
	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	pApp->move_test = TRUE;
}

void CStatusDialog::OnBnClickedButtonStop()
{	
	// 移動チェックの終了
	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	pApp->move_test = FALSE;
}

BOOL CStatusDialog::OnInitDialog()
{
	CDialog::OnInitDialog();

	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	CDC *pDC;																// デバイスコンテキスト用の取得用変数作成
	pDC = m_Char_Window.GetDC();											// デバイスコンテキスト取得
	memDC.CreateCompatibleDC(pDC);											// 仮想画面用メンバ変数(メモリDC)に描画許可設定	
	Bitmap.CreateCompatibleBitmap(pDC,256,256);								// 仮想ビットマップ領域作成
	memDC.SelectObject(&Bitmap);											// メモリDCに仮想ビットマップ領域を関連付け
	memDC.ExtFloodFill(0,0,RGB(0,0,0),FLOODFILLSURFACE);					// メモリDCを白で初期化
	ReleaseDC(pDC);															// デバイスコンテキスト開放	
//	pApp->DrawAnimeTest();													// 最初の描画

	// キャラクタ設定コンボボックスの中身設定
	m_Combo_Char.InsertString(0,"ノーマル");	
	m_Combo_Char.InsertString(1,"無敵");
	m_Combo_Char.InsertString(2,"フレームまで無敵");		
	m_Combo_Char.InsertString(3,"フレームまで攻撃無効");
	m_Combo_Char.InsertString(4,"フレームで自爆");	
	m_Combo_Char.InsertString(5,"フレームで特攻");

	m_Combo_Char.SetCurSel(0);

	// キャラクタ設定コンボボックスの中身設定
	m_Combo_Attack.InsertString(0,"ランダムに発射");	
	m_Combo_Attack.InsertString(1,"死亡時に発射");
	m_Combo_Attack.InsertString(2,"死亡時にばら撒き");	
	m_Combo_Attack.InsertString(3,"フレームごとに発射");
	m_Combo_Attack.InsertString(4,"フレームごとにばら撒き");	
	m_Combo_Attack.InsertString(5,"フレームで発射");
	m_Combo_Attack.InsertString(6,"フレームでばら撒き");	
	m_Combo_Attack.InsertString(7,"以下の高さで発射");
	m_Combo_Attack.InsertString(8,"以下の高さでばら撒き");
	m_Combo_Attack.InsertString(9,"撃たない");

	m_Combo_Attack.SetCurSel(0);

	// 移動方法設定コンボボックスの中身設定
	m_Combo_Move.InsertString(0,"リニアに移動");	
	m_Combo_Move.InsertString(1,"エルミートに移動");
	m_Combo_Move.InsertString(2,"ベジエに移動");
	m_Combo_Move.InsertString(3,"フレームで消える");
	m_Combo_Move.InsertString(4,"ポイント間をワープ");

	m_Combo_Move.SetCurSel(0);

	// アイテム設定コンボボックスの中身設定
	m_Combo_Item.InsertString(0,"無し");	
	m_Combo_Item.InsertString(1,"パワーアップ");
	m_Combo_Item.InsertString(2,"ボム");
	m_Combo_Item.InsertString(3,"点プラスアイテム");

	m_Combo_Item.SetCurSel(0);


//	m_Scroll_Char.EnableScrollBar(ESB_ENABLE_BOTH);
	m_Scroll_Char.SetScrollRange( 0, MAX_DATA, TRUE );
//	m_Scroll_Point.EnableScrollBar(ESB_ENABLE_BOTH);
	m_Scroll_Point.SetScrollRange( 0, MAX_DATA, TRUE );

	return TRUE;  // return TRUE unless you set the focus to a control
	// 例外 : OCX プロパティ ページは必ず FALSE を返します。
}

void CStatusDialog::OnBnClickedButtonAddChar()
{
	// 作成したデータの追加
	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	// データ数が限界ならば何もしない
	if( pApp->data_cnt >= MAX_DATA ) return;

	// データをリストに追加

	// データ数を加算
	pApp->data_cnt++;
	if( pApp->data_cnt >= MAX_DATA ) pApp->data_cnt = MAX_DATA;
}

void CStatusDialog::OnBnClickedButtonDeleteChar()
{
	// 作成したデータの削除
	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	// データがない場合は何もしない
	if( pApp->data_cnt <= 0 ) return;

	// データをリストに追加

	// データの数をマイナスする
	pApp->data_cnt--;
	if( pApp->data_cnt <= 0 ) pApp->data_cnt = 0;
}

void CStatusDialog::OnBnClickedButtonInsert()
{
	// 作成したデータの追加
	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	// データ数が限界ならば何もしない
	if( pApp->data_cnt >= MAX_DATA ) return;

	// 現在のリストのカウンタの位置＋１の場所にデータを追加

	// データ数を加算
	pApp->data_cnt++;
	if( pApp->data_cnt >= MAX_DATA ) pApp->data_cnt = MAX_DATA;
}

void CStatusDialog::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// スクロールの現在値をエディットボックスに反映

	if( (CScrollBar*)pScrollBar == &m_Scroll_Char )
	{
	//	m_Edit_Char_Num = pScrollBar->GetScrollPos();
	//	m_Edit_Char_Num++;
		UpdateData(false);
	}
	else if( (CScrollBar*)pScrollBar == &m_Scroll_Point )
	{
		m_Edit_Now_Point = pScrollBar->GetScrollPos();
		UpdateData(false);
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CStatusDialog::UpdatePointStatus()
{
	
	// 作成したデータの追加
	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	s16 point;

	// ポイントがドラッグされてる場合は選択中のポイントの情報を、
	// そうでない場合はデータカウントのバーから表示中のデータ情報取得
	if(pApp->t_point == -1) point = m_Edit_Char_Num;
	else point = pApp->t_point;

	// ポイント番号更新
	m_Edit_Now_Point = point;
	m_Scroll_Point.SetScrollPos( point );

	// ポイント座標更新
	m_Edit_Point_X = (s16)pApp->point[point].x;
	m_Edit_Point_Y = (s16)pApp->point[point].y;

	UpdateData(false);
}
