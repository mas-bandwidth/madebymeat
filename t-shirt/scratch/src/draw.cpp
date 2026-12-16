#include "ink.h"
#include <cairo-ft.h>
#include <random>
#include <cstdio>
#include <string>
using namespace std;
cairo_t *c;
mt19937 rr(837);
double R(){return (double)rr()/rr.max();}
void black(){cairo_set_source_rgb(c,0,0,0);}
void paper(){cairo_set_source_rgb(c,1,1,1);}
void put(double x,double y,double a){cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,a*0.01745329252);}
void pop(){cairo_restore(c);}
void box(double x,double y,double w,double h){cairo_rectangle(c,x,y,w,h);cairo_fill(c);}
void rip(double x,double y,double u,double v,double s,int depth=0){
 double d=hypot(v-y,u-x); if(d<5 || depth>11){cairo_line_to(c,u,v);return;}
 double off=(R()+R()-1)*s,t=.32+R()*.36;
 double a=x+(u-x)*t+(v-y)*off/d,b=y+(v-y)*t-(u-x)*off/d;
 rip(x,y,a,b,s*.68,depth+1);rip(a,b,u,v,s*.68,depth+1);
}
void front(bool green){
 if(!green){
   put(1790,730,-2.8);
   ink::line(c,"ANTIS",-1540,-569,3080,1138,17);pop();
   put(1800,3447,-2.6);
   int band[]={-750,252,265,354,368,395,404,750}, j[]={0,0,120,0,-76,0,0};
   for(int i=0;i<7;i++)if(i%2==0){
    cairo_save(c);cairo_rectangle(c,-1800,band[i],3600,band[i+1]-band[i]);cairo_clip(c);
    ink::line(c,"OFF",-1510+j[i],-570,3020,1140,12);pop();
   }
   pop();
 }else{
   put(1790,2050,-3.35);
   cairo_move_to(c,-1640,-645);
   rip(-1640,-645,-340,-651,39);rip(-340,-651,1630,-630,35);
   rip(1630,-630,1675,602,58);rip(1675,602,605,640,34);
   rip(605,640,-620,617,42);rip(-620,617,-1635,660,30);rip(-1635,660,-1676,-30,55);rip(-1676,-30,-1640,-645,49);
   cairo_close_path(c);cairo_fill(c);paper();ink::line(c,"FUCK",-1460,-524,2920,1048,53);pop();
 }
}
void back(bool green){
 if(green){
  FT_Library lib;FT_Init_FreeType(&lib);FT_Face ft;
  if(FT_New_Face(lib,"/System/Library/Fonts/Supplemental/Courier New Bold.ttf",0,&ft))exit(1);
  auto face=cairo_ft_font_face_create_for_ft_face(ft,FT_LOAD_NO_HINTING);
  cairo_set_font_face(c,face);cairo_set_font_size(c,296);
  const char* s="itsmadebymeat.com";cairo_text_extents_t e;cairo_text_extents(c,s,&e);
  put(49,55,0);cairo_scale(c,3070/e.width,260/e.height);cairo_move_to(c,-e.x_bearing,-e.y_bearing);
  cairo_text_path(c,s);cairo_set_line_width(c,3);cairo_stroke_preserve(c);cairo_fill(c);pop();
 }else{
   const char *a[]={"1","11","111","1111","11111","111111","1111111","11111111","111111111","1111111111","11111111111","111111","111011","11  011","1   011","     011","     011","      11"};
   for(int y=0;y<18;y++)for(int x=0;a[y][x];x++)if(a[y][x]=='1')box(2850+x*14,287+y*14,14,14);
 }
}
void wear(int w,int h,int n){
 paper();
 for(int i=0;i<n;i++){
 double x=R()*w,y=R()*h,k=pow(R(),5)*7+2;
 put(x,y,(R()-.5)*85);
 cairo_move_to(c,-k,0);cairo_line_to(c,-k*.3,k*.7);cairo_line_to(c,k*1.4,k*.25);
 cairo_line_to(c,k*.94,-k*.58);cairo_line_to(c,0,-k*.56);cairo_close_path(c);cairo_fill(c);
 if(k>7)for(int q=0;q<6;q++){double a=R()*6+2;box(R()*57-29,R()*22-10,a,a*.64);}
 pop();
 }
}
int main(){
 for(int b:{0,1})for(int green:{0,1}){
 int w=b?3150:3600,h=b?600:4200;
 auto s=cairo_image_surface_create(CAIRO_FORMAT_RGB24,w,h);c=cairo_create(s);
 paper();cairo_paint(c);black();if(b)back(green);else front(green);
 wear(w,h,b?520:14400);
 auto id=string("src/")+(b?"back":"front")+(green?"-lime":"-bone");
 cairo_surface_write_to_png(s,(id+".png").c_str());cairo_destroy(c);cairo_surface_destroy(s);
 }
}
