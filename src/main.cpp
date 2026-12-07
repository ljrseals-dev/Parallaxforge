#include "parallaxforge/chatbot.hpp"
#include "parallaxforge/renderer.hpp"
#include <iostream>
#include <sstream>
#include <string>
int main(int argc,char**argv){
 pf::Scene scene=pf::forest_ruins_scene();pf::Renderer renderer;pf::Camera camera;
 if(argc>=2&&std::string(argv[1])=="--render"){std::string out=argc>=3?argv[2]:"forest-ruins.ppm";auto image=renderer.render(scene,camera);if(!image.write_ppm(out)){std::cerr<<"Could not write "<<out<<"\n";return 2;}std::cout<<"Rendered "<<out<<" ("<<image.width<<"x"<<image.height<<")\n";return 0;}
 if(argc>=2&&std::string(argv[1])=="--render3d"){std::string out=argc>=3?argv[2]:"parallaxforge-3d.ppm";pf::Image image(scene.width,scene.height);pf::Renderer::render_3d_demo(image,scene,camera,0.0);if(!image.write_ppm(out)){std::cerr<<"Could not write "<<out<<"\\n";return 2;}std::cout<<"Rendered perspective 3D scene "<<out<<"\\n";return 0;}
 if(argc>=2&&std::string(argv[1])=="--help"){std::cout<<"ParallaxForge offline two-model assistant\n  pf-chat --render [output.ppm]\\n  pf-chat --render3d [output.ppm]\n  pf-chat --scene file.pfscene --render [output.ppm]\n  pf-chat\n";return 0;}
 if(argc>=3&&std::string(argv[1])=="--scene"){std::string err;if(!pf::load_scene(scene,argv[2],err)){std::cerr<<err<<"\n";return 2;}if(argc>=4&&std::string(argv[3])=="--render"){std::string out=argc>=5?argv[4]:"scene.ppm";auto im=renderer.render(scene,camera);if(!im.write_ppm(out))return 2;std::cout<<"Rendered "<<out<<"\n";return 0;}}
 pf::OfflineChatbot bot;std::cout<<"ParallaxForge — offline C++23 assistant ["<<bot.model_name()<<"]. Type help or quit.\n";std::string line;
 while(std::cout<<"> "&&std::getline(std::cin,line)){
  if(line=="quit"||line=="exit")break;
  if(line.rfind("camera ",0)==0){std::istringstream in(line.substr(7));if(!(in>>camera.position.x>>camera.position.y)){std::cout<<"Usage: camera X Y\n";continue;}std::cout<<"Camera updated.\n";continue;}
  if(line=="render"||line.rfind("render ",0)==0){std::string out=line.size()>7?line.substr(7):"parallaxforge.ppm";auto im=renderer.render(scene,camera);std::cout<<(im.write_ppm(out)?"Rendered ":"Could not write ")<<out<<"\n";continue;}
  auto answer=bot.reply(line,scene);std::cout<<"["<<bot.model_name()<<"] "<<answer<<"\n";
 }
 return 0;
}
