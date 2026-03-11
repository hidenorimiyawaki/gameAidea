// EnemyCreateToolView.cpp : CEnemyCreateToolView クラスの実装
//

#include "stdafx.h"
#include "EnemyCreateTool.h"

#include "EnemyCreateToolDoc.h"
#include "EnemyCreateToolView.h"
#include ".\enemycreatetoolview.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CEnemyCreateToolView

IMPLEMENT_DYNCREATE(CEnemyCreateToolView, CView)

BEGIN_MESSAGE_MAP(CEnemyCreateToolView, CView)
	// 標準印刷コマンド
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

// CEnemyCreateToolView コンストラクション/デストラクション

CEnemyCreateToolView::CEnemyCreateToolView()
{
	// TODO: 構築コードをここに追加します。

}

CEnemyCreateToolView::~CEnemyCreateToolView()
{
}

BOOL CEnemyCreateToolView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: この位置で CREATESTRUCT cs を修正して Window クラスまたはスタイルを
	//  修正してください。

	return CView::PreCreateWindow(cs);
}

// CEnemyCreateToolView 描画

void CEnemyCreateToolView::OnDraw(CDC* /*pDC*/)
{
	CEnemyCreateToolDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	// システムから描画要請が来たときようにフラグ立てる
	pApp->draw_flg = TRUE;
}


// CEnemyCreateToolView 印刷

BOOL CEnemyCreateToolView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// デフォルトの印刷準備
	return DoPreparePrinting(pInfo);
}

void CEnemyCreateToolView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 印刷前の特別な初期化処理を追加してください。
}

void CEnemyCreateToolView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 印刷後の後処理を追加してください。
}


// CEnemyCreateToolView 診断

#ifdef _DEBUG
void CEnemyCreateToolView::AssertValid() const
{
	CView::AssertValid();
}

void CEnemyCreateToolView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CEnemyCreateToolDoc* CEnemyCreateToolView::GetDocument() const // デバッグ以外のバージョンはインラインです。
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CEnemyCreateToolDoc)));
	return (CEnemyCreateToolDoc*)m_pDocument;
}
#endif //_DEBUG


// CEnemyCreateToolView メッセージ ハンドラ

void CEnemyCreateToolView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// 画面がダブルクリックされたらそこに移動中継ポイントを置く

	s16 i;

	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	if( pApp->point_cnt >= MAX_DATA ) return;

	// ほかのポイントに近いときは追加しない
	for( i = 0; i < pApp->point_cnt; i++ )
	{
		if( (pApp->point[i].x >= point.x+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2) - 6 &&
			 pApp->point[i].x <= point.x+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2) + 6 ) &&
			(pApp->point[i].y >= point.y+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2) + GetSystemMetrics(SM_CYCAPTION) - 6 &&
			 pApp->point[i].y <= point.y+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2) + GetSystemMetrics(SM_CYCAPTION) + 6 ))
		{
			break;
		}
	}
	if( i != pApp->point_cnt ) return;

	// システム領域の分だけずらして格納
	pApp->point[pApp->point_cnt].x = point.x+GetSystemMetrics(SM_CXFIXEDFRAME) * 2;
	pApp->point[pApp->point_cnt].y = point.y+GetSystemMetrics(SM_CYFIXEDFRAME) * 2
											+GetSystemMetrics(SM_CYCAPTION);

	// ポイントカウント加算
	pApp->point_cnt++;
	if( pApp->point_cnt >= MAX_DATA ) pApp->point_cnt = MAX_DATA;

	
	pApp->StatusDialog.m_Edit_Now_Point = pApp->point_cnt;
	pApp->StatusDialog.UpdatePointStatus();

	// ポイントが追加されたので再描画要請
	pApp->draw_flg = TRUE;

	CView::OnLButtonDblClk(nFlags, point);
}

void CEnemyCreateToolView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// ポイントが選択されたらドラッグできるようにする
	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	s16 i;

	// ポイントの判定チェック
	for( i = 0; i < pApp->point_cnt; i++ )
	{
		if( pApp->t_point == -1 && 
			(pApp->point[i].x >= point.x+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2) - 6 &&
			 pApp->point[i].x <= point.x+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2) + 6 ) &&
			(pApp->point[i].y >= point.y+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2) + GetSystemMetrics(SM_CYCAPTION) - 6 &&
			 pApp->point[i].y <= point.y+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2) + GetSystemMetrics(SM_CYCAPTION) + 6 ))
		{
			pApp->t_point = i;
			break;
		}
	}


	CView::OnLButtonDown(nFlags, point);
}

void CEnemyCreateToolView::OnLButtonUp(UINT nFlags, CPoint point)
{
	// ポイントが選択されたらドラッグを解除する
	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	// 未選択状態にする
	pApp->t_point = -1;

	// 一応再描画
	pApp->draw_flg = TRUE;

	CView::OnLButtonUp(nFlags, point);
}

void CEnemyCreateToolView::OnMouseMove(UINT nFlags, CPoint point)
{
	// ポイントが選択状態ならドラッグする
	CEnemyCreateToolApp* pApp = (CEnemyCreateToolApp*)AfxGetApp();// アプリケーションポインタを取得
	ASSERT_VALID(pApp);											  // エラーがないか判定

	if( pApp->t_point != -1 ){
		// 現在のマウスカーソルの位置に選択中のポイントを変更
		pApp->point[pApp->t_point].x = point.x+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2);
		pApp->point[pApp->t_point].y = point.y+(GetSystemMetrics(SM_CYFIXEDFRAME) * 2)+GetSystemMetrics(SM_CYCAPTION);

		// ダイアログのほうの座標も更新しとく
		pApp->StatusDialog.m_Edit_Point_X = (s16)pApp->point[pApp->t_point].x;
		pApp->StatusDialog.m_Edit_Point_Y = (s16)pApp->point[pApp->t_point].y;
		pApp->StatusDialog.UpdateData(false);

		// ポイントがずらされたので再描画要請
		pApp->draw_flg = TRUE;
	}

	CView::OnMouseMove(nFlags, point);
}
