#include "parallaxforge/renderer.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <limits>
#include <vector>
#include <stdexcept>
namespace pf {
Image::Image(int w,int h):width(w),height(h),pixels(static_cast<std::size_t>(w)*static_cast<std::size_t>(h)*3,0){if(w<=0||h<=0)throw std::invalid_argument("image dimensions must be positive");}
void Image::set(int x,int y,Color c){if(x<0||y<0||x>=width||y>=height)return;auto i=(static_cast<std::size_t>(y)*width+x)*3;pixels[i]=static_cast<std::uint8_t>(std::clamp(c.r,0.0,1.0)*255);pixels[i+1]=static_cast<std::uint8_t>(std::clamp(c.g,0.0,1.0)*255);pixels[i+2]=static_cast<std::uint8_t>(std::clamp(c.b,0.0,1.0)*255);}
Color Image::get(int x,int y)const{if(x<0||y<0||x>=width||y>=height)return {};auto i=(static_cast<std::size_t>(y)*width+x)*3;return {pixels[i]/255.0,pixels[i+1]/255.0,pixels[i+2]/255.0,1};}
void Image::blend(int x,int y,Color c){if(x<0||y<0||x>=width||y>=height)return;Color d=get(x,y);set(x,y,{c.r*c.a+d.r*(1-c.a),c.g*c.a+d.g*(1-c.a),c.b*c.a+d.b*(1-c.a),1});}
bool Image::write_ppm(const std::string&p)const{std::ofstream o(p,std::ios::binary);if(!o)return false;o<<"P6\n"<<width<<' '<<height<<"\n255\n";o.write(reinterpret_cast<const char*>(pixels.data()),static_cast<std::streamsize>(pixels.size()));return bool(o);}
static Color mix(Color a,Color b,double t){return {a.r+(b.r-a.r)*t,a.g+(b.g-a.g)*t,a.b+(b.b-a.b)*t,1};}
static void rect(Image&i,int x,int y,int w,int h,Color c){for(int yy=std::max(0,y);yy<std::min(i.height,y+h);++yy)for(int xx=std::max(0,x);xx<std::min(i.width,x+w);++xx)i.blend(xx,yy,c);}
static void line(Image&i,int x0,int y0,int x1,int y1,Color c){int dx=std::abs(x1-x0),sx=x0<x1?1:-1,dy=-std::abs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;for(;;){i.blend(x0,y0,c);if(x0==x1&&y0==y1)break;int e=2*err;if(e>=dy){err+=dy;x0+=sx;}if(e<=dx){err+=dx;y0+=sy;}}}
void Renderer::render_demo_scene(Image&i,const Scene&s,const Camera&cam,double t){
 const int w=i.width,h=i.height;const double horizon=s.horizon*h;
 for(int y=0;y<h;++y){double v=double(y)/h;double q=std::clamp(v/(s.horizon+0.001),0.0,1.0);Color c=mix({0.10,0.22,0.39,1},{0.96,0.58,0.43,1},std::pow(q,1.4));if(v>s.horizon)c=mix({0.24,0.34,0.30,1},{0.035,0.075,0.065,1},(v-s.horizon)/(1-s.horizon));for(int x=0;x<w;++x)i.set(x,y,c);}
 auto shift=[&](double p){return -cam.position.x*p;};
 // Distant layered mountain ridges
 for(int ridge=0;ridge<3;++ridge){int base=int(horizon)+ridge*23;int amp=42-ridge*8;int prevx=0,prevy=base;Color c=ridge==0?Color{0.57,0.53,0.58,1}:ridge==1?Color{0.36,0.43,0.43,1}:Color{0.20,0.32,0.30,1};int off=int(shift(0.10+ridge*0.08));for(int x=0;x<w;++x){double wave=std::sin((x+off)*0.009+ridge)*0.55+std::sin((x+off)*0.021)*0.25;int yy=base-int((wave+0.4)*amp);if(x)line(i,prevx,prevy,x,yy,c);rect(i,x,yy,1,h-yy,c);prevx=x;prevy=yy;}}
 // Mid forest canopy with depth-coupled movement
 for(int n=0;n<100;++n){double p=0.42;int x=int(std::fmod(n*137.0+shift(p)+w*4,w));int y=int(horizon+42+(n*47)%75);int r=7+(n*13)%18;Color c{0.035+((n*7)%10)*0.004,0.13+((n*3)%9)*0.009,0.09+((n*5)%8)*0.006,1};rect(i,x-r,y-r/2,r*2,r,c);rect(i,x-r/2,y-r,r,r*2,c);}
 // Ancient columns and lintels
 auto ruin=[&](int x,int y,int scale){Color stone{0.20,0.29,0.23,1};rect(i,x,y,7*scale,65*scale,stone);rect(i,x-4*scale,y,15*scale,5*scale,{0.31,0.36,0.28,1});rect(i,x-4*scale,y+61*scale,15*scale,5*scale,stone);};
 int ro=int(shift(.42));for(int k=0;k<8;++k){int x=int((k*145+ro+w*3)%w);ruin(x,int(horizon+68+(k%3)*8),1+(k%2));}
 // Ground / path
 for(int y=int(horizon+165);y<h;++y){double v=double(y)/h;for(int x=0;x<w;++x){double noise=0.5+0.5*std::sin((x+shift(1.4))*0.031)*std::sin(y*0.071);i.set(x,y,mix({0.055,0.12,0.075,1},{0.025,0.055,0.045,1},noise*0.65+v*0.2));}}
 // Foreground path
 for(int x=0;x<w;++x){double center=horizon+230+18*std::sin((x+shift(1.8))*0.008);int cy=int(center);rect(i,x,cy,1,18,{0.22,0.19,0.13,1});}
 // Foreground silhouetted trees
 auto tree=[&](int x,int y,int scale){Color bark{0.025,0.045,0.043,1};line(i,x,y,x+4*scale,y-150*scale,bark);line(i,x+2*scale,y-65*scale,x-36*scale,y-105*scale,bark);line(i,x+3*scale,y-90*scale,x+42*scale,y-128*scale,bark);line(i,x,y-35*scale,x-42*scale,y-70*scale,bark);};
 int fg=int(shift(1.45));tree((w/8+fg+w*2)%w,h-45,2);tree((w*7/8+fg+w*2)%w,h-45,2);
 // Shrubs and rocks
 for(int n=0;n<90;++n){int x=int((n*83+int(shift(1.8))+w*4)%w);int y=int(horizon+205+(n*17)%145);int r=2+(n*7)%8;rect(i,x,y,r*2,r,{0.025,0.075+((n%4)*.012),0.045,1});}
 // Torch posts with warm flame
 for(int x:{w/5,w/2,w*4/5}){int y=int(horizon+222);rect(i,x,y,3,38,{0.20,0.13,0.08,1});rect(i,x-2,y-8,7,9,{1.0,0.48,0.12,1});rect(i,x,y-12,3,7,{1.0,0.82,0.35,1});}
 // Small traveler silhouette
 int px=w/2+int(std::sin(t*.7)*8);int py=int(horizon+253);rect(i,px-5,py-28,10,18,{0.12,0.10,0.10,1});rect(i,px-7,py-12,14,22,{0.10,0.12,0.14,1});line(i,px-4,py+8,px-9,py+25,{0.04,0.04,0.05,1});line(i,px+4,py+8,px+8,py+25,{0.04,0.04,0.05,1});
 // Atmospheric haze is blended in linear light, with screen-space horizon envelope.
 for(int y=0;y<h;++y){double env=horizon_envelope(double(y)/h,s.horizon,s.horizon_falloff);for(int x=0;x<w;++x){Color c=i.get(x,y);Color lin=srgb_to_linear(c);Color sky=srgb_to_linear(s.sky);double k=0.18*env;Color out=mix(lin,sky,k);i.set(x,y,linear_to_srgb(out));}}
}
Image Renderer::render(const Scene&s,const Camera&c,double t)const{Image i(s.width,s.height);render_demo_scene(i,s,c,t);return i;}

namespace {
struct V3C { double x,y,z; Color c; };
static void tri3(Image& im,std::vector<double>& zbuf,const V3C& a,const V3C& b,const V3C& c,double focal) {
 const double cx=im.width*0.5, cy=im.height*0.5;
 auto project=[&](const V3C& v){double d=-v.z;return Vec2{cx+focal*v.x/d,cy-focal*v.y/d};};
 if(a.z>=-0.1||b.z>=-0.1||c.z>=-0.1)return;
 Vec2 p0=project(a),p1=project(b),p2=project(c);
 double area=(p1.x-p0.x)*(p2.y-p0.y)-(p1.y-p0.y)*(p2.x-p0.x);
 if(std::abs(area)<1e-8)return;
 int minx=std::max(0,int(std::floor(std::min({p0.x,p1.x,p2.x}))));
 int maxx=std::min(im.width-1,int(std::ceil(std::max({p0.x,p1.x,p2.x}))));
 int miny=std::max(0,int(std::floor(std::min({p0.y,p1.y,p2.y}))));
 int maxy=std::min(im.height-1,int(std::ceil(std::max({p0.y,p1.y,p2.y}))));
 const double ia=1.0/(-a.z),ib=1.0/(-b.z),ic=1.0/(-c.z);
 for(int y=miny;y<=maxy;++y)for(int x=minx;x<=maxx;++x){
  double px=x+0.5,py=y+0.5;
  double w0=((p1.x-px)*(p2.y-py)-(p1.y-py)*(p2.x-px))/area;
  double w1=((p2.x-px)*(p0.y-py)-(p2.y-py)*(p0.x-px))/area;
  double w2=1.0-w0-w1;
  if(w0<0||w1<0||w2<0)continue;
  double invd=w0*ia+w1*ib+w2*ic;
  if(invd<=0)continue;
  double depth=1.0/invd;
  auto idx=static_cast<std::size_t>(y)*im.width+x;
  if(depth>=zbuf[idx])continue;
  zbuf[idx]=depth;
  Color col{(w0*a.c.r*ia+w1*b.c.r*ib+w2*c.c.r*ic)/invd,
            (w0*a.c.g*ia+w1*b.c.g*ib+w2*c.c.g*ic)/invd,
            (w0*a.c.b*ia+w1*b.c.b*ib+w2*c.c.b*ic)/invd,1};
  im.set(x,y,col);
 }
}
static void quad3(Image& im,std::vector<double>& z,const V3C&a,const V3C&b,const V3C&c,const V3C&d,double f){
 tri3(im,z,a,b,c,f);tri3(im,z,a,c,d,f);
}
}
void Renderer::render_3d_demo(Image& im,const Scene& scene,const Camera& camera,double time) {
 const int w=im.width,h=im.height;
 for(int y=0;y<h;++y){double t=double(y)/h;Color c=mix({0.08,0.16,0.30,1},{0.95,0.48,0.32,1},std::pow(std::clamp(t*1.45,0.0,1.0),1.2));for(int x=0;x<w;++x)im.set(x,y,c);}
 std::vector<double> zbuf(static_cast<std::size_t>(w)*h,std::numeric_limits<double>::infinity());
 const double focal=focal_length_pixels(h,scene.horizon_falloff>0?1.02:1.0471975512);
 // Mountain terrain is a genuine perspective-projected triangle grid.
 constexpr int nx=52,nz=30;constexpr double dx=1.15,dz=2.4;
 auto terrain=[&](int ix,int iz){
  double x=(ix-nx/2)*dx-camera.position.x*0.035;
  double z=-18.0-iz*dz;
  double ridge=8.5*std::exp(-std::pow((x-10.0)/13.0,2))+5.5*std::exp(-std::pow((x+17.0)/9.0,2));
  double y=-5.0+ridge+1.1*std::sin(x*.17+time*.03)*std::cos(iz*.31);
  double shade=std::clamp(.48+ridge*.025+std::sin(x*.11+iz*.2)*.06,0.0,1.0);
  Color col{.055+.10*shade,.12+.20*shade,.12+.16*shade,1};
  return V3C{x,y,z,col};
 };
 for(int iz=0;iz<nz-1;++iz)for(int ix=0;ix<nx-1;++ix){
  auto a=terrain(ix,iz),b=terrain(ix+1,iz),c=terrain(ix+1,iz+1),d=terrain(ix,iz+1);
  quad3(im,zbuf,a,b,c,d,focal);
 }
 // Three-dimensional ruin pillars: textured stone cuboids in the mid-ground.
 auto pillar=[&](double x,double y,double z,double width,double height,double depth){
  Color stone{.25,.31,.25,1},lit{.39,.39,.29,1},dark{.13,.19,.16,1};
  V3C v[8];
  const double xx[8]={x-width/2,x+width/2,x+width/2,x-width/2,x-width/2,x+width/2,x+width/2,x-width/2};
  const double yy[8]={y,y,y,y,y+height,y+height,y+height,y+height};
  const double zz[8]={z-depth/2,z-depth/2,z+depth/2,z+depth/2,z-depth/2,z-depth/2,z+depth/2,z+depth/2};
  for(int k=0;k<8;++k)v[k]={xx[k],yy[k],zz[k],(k==1||k==5)?lit:stone};
  const int faces[6][4]={{0,1,5,4},{1,2,6,5},{2,3,7,6},{3,0,4,7},{4,5,6,7},{0,3,2,1}};
  for(auto&f:faces)quad3(im,zbuf,v[f[0]],v[f[1]],v[f[2]],v[f[3]],focal);
  (void)dark;
 };
 for(int i=0;i<9;++i){double x=(i-4)*5.0+std::sin(i*7.0)*1.5;double z=-27.0-(i%3)*5.0;pillar(x,-3.0,z,.8,4.5+(i%3),.9);}
 // Foreground rocks as low-poly blocks.
 for(int i=0;i<13;++i){double x=(i-6)*2.1;pillar(x,-5.1,-11.0,.9,0.8,.8);}
}

}
