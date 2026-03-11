#include "afxcmn.h"
#include "afxwin.h"
#pragma once


// CEditDialog ダイアログ

class CEditDialog : public CDialog
{
	DECLARE_DYNAMIC(CEditDialog)

public:
	CEditDialog(CWnd* pParent = NULL);   // 標準コンストラクタ
	virtual ~CEditDialog();

// ダイアログ データ
	enum { IDD = IDD_EDIT_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート

	DECLARE_MESSAGE_MAP()
public:
	CSliderCtrl m_Edit_Slider_Num;
	CSliderCtrl m_Edit_Slider_Size;
	CSliderCtrl m_Edit_Slider_Time;
	CSliderCtrl m_Edit_Slider_Pos_X;
	CSliderCtrl m_Edit_Slider_Pos_Y;
	CSliderCtrl m_Edit_Slider_Pos_Z;
	CSliderCtrl m_Edit_Slider_Dir_X;
	CSliderCtrl m_Edit_Slider_Dir_Y;
	CSliderCtrl m_Edit_Slider_Dir_Z;
	CSliderCtrl m_Edit_Slider_Gravity;
	int m_Edit_Num;
	float m_Edit_Scale;
	int m_Edit_Time;
	float m_Edit_Pos_X;
	float m_Edit_Pos_Y;
	float m_Edit_Pos_Z;
	float m_Edit_Dir_X;
	float m_Edit_Dir_Y;
	float m_Edit_Dir_Z;
	float m_Edit_Gravity;
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	float m_Edit_Range_X;
	float m_Edit_Range_Y;
	float m_Edit_Range_Z;
	CSliderCtrl m_Edit_Slider_Range_X;
	CSliderCtrl m_Edit_Slider_Range_Y;
	CSliderCtrl m_Edit_Slider_Range_Z;
	CButton m_Check_Side_X;
	CButton m_Check_Side_Y;
	CButton m_Check_Side_Z;
	CButton m_Check_Add_Alpha;
	CButton m_Check_Alpha;
	CButton m_Check_Size;
	float m_Edit_Speed;
	CSliderCtrl m_Edit_Slider_Speed;
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnBnClickedRadioPos();
	afx_msg void OnBnClickedRadioRot();
	afx_msg void OnBnClickedRadioScale();
};
