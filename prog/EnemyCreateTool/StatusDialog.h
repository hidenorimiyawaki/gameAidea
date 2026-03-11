#pragma once
#include "afxwin.h"


// CStatusDialog ダイアログ

class CStatusDialog : public CDialog
{
	DECLARE_DYNAMIC(CStatusDialog)

public:
	CStatusDialog(CWnd* pParent = NULL);   // 標準コンストラクタ
	virtual ~CStatusDialog();

// ダイアログ データ
	enum { IDD = IDD_STATUSDIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedButtonTest();
	afx_msg void OnBnClickedButtonStop();
	CListBox m_Char_List;
	short m_Edit_Char_Type;		// キャラクタ汎用値保存変数
	short m_Edit_Attack_Type;	// 攻撃タイプ汎用値保存変数
	short m_Edit_Move_Type;
	short m_Edit_Item_Type;
	short m_Edit_Hp;
	short m_Edit_Score;
	CComboBox m_Combo_Char;
	CComboBox m_Combo_Attack;
	CComboBox m_Combo_Move;
	CComboBox m_Combo_Item;
	virtual BOOL OnInitDialog();
	short m_Edit_Char_Num;
	short m_Edit_In_Frame;
	short m_Edit_Now_Point;
	short m_Edit_Total_Frame;
	short m_Edit_Point_X;
	short m_Edit_Point_Y;
	short m_Edit_Wait;
	short m_Edit_Frame;
	afx_msg void OnBnClickedButtonAddChar();
	afx_msg void OnBnClickedButtonDeleteChar();
	CScrollBar m_Scroll_Char;
	CScrollBar m_Scroll_Point;

	CBitmap			Bitmap;									// 仮想領域の絵を書くためのビットマップ
	CDC				memDC;									// 仮想領域をいじるためのデバイスコンテキストクラス
	CStatic m_Char_Window;
	afx_msg void OnBnClickedButtonInsert();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	void UpdatePointStatus();
};
