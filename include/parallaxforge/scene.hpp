#pragma once
#include "parallaxforge/math.hpp"
#include <string>
#include <vector>
namespace pf {
struct Layer {
 std::string name; double depth{10.0}; double factor{1.0};
 Vec2 tile_size{1024,512}; Vec2 drift{}; Color tint{1,1,1,1};
 double haze_density{1.0}; double haze_strength{1.0}; bool pixel_snap{false};
};
struct Scene {
 std::string name{"Mid-Ground Forest Ruins"};
 int width{960}, height{540}; double reference_depth{10.0};
 double horizon{0.55}, horizon_falloff{0.22};
 Color sky{0.62,0.72,0.92,1};
 std::vector<Layer> layers;
};
Scene forest_ruins_scene();
bool save_scene(const Scene&, const std::string& path);
bool load_scene(Scene&, const std::string& path, std::string& error);
}
