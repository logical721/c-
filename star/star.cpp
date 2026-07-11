#include<graphics.h>
#include<math.h>
#include<windows.h>
#define key(vk) (GetAsyncKeyState(vk) & 0x8000)

//初始变量 
//{
	const int height = 1000;
	const int width = 1000;
	const long double g = 1;/*6.17*pow(10,-11)*/
	/*const*/ int AU;
//}



//结构体 
struct star;


struct star{						//星体 
	double x,vx,ax;
	double y,vy,ay;
	int m;
	color_t color;
	void draw(){
		setfillcolor(color);
		fillellipse(x+width/2,y+height/2,10,10);
	}
};
struct cbutton{						//星体 
	double x,y;
	double r;
	/*bool isclick(){
		if()
	}*/
};



//基础函数 

double dis(star a,star b);	//计算距离 
double G(star a,star b);	//万有引力 (a向b) 
void move(star*a,star*b);	//引力作用 (a向b) 


double dis(star a,star b){
    return sqrt(pow((a.x-b.x),2)+pow((a.y-b.y),2));
}
double G(star a,star b){
	return b.m/pow(dis(a,b),2);
}
void move(star*a,star b){
	a->ax = (b.x-a->x)*G(*a,b)/(dis(*a,b)+20);
	a->ay = (b.y-a->y)*G(*a,b)/(dis(*a,b)+20);
	
	a->vx += a->ax;
	a->vy += a->ay;
}
void change(star*a){
	a->x += a->vx;
	a->y += a->vy;
}




int main(){
	int num=3;
	star s[1005],c[1005];
	
	s[0].m = 1*pow(10,-1);
	s[1].m = 1*pow(10,3);
	s[2].m = 1*pow(10,3);
	
	s[0].color = RED;
	s[1].color = GREEN;
	s[2].color = BLUE;
	
	s[0].x = -300;
	s[1].x = -200;
	s[2].x = 200;
	
	s[0].vx = 0;
	s[0].vy = 0;
	s[1].vx = 0;
	s[1].vy = -1;
	s[2].vx = 0;
	s[2].vy = 1;
	
	initgraph(height,width);
	
	
	for(int i=0;i<num;++i){
		s[i].draw();
	}
	Sleep(2000);
	
	for(;;delay_fps(50)){
		
		for(int i=0;i<num;++i){
			c[i]=s[i];
		}
		
		cleardevice();
		
		for(int i=0;i<num;++i){
			for(int j=0;j<num;++j){
				if(i!=j){
					move(&c[i],s[j]);
				}
			}
		}
		for(int i=0;i<num;++i){
			change(&c[i]);
		}
		
		for(int i=0;i<num;++i){
			s[i]=c[i];
		}
		
		for(int i=0;i<num;++i){
			s[i].draw();
		}
	}
	return 0;
} 
