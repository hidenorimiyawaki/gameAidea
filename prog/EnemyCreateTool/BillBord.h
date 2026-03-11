// BillBord.h: CBillBord クラスのインターフェイス
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BILLBORD_H__54AC67D5_DD8A_4FAE_BE4D_611B452BD3A7__INCLUDED_)
#define AFX_BILLBORD_H__54AC67D5_DD8A_4FAE_BE4D_611B452BD3A7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CBillBord  
{
	public:
		//----- キャラクターステータス用変数
		float		x, y, z;					// 座標
		float		dx, dy, dz;					// 移動量
		float		pdx,pdy,pdz;				// 変形量(ポイント移動量)
		float		rotx, roty, rotz;			// 角度
		float		drx,dry,drz;				// 角度変更量
		u16			texture_size_x;				// テクスチャファイルの横幅
		u16			texture_size_y;				// テクスチャファイルの縦幅
		RECT		texRect;					// テクスチャの絵の任意座標
		u16			texture_no;					// テクスチャナンバー
		D3DXMATRIX	matrix;						// 変換マトリックス
		RECT		pRect;						// テクスチャを張る板のサイズ
		s8			turn;						// 裏表フラグ
		s8			status;
		s8			draw_flg;
		s32			draw_cnt;
		s8			kasan_flg;
		s32			anime_cnt;
		s16			anime_max;
		s32			anime_frame;
		D3DXIMAGE_INFO ita;
		//----- モデル用変数
		int						num_vertex;		// 頂点数
		int						num_index;		// 面数
		LPDIRECT3DTEXTURE8		texture;		// テクスチャオブジェクト
		LPDIRECT3DVERTEXBUFFER8	vertex_buffer;	// 頂点バッファ
		VERTEX*					pVertex;		// 頂点設定時に使用するポインタ
		D3DMATERIAL8			mat;			// マテリアルの現在のカラー
		D3DMATERIAL8			defmat;			// マテリアルの初期設定カラー



		//----- モデル用関数
		void CleanupGraphics();						// グラフィック関連のクリーンアップ
		void SetModelData(HWND,LPDIRECT3DDEVICE8,char**);	// モデルデータセットアップ

		CBillBord();
		virtual ~CBillBord();
		
		//----- キャラクター用関数
		void SetMove(float,float,float);				// キャラクタの移動
		void SetPoint(float,float,float);			// キャラクタの位置設定
		void SetVbuffer(LPDIRECT3DDEVICE8);			// 描画用頂点作成関数
		void SetRot();								// 回転処理
		void SetRotPoint(float,float,float);			// 回転用の値を設定
		void Draw(LPDIRECT3DDEVICE8);				// 描画呼び出し
		void SetPPoint(float,float,float);			// 変形量の設定
		void Initialize(BBORD_DATA,RECT);			// 初期化呼び出し
		void FrameAnimation(RECT*);					// アニメーション（フレームの時間でアニメーション）
		void OffsetAnimation(RECT*);					// アニメーション（オフセットでアニメーション）
		void Timer();								// 描画タイマー
		void Initialize(LPDIRECT3DDEVICE8,char*);	// 初期化
};

#endif // !defined(AFX_BILLBORD_H__54AC67D5_DD8A_4FAE_BE4D_611B452BD3A7__INCLUDED_)
