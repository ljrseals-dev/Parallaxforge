#include "parallaxforge/scene.hpp"
#include <fstream>
#include <sstream>
namespace pf {
Scene forest_ruins_scene(){
 Scene s; s.layers={
 {"Sky",1000,0.01,{1024,512},{0,0},{0.48,0.62,0.82,1},0.0,0.0,false},
 {"Distant Mountains",100,0.10,{1024,512},{0.3,0},{0.72,0.67,0.68,1},0.35,0.9,false},
 {"Mid-Ground Forest Ruins",20,0.50,{1024,512},{0.0,0},{0.42,0.58,0.43,1},0.75,0.85,false},
 {"Foreground Path & Foliage",5,2.00,{1024,512},{0.0,0},{0.20,0.27,0.20,1},0.0,0.0,true}
 }; return s;
}
bool save_scene(const Scene&s,const std::string&p){
 std::ofstream o(p);if(!o)return false;
 o<<"# ParallaxForge scene v1\n"<<s.width<<' '<<s.height<<' '<<s.reference_depth<<' '<<s.horizon<<' '<<s.horizon_falloff<<'\n';
 o<<s.layers.size()<<'\n';
 for(const auto&l:s.layers)o<<l.name<<'\n'<<l.depth<<' '<<l.factor<<' '<<l.tile_size.x<<' '<<l.tile_size.y<<' '<<l.drift.x<<' '<<l.drift.y<<' '<<l.haze_density<<' '<<l.haze_strength<<' '<<l.pixel_snap<<'\n';
 return static_cast<bool>(o);
}
bool load_scene(Scene&s,const std::string&p,std::string&e){
 std::ifstream in(p);if(!in){e="cannot open scene file";return false;}
 std::string line;std::getline(in,line);if(!std::getline(in,line)){e="missing scene header";return false;}
 std::istringstream h(line);if(!(h>>s.width>>s.height>>s.reference_depth>>s.horizon>>s.horizon_falloff)||s.width<1||s.height<1||s.reference_depth<=0){e="invalid scene header";return false;}
 std::size_t n{};if(!(in>>n)||n>128){e="invalid layer count";return false;}std::getline(in,line);s.layers.clear();
 for(std::size_t i=0;i<n;++i){Layer l;if(!std::getline(in,l.name)||!std::getline(in,line)){e="truncated layer";return false;}std::istringstream row(line);
 if(!(row>>l.depth>>l.factor>>l.tile_size.x>>l.tile_size.y>>l.drift.x>>l.drift.y>>l.haze_density>>l.haze_strength>>l.pixel_snap)||l.depth<=0||l.factor<0||l.tile_size.x<=0||l.tile_size.y<=0){e="invalid layer: "+l.name;return false;}s.layers.push_back(l);}
 return true;
}
}
