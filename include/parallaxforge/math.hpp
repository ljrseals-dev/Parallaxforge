#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
namespace pf {
constexpr double kEpsilon = 1.0e-9;
struct Vec2 { double x{}, y{}; };
struct Vec3 { double x{}, y{}, z{}; };
struct Color { double r{}, g{}, b{}, a{1.0}; };
struct Rect { int x{}, y{}, w{}, h{}; };
Vec2 operator+(Vec2 a, Vec2 b); Vec2 operator-(Vec2 a, Vec2 b);
Vec2 operator*(Vec2 a, double s); Vec2 operator/(Vec2 a, double s);
double positive_mod(double value, double period);
double parallax_factor(double reference_depth, double depth);
double depth_from_factor(double reference_depth, double factor);
Vec2 layer_offset(Vec2 camera_px, double factor, Vec2 drift_px_sec={}, double time_sec=0.0);
double atmospheric_factor(double factor, double density);
double horizon_envelope(double screen_v, double horizon, double falloff);
Color srgb_to_linear(Color c); Color linear_to_srgb(Color c);
double focal_length_pixels(double viewport_height, double vertical_fov_radians);
Vec2 pinhole_project(Vec3 point_camera_relative, double focal_pixels);
Vec2 wrap_offset(Vec2 offset, Vec2 tile_size);
}
