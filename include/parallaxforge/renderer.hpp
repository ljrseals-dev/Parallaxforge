#pragma once
#include "parallaxforge/scene.hpp"
#include <cstdint>
#include <string>
#include <vector>
namespace pf {
struct Image {
 int width{},height{}; std::vector<std::uint8_t> pixels;
 Image(int w,int h);
 void set(int x,int y,Color c); void blend(int x,int y,Color c);
 Color get(int x,int y) const;
 bool write_ppm(const std::string& path) const;
};
struct Camera { Vec2 position{}; Vec3 position3d{0,0,0}; double vertical_fov{1.0471975512}; double zoom{1.0}; };
class Renderer {
public:
 Image render(const Scene&,const Camera&,double time_seconds=0.0) const;
 static void render_demo_scene(Image&,const Scene&,const Camera&,double time_seconds);
 static void render_3d_demo(Image&,const Scene&,const Camera&,double time_seconds);
};
}
