#include "parallaxforge/math.hpp"
#include <stdexcept>
namespace pf {
Vec2 operator+(Vec2 a, Vec2 b){return {a.x+b.x,a.y+b.y};}
Vec2 operator-(Vec2 a, Vec2 b){return {a.x-b.x,a.y-b.y};}
Vec2 operator*(Vec2 a,double s){return {a.x*s,a.y*s};}
Vec2 operator/(Vec2 a,double s){if(std::abs(s)<kEpsilon) throw std::domain_error("division by zero");return {a.x/s,a.y/s};}
double positive_mod(double v,double p){if(!(p>0.0)||!std::isfinite(p)) throw std::invalid_argument("wrap period must be finite and positive");return v-p*std::floor(v/p);}
double parallax_factor(double ref,double d){if(!(ref>0.0)||!(d>0.0))throw std::invalid_argument("depths must be positive");return std::clamp(ref/d,0.0,2.0);}
double depth_from_factor(double ref,double p){if(!(ref>0.0)||p<0.0)throw std::invalid_argument("invalid reference depth or factor");return p<=kEpsilon?std::numeric_limits<double>::infinity():ref/p;}
Vec2 layer_offset(Vec2 camera,double p,Vec2 drift,double t){return {-camera.x*p+drift.x*t,-camera.y*p+drift.y*t};}
double atmospheric_factor(double p,double density){if(density<0.0)throw std::invalid_argument("density cannot be negative");if(p<=kEpsilon)return 1.0;if(p>=1.0)return 0.0;return std::clamp(1.0-std::exp(-density*(1.0/p-1.0)),0.0,1.0);}
double horizon_envelope(double v,double h,double f){if(!(f>0.0))throw std::invalid_argument("falloff must be positive");const double q=(v-h)/f;return std::exp(-(q*q));}
static double clamp01(double x){return std::clamp(x,0.0,1.0);}
static double to_lin(double c){c=clamp01(c);return c<=0.04045?c/12.92:std::pow((c+0.055)/1.055,2.4);}
static double to_srgb(double c){c=clamp01(c);return c<=0.0031308?12.92*c:1.055*std::pow(c,1.0/2.4)-0.055;}
Color srgb_to_linear(Color c){return {to_lin(c.r),to_lin(c.g),to_lin(c.b),c.a};}
Color linear_to_srgb(Color c){return {to_srgb(c.r),to_srgb(c.g),to_srgb(c.b),c.a};}
double focal_length_pixels(double h,double fov){if(!(h>0.0)||!(fov>0.0&&fov<3.141592653589793))throw std::invalid_argument("invalid viewport height or FOV");return (h*0.5)/std::tan(fov*0.5);}
Vec2 pinhole_project(Vec3 p,double f){if(!(p.z<0.0))throw std::invalid_argument("point must be in front of camera (negative camera-space z)");const double d=-p.z;return {f*p.x/d,f*p.y/d};}
Vec2 wrap_offset(Vec2 o,Vec2 t){return {positive_mod(o.x,t.x),positive_mod(o.y,t.y)};}
}
