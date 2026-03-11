// EnemyCreateToolView.h : CEnemyCreateToolView クラスのインターフェイス
//


#pragma once


class CEnemyCreateToolView : public CView
{
protected: // シリアル化からのみ作成します。
	CEnemyCreateToolView();
	DECLARE_DYNCREATE(CEnemyCreateToolView)

// 属性
public:
	CEnemyCreateToolDoc* GetDocument() const;

// 操作
public:

// オーバーライド
	public:
	virtual void OnDraw(CDC* pDC);  // このビューを描画するためにオーバーライドされます。
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 実装
public:
	virtual ~CEnemyCreateToolView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成された、メッセージ割り当て関数
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};

#ifndef _DEBUG  // EnemyCreateToolView.cpp のデバッグ バージョン
inline CEnemyCreateToolDoc* CEnemyCreateToolView::GetDocument() const
   { return reinterpret_cast<CEnemyCreateToolDoc*>(m_pDocument); }
#endif

