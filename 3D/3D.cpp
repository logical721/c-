#include<iostream>
#include<graphics.h>
#include<math.h>
#include<windows.h>
#include<algorithm>
#define key(vk) (GetAsyncKeyState(vk) & 0x8000)

using namespace std;



//结构体 
struct p3;		//3d坐标类型 
struct p2;		//2d坐标类型 
struct cube;	//立方体 
struct vector_;	//向量 
struct face;	//面 

//初始变量  
const int sc_h = GetSystemMetrics(SM_CYSCREEN);			//屏幕长度(y)
const int sc_w = GetSystemMetrics(SM_CXSCREEN);			//屏幕宽度(x)
double ax=0;											//玩家x视角 
double ay=0;											//玩家y视角 
double az=0;											//玩家z视角 
double s=300;											//视距 
double speed=3;											//速度 
POINT mpos;												//鼠标信息 

//基础函数 
void drawline(p3 a,p3 b,p3 player);						//划线 
double dis(p3 a,p3 b);									//距离 
bool cmp(cube a,cube b);								//cmp
void turn_x(p3*a,double deg);							//绕x旋转 
void turn_y(p3*a,double deg);							//绕y旋转 
void turn_z(p3*a,double deg);							//绕z旋转 
p3 WorldToCamera(p3 a,p3 player);						//世界坐标系转相机坐标系 
p2 pos(p3 a,p3 player);									//3d->2d 
double vm(vector_ a,vector_ b);							//向量点乘 



struct p3{
	double x;
	double y;
	double z;
};
struct p2{
	double x;
	double y;
};
struct face{
	p3 P1,P2,P3,P4;
	color_t facecolor;
	void draw(p3 player){
		setfillcolor(facecolor);
		ege_point p[4];
		p[0]={pos(P1,player).x,pos(P1,player).y};
		p[1]={pos(P2,player).x,pos(P2,player).y};
		p[2]={pos(P3,player).x,pos(P3,player).y};
		p[3]={pos(P4,player).x,pos(P4,player).y};
		ege_fillpoly(4,p);
	}
};
struct vector_{
	double dx;
	double dy;
	double dz;
};
struct cube{
	p3 p;		//中心 
	double l;	//棱长 
	color_t lcolor; 
	color_t fcolor[6];
	double dis;
	
	void draw(p3 player){ 
		p3 p_[10];
		face f[10];
		for(int i=1;i<=8;++i){
			p_[i].x=p.x+l*pow(-1,i);
			p_[i].y=p.y-l*pow(-1,ceil(i/2.0));
			p_[i].z=p.z+l*pow(-1,i<=4);
		}
		
		double distant = sqrt(3)*l/2;
		p3 pp = WorldToCamera(p,player);
		double dx = ((2*s/sc_w)*fabs(pp.x)-fabs(pp.z)) / sqrt(4*s*s/(sc_w*sc_w)-1);
		double dy = ((2*s/sc_h)*fabs(pp.y)-fabs(pp.z)) / sqrt(4*s*s/(sc_h*sc_h)-1);
		
		if(pp.z > s/2 - distant && ((pp.z > 2*pp.x*s/sc_w && pp.z > 2*pp.y*s/sc_h)) || (dx < distant && dy < distant)){		// "/2"试出来的 
			f[1].P1 = p_[1];
			f[1].P2 = p_[2];
			f[1].P3 = p_[4];
			f[1].P4 = p_[3];
			 
			f[2].P1 = p_[1];
			f[2].P2 = p_[2];
			f[2].P3 = p_[6];
			f[2].P4 = p_[5];
			
			f[3].P1 = p_[2];
			f[3].P2 = p_[4];
			f[3].P3 = p_[8];
			f[3].P4 = p_[6];
			 
			f[4].P1 = p_[4];
			f[4].P2 = p_[3];
			f[4].P3 = p_[7];
			f[4].P4 = p_[8];
			
			f[5].P1 = p_[1];
			f[5].P2 = p_[3];
			f[5].P3 = p_[7];
			f[5].P4 = p_[5];
			
			f[6].P1 = p_[5];
			f[6].P2 = p_[6];
			f[6].P3 = p_[8];
			f[6].P4 = p_[7];
			
			setcolor(lcolor);
			
			drawline(p_[1],p_[2],player);
			drawline(p_[1],p_[3],player);
			drawline(p_[4],p_[2],player);
			drawline(p_[4],p_[3],player);
			
			drawline(p_[5],p_[6],player);
			drawline(p_[5],p_[7],player);
			drawline(p_[8],p_[6],player);
			drawline(p_[8],p_[7],player);
			
			drawline(p_[1],p_[5],player);
			drawline(p_[2],p_[6],player);
			drawline(p_[3],p_[7],player);
			drawline(p_[4],p_[8],player);
			
			
			for(int i=1;i<=6;++i){
				f[i].facecolor = fcolor[i];
				vector_ a,b;
				a.dx = (f[i].P1.x + f[i].P3.x)/2.0-p.x;
				a.dy = (f[i].P1.y + f[i].P3.y)/2.0-p.y;
				a.dz = (f[i].P1.z + f[i].P3.z)/2.0-p.z;
				
				b.dx = (f[i].P1.x + f[i].P3.x)/2.0-player.x;
				b.dy = (f[i].P1.y + f[i].P3.y)/2.0-player.y;
				b.dz = (f[i].P1.z + f[i].P3.z)/2.0-player.z;
				
				if(vm(a,b) < 0){
					f[i].draw(player);
				}
			}
		}
	}
};
void drawline(p3 x,p3 y,p3 player){
	p2 a = pos(x,player);
	p2 b = pos(y,player);
	ege_line(a.x,a.y,b.x,b.y);
}
double dis(p3 a,p3 b) {
	return sqrt( pow(a.x-b.x,2) + pow(a.z-b.z,2) + pow(a.y-b.y,2) );
}
bool cmp(cube a,cube b){
	if(a.dis>b.dis){
		return 1;
	}
	return 0;
}
void turnx(p3*a,p3 b,double deg){
	p3 c=*a;
	double rad = PI*deg/180;
	c.y = a->y*cos(rad) - a->z*sin(rad);
	c.z = a->y*sin(rad) + a->z*cos(rad);
	*a=c;
}
void turny(p3*a,p3 b,double deg){
	p3 c=*a;
	double rad = PI*deg/180;
	c.x = a->z*sin(rad) + a->x*cos(rad);
	c.z = a->z*cos(rad) - a->x*sin(rad);
	*a=c;
}
void turnz(p3*a,p3 b,double deg){
	p3 c=*a;
	double rad = PI*deg/180;
	c.x = a->x*cos(rad) - a->y*sin(rad);
	c.y = a->x*sin(rad) + a->y*cos(rad);
	*a=c;
}
p3 WorldToCamera(p3 a,p3 player){
	p3 b=a;
	b.x -= player.x;
	b.y -= player.y;
	b.z -= player.z;
	turny(&b,player,-ax);
	turnx(&b,player,-ay);
	turnz(&b,player,-az);
	return b;
}
p2 pos(p3 a,p3 player){
	p3 c;
	c = WorldToCamera(a,player);
	
	p2 b;
	b.x = c.x/c.z*s;
	b.y = c.y/c.z*s;
	b.x += sc_w/2;
	b.y += sc_h/2;
	b.y = sc_h-b.y;
	
	return b;
}
double vm(vector_ a,vector_ b){
	return a.dx*b.dx + a.dy*b.dy + a.dz*b.dz;
} 

int main(){
	p3 player={0.0,0.0,0.0};
	//Win 91 ' '32
    
	keybd_event(91,0,0,0);
	keybd_event(32,0,0,0);
	keybd_event(32,0,KEYEVENTF_KEYUP,0);
	keybd_event(91,0,KEYEVENTF_KEYUP,0);
	
    
	setinitmode(1);
	initgraph(-1,-1);
	
	/*cube a[20][20];
	for(int i=1;i<=4;++i){
		for(int j=1;j<=4;++j){
			a[i][j].p = {-150+j*100,0,350+i*100};
			a[i][j].l = 50;
			a[i][j].lcolor = RED;
			
			a[i][j].fcolor[1] = RED;
			a[i][j].fcolor[2] = YELLOW;
			a[i][j].fcolor[3] = GREEN;
			a[i][j].fcolor[4] = WHITE;
			a[i][j].fcolor[5] = BLUE;
			a[i][j].fcolor[6] = ORANGE;
		}
	}*/
	
	p3 PP[10];
	PP[1]={-50,-50,50};
	PP[2]={50,-50,50};
	PP[3]={100,-50,50+50*sqrt(3)};
	PP[4]={50,-50,50+100*sqrt(3)};
	PP[5]={-50,-50,50+100*sqrt(3)};
	PP[6]={-100,-50,50+50*sqrt(3)};
	
	
	
	/*a[5][1].p = {100,50,400};
	a[5][1].l = 50;
	a[5][1].lcolor = RED;
	
	a[5][1].fcolor[1] = RED;
	a[5][1].fcolor[2] = RED;
	a[5][1].fcolor[3] = RED;
	a[5][1].fcolor[4] = RED;
	a[5][1].fcolor[5] = RED;
	a[5][1].fcolor[6] = RED;
	
	/*xyprintf(sc_w/2-100,sc_h/2,"press Esc to off");
	Sleep(5000);
	cleardevice();
	xyprintf(sc_w/2-150,sc_h/2,"press WASD and ↑↓ to move");
	Sleep(5000);
	*/
	for(;;delay_fps(50)){
		
		cube c[50];
		
		/*for(int i=1;i<=4;++i){
			for(int j=1;j<=4;++j){
				a[i][j].dis=dis(a[i][j].p,player);
				c[(i-1)*4+j]=a[i][j];
			}
		}
		a[5][1].dis=dis(a[5][1].p,player);
		c[17]=a[5][1];
		sort(c+1,c+20+1,cmp);*/
		
    	ShowCursor(FALSE);
    	SetCursorPos(sc_w/2,sc_h/2);
		
		cleardevice();
		
		/*for(int i=1;i<=17;++i){
			c[i].draw(player);
		}*/
		//a.draw(player);
		
		ege_point AAA[10];
		for(int i=0;i<6;i++){
			AAA[i]={pos(PP[i+1],player).x,pos(PP[i+1],player).y};
		}
		setfillcolor(EGERGB(155,0,255));
		ege_fillpoly(6,AAA);
						
		GetCursorPos(&mpos);
		ax += atan((mpos.x-sc_w/2)/s)*45;
		double ay_=ay;
		ay += atan((mpos.y-sc_h/2)/s)*45;
		if(ay>90||ay<-90){
			ay=ay_;
		}
		
		
		if(key(27)){
			closegraph();
			return 0;
		}
		if(key(87)){
			player.z += cos(ax*PI/180)*speed;
			player.x += sin(ax*PI/180)*speed;
		}
		if(key(83)){
			player.z -= cos(ax*PI/180)*speed;
			player.x -= sin(ax*PI/180)*speed;
		}
		if(key(65)){
			player.x -= cos(ax*PI/180)*speed;
			player.z += sin(ax*PI/180)*speed;
		}
		if(key(68)){
			player.x += cos(ax*PI/180)*speed;
			player.z -= sin(ax*PI/180)*speed;
		}
		if(key(16)){
			player.y--;
		}
		if(key(32)){
			player.y++;
		}
	}
	return 0;
} 
