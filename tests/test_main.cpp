#include "parallaxforge/chatbot.hpp"
#include "parallaxforge/math.hpp"
#include "parallaxforge/renderer.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
static int checks=0;
static void check(bool v,const char*m){++checks;if(!v)throw std::runtime_error(m);}
static bool near(double a,double b,double e=1e-8){return std::abs(a-b)<=e;}
int main(){try{
 using namespace pf;
 check(near(parallax_factor(10,20),.5),"depth factor");
 check(near(parallax_factor(10,5),2),"foreground factor");
 check(std::isinf(depth_from_factor(10,0)),"infinite depth");
 check(near(positive_mod(-125,100),75),"negative wrap");
 check(near(positive_mod(250,100),50),"positive wrap");
 for(double x:{-1e6,-1234.5,-100.0,-.5,0.0,.5,100.0,1234.5,1e6})for(double p:{1.0,100.0,1024.0}){double w=positive_mod(x,p);check(w>=0&&w<p,"wrap range");check(near(positive_mod(w,p),w),"wrap idempotence");}
 auto off=layer_offset({250,0},.5);check(near(off.x,-125),"parallax sign");
 check(near(atmospheric_factor(1,1),0),"reference haze zero");
 check(atmospheric_factor(.5,1)>0,"mid haze positive");
 check(near(atmospheric_factor(2,1),0),"foreground no haze");
 check(near(horizon_envelope(.55,.55,.1),1),"horizon peak");
 auto f=focal_length_pixels(1080,1.0471975512);check(f>900&&f<1000,"focal length");
 auto proj=pinhole_project({2,1,-10},100);check(near(proj.x,20)&&near(proj.y,10),"pinhole projection");
 auto s=forest_ruins_scene();OfflineChatbot bot;auto response=bot.reply("layers",s);check(response.find("Forest")!=std::string::npos,"chatbot layer response");
 bot.reply("model math",s);check(bot.model()==AssistantModel::ParallaxMath,"math model switch");
 auto changed=bot.reply("depth Mid 40",s);check(changed.find("Updated")!=std::string::npos,"chatbot depth command");check(near(s.layers[2].factor,.25),"chatbot depth factor");
 bot.reply("model art",s);check(bot.model()==AssistantModel::CinematicArtDirector,"art model switch");bot.reply("dramatic",s);check(s.name.find("Cathedral")!=std::string::npos,"dramatic preset");
 Image im(64,48);Camera c;Renderer::render_demo_scene(im,s,c,0);check(im.pixels.size()==64u*48u*3u,"render buffer");
 Image im3(96,64);Renderer::render_3d_demo(im3,s,c,0.0);check(im3.pixels.size()==96u*64u*3u,"3d render buffer");
 std::cout<<"PASS: "<<checks<<" assertions\n";return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL: "<<e.what()<<"\n";return 1;}}
