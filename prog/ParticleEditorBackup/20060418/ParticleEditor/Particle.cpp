#include "StdAfx.h"
#include ".\particle.h"
#include "test.h"

CParticle::CParticle(void)
{
	status = 0;
	x = y = z = 0;
	dx = dy = dz = 0;
	drx = dry = drz = 0;
	rotx = roty = rotz = 0;
	rangex = rangey = rangez = 0;

	alpha = 1.0f;

	trg = 0;
	effect_flg = 0;
	effect_cnt = 0;

	move_max = 70;
	move = 0;

	gravity = 0;

	scale = 1.0f;
	time = 0;

	speed = 1.0f;
}

CParticle::~CParticle(void)
{
}

CParticle::Draw(LPDIRECT3DDEVICE8 p_Device,CBillbord* ita){

	ita->draw_flg = 1;
	ita->SetMatrix(matrix);
	ita->SetAlpha(alpha);
	ita->SetScale(scale);
	ita->Draw(p_Device);
	ita->draw_flg = 0;
}

CParticle::SetRot(){
	D3DXMATRIX	matRotateX, matRotateY, matRotateZ;		// 回転マトリックス（３種）
	D3DXMATRIX	matScale;								// 拡縮マトリックス
	D3DXMATRIX	matTrans;								// 平行移動マトリックス

	D3DXMatrixRotationX(&matRotateX, rotx);						// Ｘ軸回転マトリックスを生成
	D3DXMatrixRotationY(&matRotateY, roty);						// Ｙ軸回転マトリックスを生成
	D3DXMatrixRotationZ(&matRotateZ, rotz);						// Ｚ軸回転マトリックスを生成
	D3DXMatrixTranslation(&matTrans, x, y, z);					// 平行移動マトリックスを生成
	D3DXMatrixScaling(&matScale,scale,scale,scale);
	matrix = matRotateX * matRotateY * matRotateZ * matScale * matTrans;	// マトリックスを合成（順序に注意！）
}

CParticle::SetPoint(float vx,float vy,float vz){
	x = vx;
	y = vy;
	z = vz;
}

CParticle::SetPos(float plx,float ply,float enx,float eny){
}


CParticle::SetRotPoint(float vrotx,float vroty,float vrotz){
	rotx += vrotx;
	roty += vroty;
	rotz += vrotz;
}

CParticle::SetMove(float px,float py,float pz){
	x += px;
	y += py;
	z += pz;
}

CParticle::Move(){
	POSITION3 work;

	CtestApp* pApp = (CtestApp*)AfxGetApp();
	ASSERT_VALID(pApp);

	if(trg == 1 && effect_flg == 0){		// 通常パーティクル
		x += dx*speed;
		y += dy*speed;
		z += dz*speed;
		dy -= gravity*time*0.1f*4.9f*speed;			// 重力加速値
		effect_cnt--;
		time++;
		
		alpha -= 1.0f/(float)pApp->EditDialog.m_Edit_Time;

		if(effect_cnt <= 0){
			work.x = pApp->EditDialog.m_Edit_Pos_X;
			work.y = pApp->EditDialog.m_Edit_Pos_Y;
			work.z = pApp->EditDialog.m_Edit_Pos_Z;
			EffectSet(&work);
			time = 0;
			speed = pApp->EditDialog.m_Edit_Speed;
			gravity = pApp->EditDialog.m_Edit_Gravity;
			//trg = 0;
		}
	}
	if(trg == 1 && effect_flg == 1){		// 円筒座標系
		x += 100*cos(drx*time)*dx;
		y += dy;
		z += 100*sin(drz*time)*dz;
		dy -= gravity*time*0.1f*4.9f*speed;			// 重力加速値
		effect_cnt--;
		time++;
		
		alpha -= 1.0f/(float)pApp->EditDialog.m_Edit_Time;

		if(effect_cnt <= 0){
			work.x = pApp->EditDialog.m_Edit_Pos_X;
			work.y = pApp->EditDialog.m_Edit_Pos_Y;
			work.z = pApp->EditDialog.m_Edit_Pos_Z;
			EffectSet(&work);
			time = 0;
			speed = pApp->EditDialog.m_Edit_Speed;
			gravity = pApp->EditDialog.m_Edit_Gravity;
			//trg = 0;
		}
	}


}
CParticle::EffectSet(POSITION3* pPos){

	CtestApp* pApp = (CtestApp*)AfxGetApp();
	ASSERT_VALID(pApp);

	float wk;
	int wk2,flg;

	// 初期化
	x = pPos->x;
//	x -= (pApp->direct_x.texrect.right/2);
	if((int)rangex == 0){
		x += 0;
	}
	else if(rangex > 0){
		wk2 = (int)(pApp->EditDialog.m_Edit_Slider_Range_X.GetPos()*0.01f);
		wk = pApp->EditDialog.m_Edit_Slider_Range_X.GetPos()*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 )x += (rand() % (int)wk)*0.01f;
		if(wk2 > 0 || wk2 < 0 )x += (rand() % wk2);
	}
	else {
		wk2 = (int)((pApp->EditDialog.m_Edit_Slider_Range_X.GetPos()*-1)*0.01f);
		wk = (pApp->EditDialog.m_Edit_Slider_Range_X.GetPos()*-1)*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 )x += (rand() % (int)wk)*0.01f*-1;
		if(wk2 > 0 || wk2 < 0 )x += (rand() % wk2)*-1;
	}
	y = pPos->y;
//	y -= (pApp->direct_x.texrect.bottom/2);
	if((int)rangey == 0){
	}
	else if(rangey > 0){
		wk2 = (int)(pApp->EditDialog.m_Edit_Slider_Range_Y.GetPos()*0.01f);
		wk = pApp->EditDialog.m_Edit_Slider_Range_Y.GetPos()*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 )y += (rand() % (int)wk)*0.01f;
		if(wk2 > 0 || wk2 < 0 )y += (rand() % wk2);
	}
	else {
		wk2 = (int)((pApp->EditDialog.m_Edit_Slider_Range_Y.GetPos()*-1)*0.01f);
		wk = (pApp->EditDialog.m_Edit_Slider_Range_Y.GetPos()*-1)*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 )y += (rand() % (int)wk)*0.01f*-1;
		if(wk2 > 0 || wk2 < 0 )y += (rand() % wk2)*-1;
	}

	z = pPos->z;
	if((int)rangez == 0){
	}
	else if(rangez > 0){
		wk2 = (int)(pApp->EditDialog.m_Edit_Slider_Range_Z.GetPos()*0.01f);
		wk = pApp->EditDialog.m_Edit_Slider_Range_Z.GetPos()*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 )z += (rand() % (int)wk)*0.01f;
		if(wk2 > 0 || wk2 < 0 )z += (rand() % wk2);
	}
	else {
		wk2 = (int)((pApp->EditDialog.m_Edit_Slider_Range_Z.GetPos()*-1)*0.01f);
		wk = (pApp->EditDialog.m_Edit_Slider_Range_Z.GetPos()*-1)*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 )z += (rand() % (int)wk)*0.01f*-1;
		if(wk2 > 0 || wk2 < 0 )z += (rand() % wk2)*-1;
	}

	// 飛び出す方向を乱数で決める
	if(pApp->EditDialog.m_Edit_Slider_Dir_X.GetPos()== 0)dx = 0;
	else if(pApp->EditDialog.m_Edit_Slider_Dir_X.GetPos() > 0){
		wk2 = (int)(pApp->EditDialog.m_Edit_Slider_Dir_X.GetPos()*0.01f);
		wk = pApp->EditDialog.m_Edit_Slider_Dir_X.GetPos()*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 ){
			dx = (rand() % (int)wk)*0.01f;
			if(wk2 > 0 || wk2 < 0 )dx += (rand() % wk2);
		}
		else {
			if(wk2 > 0 || wk2 < 0 )dx = (rand() % wk2);
		}
		if(pApp->EditDialog.m_Check_Side_X.GetCheck() == (int)true){
			if((rand()%2) == 1) dx *= -1;
		}
	}
	else {
		wk2 = (int)((pApp->EditDialog.m_Edit_Slider_Dir_X.GetPos()*-1)*0.01f);
		wk = (pApp->EditDialog.m_Edit_Slider_Dir_X.GetPos()*-1)*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 ){
			dx = (rand() % (int)wk)*0.01f;
			if(wk2 > 0 || wk2 < 0 )dx += (rand() % wk2)*-1;
		}
		else {
			if(wk2 > 0 || wk2 < 0 )dx = (rand() % wk2)*-1;
		}
		if(pApp->EditDialog.m_Check_Side_X.GetCheck() == (int)true){
			if((rand()%2) == 1) dx *= -1;
		}
	}

	if(pApp->EditDialog.m_Edit_Slider_Dir_Y.GetPos() == 0)dy = 0;
	else if(pApp->EditDialog.m_Edit_Slider_Dir_Y.GetPos() > 0){
		wk2 = (int)(pApp->EditDialog.m_Edit_Slider_Dir_Y.GetPos()*0.01f);
		wk = pApp->EditDialog.m_Edit_Slider_Dir_Y.GetPos()*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 ){
			dy = (rand() % (int)wk)*0.01f;
			if(wk2 > 0 || wk2 < 0 )dy += (rand() % wk2);
		}
		else {
			if(wk2 > 0 || wk2 < 0 )dy = (rand() % wk2);
		}
		if(pApp->EditDialog.m_Check_Side_Y.GetCheck() == (int)true){
			if((rand()%2) == 1) dy *= -1;
		}
	}
	else {
		wk2 = (int)((pApp->EditDialog.m_Edit_Slider_Dir_Y.GetPos()*-1)*0.01f);
		wk = (pApp->EditDialog.m_Edit_Slider_Dir_Y.GetPos()*-1)*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 ){
			dy = (rand() % (int)wk)*0.01f*-1;
			if(wk2 > 0 || wk2 < 0 )dy += (rand() % wk2)*-1;
		}
		else {
			if(wk2 > 0 || wk2 < 0 )dy = (rand() % wk2)*-1;
		}
		if(pApp->EditDialog.m_Check_Side_Y.GetCheck() == (int)true){
			if((rand()%2) == 1) dy *= -1;
		}
	}

	if(pApp->EditDialog.m_Edit_Slider_Dir_Z.GetPos() == 0)dz = 0;
	else if(pApp->EditDialog.m_Edit_Slider_Dir_Z.GetPos() > 0){
		wk2 = (int)(pApp->EditDialog.m_Edit_Slider_Dir_Z.GetPos()*0.01f);
		wk = pApp->EditDialog.m_Edit_Slider_Dir_Z.GetPos()*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 ){
			dz = (rand() % (int)wk)*0.01f;
			if(wk2 > 0 || wk2 < 0 )dz += (rand() % wk2);
		}
		else {
			if(wk2 > 0 || wk2 < 0 )dz = (rand() % wk2);
		}
		if(pApp->EditDialog.m_Check_Side_Z.GetCheck() == (int)true){
			if((rand()%2) == 1) dz *= -1;
		}
	}
	else {
		wk2 = (int)((pApp->EditDialog.m_Edit_Slider_Dir_Z.GetPos()*-1)*0.01f);
		wk = (pApp->EditDialog.m_Edit_Slider_Dir_Z.GetPos()*-1)*0.01f;
		wk -= wk2;
		wk *= 100;
		if(wk > 0 || wk < 0 ){
			dz = (rand() % (int)wk)*0.01f*-1;
			if(wk2 > 0 || wk2 < 0 )dz += (rand() % wk2)*-1;
		}
		else {
			if(wk2 > 0 || wk2 < 0 )dz = (rand() % wk2)*-1;
		}
		if(pApp->EditDialog.m_Check_Side_Z.GetCheck() == (int)true){
			if((rand()%2) == 1) dz *= -1;
		}
	}
	

	trg = 1;
	effect_cnt = pApp->EditDialog.m_Edit_Time;

	drx = (360) / effect_cnt;
	dry = (360) / effect_cnt;
	drz = (360) / effect_cnt;

	alpha = 1.0f;

}
