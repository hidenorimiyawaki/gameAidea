// EditDialog.cpp : 実装ファイル
//

#include "stdafx.h"
#include "test.h"
#include "EditDialog.h"
#include ".\editdialog.h"


// CEditDialog ダイアログ

IMPLEMENT_DYNAMIC(CEditDialog, CDialog)
CEditDialog::CEditDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CEditDialog::IDD, pParent)
	, m_Edit_Num(0)
	, m_Edit_Scale(0)
	, m_Edit_Time(0)
	, m_Edit_Pos_X(0)
	, m_Edit_Pos_Y(0)
	, m_Edit_Pos_Z(0)
	, m_Edit_Dir_X(0)
	, m_Edit_Dir_Y(0)
	, m_Edit_Dir_Z(0)
	, m_Edit_Gravity(0)
	, m_Edit_Range_X(0)
	, m_Edit_Range_Y(0)
	, m_Edit_Range_Z(0)
	, m_Edit_Speed(0)
{
}

CEditDialog::~CEditDialog()
{
}

void CEditDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SLIDER_NUM, m_Edit_Slider_Num);
	DDX_Control(pDX, IDC_SLIDER_SIZE, m_Edit_Slider_Size);
	DDX_Control(pDX, IDC_SLIDER_TIME, m_Edit_Slider_Time);
	DDX_Control(pDX, IDC_SLIDER_POS_X, m_Edit_Slider_Pos_X);
	DDX_Control(pDX, IDC_SLIDER_POS_Y, m_Edit_Slider_Pos_Y);
	DDX_Control(pDX, IDC_SLIDER_POS_Z, m_Edit_Slider_Pos_Z);
	DDX_Control(pDX, IDC_SLIDER_DIR_X, m_Edit_Slider_Dir_X);
	DDX_Control(pDX, IDC_SLIDER_DIR_Y, m_Edit_Slider_Dir_Y);
	DDX_Control(pDX, IDC_SLIDER_DIR_Z, m_Edit_Slider_Dir_Z);
	DDX_Control(pDX, IDC_SLIDER_GRAVITY, m_Edit_Slider_Gravity);
	DDX_Control(pDX, IDC_SLIDER_RANGE_X, m_Edit_Slider_Range_X);
	DDX_Control(pDX, IDC_SLIDER_RANGE_Y, m_Edit_Slider_Range_Y);
	DDX_Control(pDX, IDC_SLIDER_RANGE_Z, m_Edit_Slider_Range_Z);
	DDX_Control(pDX, IDC_CHECK_SIDE_X, m_Check_Side_X);
	DDX_Control(pDX, IDC_CHECK_SIDE_Y, m_Check_Side_Y);
	DDX_Control(pDX, IDC_CHECK_SIDE_Z, m_Check_Side_Z);
	DDX_Control(pDX, IDC_CHECK_ADD_ALPHA, m_Check_Add_Alpha);
	DDX_Control(pDX, IDC_CHECK_ALPHA, m_Check_Alpha);
	DDX_Control(pDX, IDC_CHECK_SIZE, m_Check_Size);
	DDX_Control(pDX, IDC_SLIDER_SPEED, m_Edit_Slider_Speed);
	DDX_Text(pDX, IDC_EDIT_NUM, m_Edit_Num);
	DDX_Text(pDX, IDC_EDIT_SIZE, m_Edit_Scale);
	DDX_Text(pDX, IDC_EDIT_TIME, m_Edit_Time);
	DDX_Text(pDX, IDC_EDIT_POS_X, m_Edit_Pos_X);
	DDX_Text(pDX, IDC_EDIT_POS_Y, m_Edit_Pos_Y);
	DDX_Text(pDX, IDC_EDIT_POS_Z, m_Edit_Pos_Z);
	DDX_Text(pDX, IDC_EDIT_DIR_X, m_Edit_Dir_X);
	DDX_Text(pDX, IDC_EDIT_DIR_Y, m_Edit_Dir_Y);
	DDX_Text(pDX, IDC_EDIT_DIR_Z, m_Edit_Dir_Z);
	DDX_Text(pDX, IDC_EDIT_GRAVITY, m_Edit_Gravity);
	DDX_Text(pDX, IDC_EDIT_RANGE_X, m_Edit_Range_X);
	DDX_Text(pDX, IDC_EDIT_RANGE_Y, m_Edit_Range_Y);
	DDX_Text(pDX, IDC_EDIT_RANGE_Z, m_Edit_Range_Z);
	DDX_Text(pDX, IDC_EDIT_SPEED, m_Edit_Speed);
}


BEGIN_MESSAGE_MAP(CEditDialog, CDialog)
	ON_WM_HSCROLL()
	ON_WM_KILLFOCUS()
END_MESSAGE_MAP()


// CEditDialog メッセージ ハンドラ

BOOL CEditDialog::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO :  ここに初期化を追加してください
	m_Edit_Slider_Num.SetRange(1, PARTICLE_MAX, true);
	m_Edit_Slider_Num.SetPageSize(1);	m_Edit_Slider_Num.SetLineSize(1);	m_Edit_Slider_Num.SetPos(0);
	m_Edit_Slider_Num.SetPos(100);

	m_Edit_Slider_Time.SetRange(1, 1200, true);
	m_Edit_Slider_Time.SetPageSize(1);	m_Edit_Slider_Time.SetLineSize(1);	m_Edit_Slider_Time.SetPos(0);
	m_Edit_Slider_Time.SetPos(60);

	m_Edit_Slider_Size.SetRange(1, (PARTICLE_MAX_SCALE)*100, true);
	m_Edit_Slider_Size.SetPageSize(1);	m_Edit_Slider_Size.SetLineSize(1);	m_Edit_Slider_Size.SetPos(0);
	m_Edit_Slider_Size.SetPos(100);

	m_Edit_Slider_Pos_X.SetRange(SCROLL_MIN, SCROLL_MAX, true);
	m_Edit_Slider_Pos_X.SetPageSize(1);	m_Edit_Slider_Pos_X.SetLineSize(1);	m_Edit_Slider_Pos_X.SetPos(0);
	m_Edit_Slider_Pos_X.SetPos(0);

	m_Edit_Slider_Pos_Y.SetRange(SCROLL_MIN, SCROLL_MAX, true);
	m_Edit_Slider_Pos_Y.SetPageSize(1);	m_Edit_Slider_Pos_Y.SetLineSize(1);	m_Edit_Slider_Pos_Y.SetPos(0);
	m_Edit_Slider_Pos_Y.SetPos(0);

	m_Edit_Slider_Pos_Z.SetRange(SCROLL_MIN, SCROLL_MAX, true);
	m_Edit_Slider_Pos_Z.SetPageSize(1);	m_Edit_Slider_Pos_Z.SetLineSize(1);	m_Edit_Slider_Pos_Z.SetPos(0);
	m_Edit_Slider_Pos_Z.SetPos(0);

	m_Edit_Slider_Dir_X.SetRange(SCROLL_MIN, SCROLL_MAX, true);
	m_Edit_Slider_Dir_X.SetPageSize(1);	m_Edit_Slider_Dir_X.SetLineSize(1);	m_Edit_Slider_Dir_X.SetPos(0);
	m_Edit_Slider_Dir_X.SetPos(0);

	m_Edit_Slider_Dir_Y.SetRange(SCROLL_MIN, SCROLL_MAX, true);
	m_Edit_Slider_Dir_Y.SetPageSize(1);	m_Edit_Slider_Dir_Y.SetLineSize(1);	m_Edit_Slider_Dir_Y.SetPos(0);
	m_Edit_Slider_Dir_Y.SetPos(0);

	m_Edit_Slider_Dir_Z.SetRange(SCROLL_MIN, SCROLL_MAX, true);
	m_Edit_Slider_Dir_Z.SetPageSize(1);	m_Edit_Slider_Dir_Z.SetLineSize(1);	m_Edit_Slider_Dir_Z.SetPos(0);
	m_Edit_Slider_Dir_Z.SetPos(0);

	m_Edit_Slider_Gravity.SetRange(-10000, 10000, true);
	m_Edit_Slider_Gravity.SetPageSize(1);	m_Edit_Slider_Gravity.SetLineSize(1);	m_Edit_Slider_Gravity.SetPos(0);
	m_Edit_Slider_Gravity.SetPos(0);

	m_Edit_Slider_Range_X.SetRange(SCROLL_MIN, SCROLL_MAX, true);
	m_Edit_Slider_Range_X.SetPageSize(1);	m_Edit_Slider_Range_X.SetLineSize(1);	m_Edit_Slider_Range_X.SetPos(0);
	m_Edit_Slider_Range_X.SetPos(0);

	m_Edit_Slider_Range_Y.SetRange(SCROLL_MIN, SCROLL_MAX, true);
	m_Edit_Slider_Range_Y.SetPageSize(1);	m_Edit_Slider_Range_Y.SetLineSize(1);	m_Edit_Slider_Range_Y.SetPos(0);
	m_Edit_Slider_Range_Y.SetPos(0);

	m_Edit_Slider_Range_Z.SetRange(SCROLL_MIN, SCROLL_MAX, true);
	m_Edit_Slider_Range_Z.SetPageSize(1);	m_Edit_Slider_Range_Z.SetLineSize(1);	m_Edit_Slider_Range_Z.SetPos(0);
	m_Edit_Slider_Range_Z.SetPos(0);

	m_Edit_Slider_Speed.SetRange(1, 5000, true);
	m_Edit_Slider_Speed.SetPageSize(1);	m_Edit_Slider_Speed.SetLineSize(1);	m_Edit_Slider_Speed.SetPos(0);
	m_Edit_Slider_Speed.SetPos(100);


	m_Edit_Num = m_Edit_Slider_Num.GetPos();
	m_Edit_Scale = m_Edit_Slider_Size.GetPos()*0.01f;
	m_Edit_Time = m_Edit_Slider_Time.GetPos();

	m_Edit_Pos_X = m_Edit_Slider_Pos_X.GetPos()*0.01f;
	m_Edit_Pos_Y = m_Edit_Slider_Pos_Y.GetPos()*0.01f;
	m_Edit_Pos_Z = m_Edit_Slider_Pos_Z.GetPos()*0.01f;

	m_Edit_Dir_X = m_Edit_Slider_Dir_X.GetPos()*0.01f;
	m_Edit_Dir_Y = m_Edit_Slider_Dir_Y.GetPos()*0.01f;
	m_Edit_Dir_Z = m_Edit_Slider_Dir_Z.GetPos()*0.01f;

	m_Edit_Range_X = m_Edit_Slider_Range_X.GetPos()*0.01f;
	m_Edit_Range_Y = m_Edit_Slider_Range_Y.GetPos()*0.01f;
	m_Edit_Range_Z = m_Edit_Slider_Range_Z.GetPos()*0.01f;

	m_Edit_Gravity = m_Edit_Slider_Gravity.GetPos()*0.01f;

	m_Edit_Speed = m_Edit_Slider_Speed.GetPos()*0.01f;


	m_Check_Alpha.SetCheck(true);
	m_Check_Add_Alpha.SetCheck(true);

	UpdateData(false);		// コントロールに反映	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 例外 : OCX プロパティ ページは必ず FALSE を返します。
}

BOOL CEditDialog::PreTranslateMessage(MSG* pMsg)
{
	CtestApp* pApp = (CtestApp*)AfxGetApp();
	ASSERT_VALID(pApp);
	POSITION3 pos;

	// TODO : ここに特定なコードを追加するか、もしくは基本クラスを呼び出してください。
	switch(pMsg->message) {
	case WM_KEYDOWN:
		switch(pMsg->wParam) {
		case VK_RETURN:	
			UpdateData(true);		// コントロールに反映
			if(m_Edit_Num < 1) m_Edit_Num = 1;
			else if(m_Edit_Num > PARTICLE_MAX) m_Edit_Num = PARTICLE_MAX;
			m_Edit_Slider_Num.SetPos(m_Edit_Num);
	
			if(m_Edit_Scale < 0.01f) m_Edit_Scale = 0.01f;
			else if(m_Edit_Scale > 50.0f) m_Edit_Scale = 50.0f;
			m_Edit_Slider_Size.SetPos((int)(m_Edit_Scale * 100.0f));

			if(m_Edit_Time < 1) m_Edit_Time = 1;
			else if(m_Edit_Time > 1200) m_Edit_Time = 1200;
			m_Edit_Slider_Time.SetPos(m_Edit_Time);

			if(m_Edit_Pos_X < SCROLL_MIN*0.01f) m_Edit_Pos_X = SCROLL_MIN*0.01f;
			else if(m_Edit_Pos_X > SCROLL_MAX*0.01f) m_Edit_Pos_X = SCROLL_MAX*0.01f;
			m_Edit_Slider_Pos_X.SetPos((int)(m_Edit_Pos_X * 100.0f));

			if(m_Edit_Pos_Y < SCROLL_MIN*0.01f) m_Edit_Pos_Y = SCROLL_MIN*0.01f;
			else if(m_Edit_Pos_Y > SCROLL_MAX*0.01f) m_Edit_Pos_Y = SCROLL_MAX*0.01f;
			m_Edit_Slider_Pos_Y.SetPos((int)(m_Edit_Pos_Y * 100.0f));

			if(m_Edit_Pos_Z < SCROLL_MIN*0.01f) m_Edit_Pos_Z = SCROLL_MIN*0.01f;
			else if(m_Edit_Pos_Z > SCROLL_MAX*0.01f) m_Edit_Pos_Z = SCROLL_MAX*0.01f;
			m_Edit_Slider_Pos_Z.SetPos((int)(m_Edit_Pos_Z * 100.0f));

			if(m_Edit_Dir_X < SCROLL_MIN*0.01f) m_Edit_Dir_X = SCROLL_MIN*0.01f;
			else if(m_Edit_Dir_X > SCROLL_MAX*0.01f) m_Edit_Dir_X = SCROLL_MAX*0.01f;
			m_Edit_Slider_Dir_X.SetPos((int)(m_Edit_Dir_X * 100.0f));

			if(m_Edit_Dir_Y < SCROLL_MIN*0.01f) m_Edit_Dir_Y = SCROLL_MIN*0.01f;
			else if(m_Edit_Dir_Y > SCROLL_MAX*0.01f) m_Edit_Dir_Y = SCROLL_MAX*0.01f;
			m_Edit_Slider_Dir_Y.SetPos((int)(m_Edit_Dir_Y * 100.0f));

			if(m_Edit_Dir_Z < SCROLL_MIN*0.01f) m_Edit_Dir_Z = SCROLL_MIN*0.01f;
			else if(m_Edit_Dir_Z > SCROLL_MAX*0.01f) m_Edit_Dir_Z = SCROLL_MAX*0.01f;
			m_Edit_Slider_Dir_Z.SetPos((int)(m_Edit_Dir_Z * 100.0f));

			if(m_Edit_Range_X < SCROLL_MIN*0.01f) m_Edit_Range_X = SCROLL_MIN*0.01f;
			else if(m_Edit_Range_X > SCROLL_MAX*0.01f) m_Edit_Range_X = SCROLL_MAX*0.01f;
			m_Edit_Slider_Range_X.SetPos((int)(m_Edit_Range_X * 100.0f));

			if(m_Edit_Range_Y < SCROLL_MIN*0.01f) m_Edit_Range_Y = SCROLL_MIN*0.01f;
			else if(m_Edit_Range_Y > SCROLL_MAX*0.01f) m_Edit_Range_Y = SCROLL_MAX*0.01f;
			m_Edit_Slider_Range_Y.SetPos((int)(m_Edit_Range_Y * 100.0f));

			if(m_Edit_Range_Z < SCROLL_MIN*0.01f) m_Edit_Range_Z = SCROLL_MIN*0.01f;
			else if(m_Edit_Range_Z > SCROLL_MAX*0.01f) m_Edit_Range_Z = SCROLL_MAX*0.01f;
			m_Edit_Slider_Range_Z.SetPos((int)(m_Edit_Range_Z * 100.0f));

			if(m_Edit_Gravity < -10000*0.01f) m_Edit_Gravity = -10000*0.01f;
			else if(m_Edit_Gravity > 10000*0.01f) m_Edit_Gravity = 10000*0.01f;
			m_Edit_Slider_Gravity.SetPos((int)(m_Edit_Gravity * 100.0f));

			if(m_Edit_Speed < 1*0.01f) m_Edit_Speed = 1*0.01f;
			else if(m_Edit_Speed > 5000*0.01f) m_Edit_Speed = 5000*0.01f;
			m_Edit_Slider_Speed.SetPos((int)(m_Edit_Speed * 100.0f));
			UpdateData(false);		// コントロールに反映	

			pos.x = m_Edit_Pos_X; pos.y = m_Edit_Pos_Y; pos.z = m_Edit_Pos_Z;
			for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
				pApp->particle[i].EffectSet(&pos);
			}

			return true;
		case VK_ESCAPE:		return true;	// 「押されてなかった事にする」
		}
		break;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CEditDialog::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	float work;
	POSITION3 pos;
	// アプリケーションオブジェクトのポインタを取得
	CtestApp* pApp = (CtestApp*)AfxGetApp();
	ASSERT_VALID(pApp);

	// TODO : ここにメッセージ ハンドラ コードを追加するか、既定の処理を呼び出します。
	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Num) {
		m_Edit_Num = m_Edit_Slider_Num.GetPos();
		pos.x = m_Edit_Pos_X; pos.y = m_Edit_Pos_Y; pos.z = m_Edit_Pos_Z;
		for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
			pApp->particle[i].EffectSet(&pos);
		}
	}
	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Size){
		m_Edit_Scale = m_Edit_Slider_Size.GetPos()*0.01f;
		for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
			pApp->particle[i].scale = m_Edit_Scale;
		}

	}
	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Time){
		m_Edit_Time = m_Edit_Slider_Time.GetPos();
		for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
			pApp->particle[i].effect_cnt = m_Edit_Time;
		}
	}

	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Pos_X){
		UpdateData(true);
		work = m_Edit_Pos_X;
		m_Edit_Pos_X = m_Edit_Slider_Pos_X.GetPos()*0.01f;
		pApp->direct_x.mainbord->SetMove((m_Edit_Pos_X-work)*-1,0,0);
	}
	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Pos_Y){
		UpdateData(true);
		work = m_Edit_Pos_Y;
		m_Edit_Pos_Y = m_Edit_Slider_Pos_Y.GetPos()*0.01f;
		pApp->direct_x.mainbord->SetMove(0,(m_Edit_Pos_Y-work)*-1,0);
	}
	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Pos_Z){
		UpdateData(true);
		work = m_Edit_Pos_Z;
		m_Edit_Pos_Z = m_Edit_Slider_Pos_Z.GetPos()*0.01f;
		pApp->direct_x.mainbord->SetMove(0,0,(m_Edit_Pos_Z-work)*-1);
	}

	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Dir_X){
		UpdateData(true);
		work = m_Edit_Dir_X;
		m_Edit_Dir_X = m_Edit_Slider_Dir_X.GetPos()*0.01f;
		pApp->direct_x.mainbord->SetMove((m_Edit_Dir_X-work)*-1,0,0);
	}
	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Dir_Y){
		UpdateData(true);
		work = m_Edit_Dir_Y;
		m_Edit_Dir_Y = m_Edit_Slider_Dir_Y.GetPos()*0.01f;
		pApp->direct_x.mainbord->SetMove(0,(m_Edit_Dir_Y-work)*-1,0);
	}
	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Dir_Z){
		UpdateData(true);
		work = m_Edit_Dir_Z;
		m_Edit_Dir_Z = m_Edit_Slider_Dir_Z.GetPos()*0.01f;
		pApp->direct_x.mainbord->SetMove(0,0,(m_Edit_Dir_Z-work)*-1);
	}

	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Range_X){
		m_Edit_Range_X = m_Edit_Slider_Range_X.GetPos()*0.01f;
		for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
			pApp->particle[i].rangex = m_Edit_Range_X;
			pApp->particle[i].rangey = m_Edit_Range_Y;
			pApp->particle[i].rangez = m_Edit_Range_Z;
		}
	}
	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Range_Y){
		m_Edit_Range_Y = m_Edit_Slider_Range_Y.GetPos()*0.01f;
		for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
			pApp->particle[i].rangex = m_Edit_Range_X;
			pApp->particle[i].rangey = m_Edit_Range_Y;
			pApp->particle[i].rangez = m_Edit_Range_Z;
		}
	}
	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Range_Z){
		m_Edit_Range_Z = m_Edit_Slider_Range_Z.GetPos()*0.01f;
		for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
			pApp->particle[i].rangex = m_Edit_Range_X;
			pApp->particle[i].rangey = m_Edit_Range_Y;
			pApp->particle[i].rangez = m_Edit_Range_Z;
		}
	}

	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Gravity) {
		m_Edit_Gravity = m_Edit_Slider_Gravity.GetPos()*0.01f;
		for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
			pApp->particle[i].effect_cnt = m_Edit_Time;
			pApp->particle[i].scale = m_Edit_Scale;
			pApp->particle[i].gravity = m_Edit_Gravity;
		}
	}

	if((CSliderCtrl*)pScrollBar == &m_Edit_Slider_Speed) {
		m_Edit_Speed = m_Edit_Slider_Speed.GetPos()*0.01f;
		for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
			pApp->particle[i].speed = m_Edit_Speed;
		}
	}
	UpdateData(false);		// コントロールに反映	


	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CEditDialog::OnKillFocus(CWnd* pNewWnd)
{
	CDialog::OnKillFocus(pNewWnd);

	CtestApp* pApp = (CtestApp*)AfxGetApp();
	ASSERT_VALID(pApp);
	POSITION3 pos;
	// TODO : ここにメッセージ ハンドラ コードを追加します。
	UpdateData(true);		// コントロールに反映
	if(m_Edit_Num < 1) m_Edit_Num = 1;
	else if(m_Edit_Num > PARTICLE_MAX) m_Edit_Num = PARTICLE_MAX;
	m_Edit_Slider_Num.SetPos(m_Edit_Num);

	if(m_Edit_Scale < 0.01f) m_Edit_Scale = 0.01f;
	else if(m_Edit_Scale > 50.0f) m_Edit_Scale = 50.0f;
	m_Edit_Slider_Size.SetPos((int)(m_Edit_Scale * 100.0f));

	if(m_Edit_Time < 1) m_Edit_Time = 1;
	else if(m_Edit_Time > 1200) m_Edit_Time = 1200;
	m_Edit_Slider_Time.SetPos(m_Edit_Time);

	if(m_Edit_Pos_X < SCROLL_MIN*0.01f) m_Edit_Pos_X = SCROLL_MIN*0.01f;
	else if(m_Edit_Pos_X > SCROLL_MAX*0.01f) m_Edit_Pos_X = SCROLL_MAX*0.01f;
	m_Edit_Slider_Pos_X.SetPos((int)(m_Edit_Pos_X * 100.0f));

	if(m_Edit_Pos_Y < SCROLL_MIN*0.01f) m_Edit_Pos_Y = SCROLL_MIN*0.01f;
	else if(m_Edit_Pos_Y > SCROLL_MAX*0.01f) m_Edit_Pos_Y = SCROLL_MAX*0.01f;
	m_Edit_Slider_Pos_Y.SetPos((int)(m_Edit_Pos_Y * 100.0f));

	if(m_Edit_Pos_Z < SCROLL_MIN*0.01f) m_Edit_Pos_Z = SCROLL_MIN*0.01f;
	else if(m_Edit_Pos_Z > SCROLL_MAX*0.01f) m_Edit_Pos_Z = SCROLL_MAX*0.01f;
	m_Edit_Slider_Pos_Z.SetPos((int)(m_Edit_Pos_Z * 100.0f));

	if(m_Edit_Dir_X < SCROLL_MIN*0.01f) m_Edit_Dir_X = SCROLL_MIN*0.01f;
	else if(m_Edit_Dir_X > SCROLL_MAX*0.01f) m_Edit_Dir_X = SCROLL_MAX*0.01f;
	m_Edit_Slider_Dir_X.SetPos((int)(m_Edit_Dir_X * 100.0f));

	if(m_Edit_Dir_Y < SCROLL_MIN*0.01f) m_Edit_Dir_Y = SCROLL_MIN*0.01f;
	else if(m_Edit_Dir_Y > SCROLL_MAX*0.01f) m_Edit_Dir_Y = SCROLL_MAX*0.01f;
	m_Edit_Slider_Dir_Y.SetPos((int)(m_Edit_Dir_Y * 100.0f));

	if(m_Edit_Dir_Z < SCROLL_MIN*0.01f) m_Edit_Dir_Z = SCROLL_MIN*0.01f;
	else if(m_Edit_Dir_Z > SCROLL_MAX*0.01f) m_Edit_Dir_Z = SCROLL_MAX*0.01f;
	m_Edit_Slider_Dir_Z.SetPos((int)(m_Edit_Dir_Z * 100.0f));

	if(m_Edit_Range_X < SCROLL_MIN*0.01f) m_Edit_Range_X = SCROLL_MIN*0.01f;
	else if(m_Edit_Range_X > SCROLL_MAX*0.01f) m_Edit_Range_X = SCROLL_MAX*0.01f;
	m_Edit_Slider_Range_X.SetPos((int)(m_Edit_Range_X * 100.0f));

	if(m_Edit_Range_Y < SCROLL_MIN*0.01f) m_Edit_Range_Y = SCROLL_MIN*0.01f;
	else if(m_Edit_Range_Y > SCROLL_MAX*0.01f) m_Edit_Range_Y = SCROLL_MAX*0.01f;
	m_Edit_Slider_Range_Y.SetPos((int)(m_Edit_Range_Y * 100.0f));

	if(m_Edit_Range_Z < SCROLL_MIN*0.01f) m_Edit_Range_Z = SCROLL_MIN*0.01f;
	else if(m_Edit_Range_Z > SCROLL_MAX*0.01f) m_Edit_Range_Z = SCROLL_MAX*0.01f;
	m_Edit_Slider_Range_Z.SetPos((int)(m_Edit_Range_Z * 100.0f));

	if(m_Edit_Gravity < -10000*0.01f) m_Edit_Gravity = -10000*0.01f;
	else if(m_Edit_Gravity > 10000*0.01f) m_Edit_Gravity = 10000*0.01f;
	m_Edit_Slider_Gravity.SetPos((int)(m_Edit_Gravity * 100.0f));

	if(m_Edit_Speed < 1*0.01f) m_Edit_Speed = 1*0.01f;
	else if(m_Edit_Speed > 5000*0.01f) m_Edit_Speed = 5000*0.01f;
	m_Edit_Slider_Speed.SetPos((int)(m_Edit_Speed * 100.0f));
	UpdateData(false);		// コントロールに反映	

	pos.x = m_Edit_Pos_X; pos.y = m_Edit_Pos_Y; pos.z = m_Edit_Pos_Z;
	for(int i = 0;i< pApp->EditDialog.m_Edit_Num;i++){
		pApp->particle[i].EffectSet(&pos);
	}

}
