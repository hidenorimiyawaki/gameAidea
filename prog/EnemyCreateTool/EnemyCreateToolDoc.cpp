// EnemyCreateToolDoc.cpp : CEnemyCreateToolDoc クラスの実装
//

#include "stdafx.h"
#include "EnemyCreateTool.h"

#include "EnemyCreateToolDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CEnemyCreateToolDoc

IMPLEMENT_DYNCREATE(CEnemyCreateToolDoc, CDocument)

BEGIN_MESSAGE_MAP(CEnemyCreateToolDoc, CDocument)
END_MESSAGE_MAP()


// CEnemyCreateToolDoc コンストラクション/デストラクション

CEnemyCreateToolDoc::CEnemyCreateToolDoc()
{
	// TODO: この位置に１度だけ呼ばれる構築用のコードを追加してください。

}

CEnemyCreateToolDoc::~CEnemyCreateToolDoc()
{
}

BOOL CEnemyCreateToolDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: この位置に再初期化処理を追加してください。
	// (SDI ドキュメントはこのドキュメントを再利用します。)

	return TRUE;
}




// CEnemyCreateToolDoc シリアル化

void CEnemyCreateToolDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 格納するコードをここに追加してください。
	}
	else
	{
		// TODO: 読み込むコードをここに追加してください。
	}
}


// CEnemyCreateToolDoc 診断

#ifdef _DEBUG
void CEnemyCreateToolDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CEnemyCreateToolDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CEnemyCreateToolDoc コマンド
