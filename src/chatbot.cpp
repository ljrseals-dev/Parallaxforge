#include "parallaxforge/chatbot.hpp"
#include "parallaxforge/math.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>
namespace pf {
static std::string lower(std::string s){std::transform(s.begin(),s.end(),s.begin(),[](unsigned char c){return char(std::tolower(c));});return s;}
std::string OfflineChatbot::model_name()const{return model_==AssistantModel::ParallaxMath?"ParallaxMath":"CinematicArtDirector";}
std::string OfflineChatbot::math_reply(const std::string&msg,Scene&s){
 const auto q=lower(msg);std::ostringstream o;
 if(q.find("layers")!=std::string::npos){o<<"Scene: "<<s.name<<"\n";for(const auto&l:s.layers)o<<"- "<<l.name<<": depth="<<l.depth<<", factor="<<l.factor<<", offset=(-camera.x*p, -camera.y*p)\n";return o.str();}
 if(q.rfind("depth ",0)==0){std::istringstream in(msg);std::string cmd,name;double d{};in>>cmd>>name>>d;if(!in||d<=0)return "Usage: depth LAYER_TOKEN POSITIVE_DEPTH";for(auto&l:s.layers)if(lower(l.name).find(lower(name))!=std::string::npos){l.depth=d;l.factor=parallax_factor(s.reference_depth,d);o<<"Updated "<<l.name<<": p=d_ref/d="<<s.reference_depth<<"/"<<d<<"="<<l.factor;return o.str();}return "Layer not found. Type layers.";}
 if(q.find("formula")!=std::string::npos||q.find("math")!=std::string::npos||q.find("3d")!=std::string::npos)
 return "Depth normalization: p=d_ref/d. Camera translation: Δx=-f_px·ΔX/d and Δy=-f_px·ΔY/d. Layer offset: o(t)=-p·c(t)+v_drift·t. Pinhole projection: x=f_px·X/(-Z), y=f_px·Y/(-Z), with f_px=(H/2)/tan(FOV_y/2). Periodic wrap: W(o,T)=o-T·floor(o/T). Beer-Lambert haze: k=1-exp(-ρ(1/p-1)), clamped to [0,1] and zero for p≥1. Apply haze in linear-light RGB.";
 if(q.find("help")!=std::string::npos||q=="?")return "ParallaxMath commands: formulas | layers | depth TOKEN VALUE | camera X Y | render [FILE] | model art | help | quit";
 return "ParallaxMath is active. Ask for formulas, list layers, or set depth with `depth Mid 20`.";
}
std::string OfflineChatbot::art_reply(const std::string&msg,Scene&s){
 const auto q=lower(msg);std::ostringstream o;
 if(q.find("help")!=std::string::npos||q=="?")return "CinematicArtDirector commands: dramatic | forest | layers | save FILE | load FILE | model math | render [FILE] | help | quit. Describe a mood such as storm, dusk, moonlit, or ancient.";
 if(q.find("dramatic")!=std::string::npos||q.find("storm")!=std::string::npos||q.find("cinematic")!=std::string::npos){
   s=forest_ruins_scene();s.name="Cathedral Valley — Dramatic Dusk";
   s.sky={0.80,0.48,0.36,1};s.horizon=0.52;s.horizon_falloff=0.26;
   for(auto&l:s.layers){if(l.name=="Distant Mountains"){l.haze_density=0.58;l.haze_strength=0.95;}if(l.name=="Mid-Ground Forest Ruins"){l.haze_density=0.85;l.haze_strength=0.72;}}
   return "Art direction applied: Cathedral Valley — Dramatic Dusk. Keep the sky nearly camera-locked, mountains slow, ruins medium-speed, and foreground foliage fast. Push warm sunset luminance against cool teal shadows; preserve silhouette readability and atmospheric separation.";
 }
 if(q.find("forest")!=std::string::npos||q.find("preset")!=std::string::npos){s=forest_ruins_scene();return "Loaded Forest Ruins: distant mountain silhouettes, misted conifer forest, ancient masonry, torch-lit foreground path.";}
 if(q.find("layers")!=std::string::npos){o<<"Art stack for "<<s.name<<":\n";for(const auto&l:s.layers)o<<"- "<<l.name<<" (depth "<<l.depth<<", factor "<<l.factor<<")\n";return o.str();}
 if(q.rfind("save ",0)==0){auto p=msg.substr(5);return save_scene(s,p)?"Saved scene: "+p:"Unable to save scene.";}
 if(q.rfind("load ",0)==0){auto p=msg.substr(5);std::string e;return load_scene(s,p,e)?"Loaded scene: "+p:"Load failed: "+e;}
 return "CinematicArtDirector is active. Try `dramatic` for a high-contrast sunset ruin scene, `forest` for the reference preset, or `model math` for exact equations.";
}
std::string OfflineChatbot::reply(const std::string&msg,Scene&s){
 auto q=lower(msg);
 if(q.rfind("model ",0)==0){auto choice=q.substr(6);if(choice.find("math")!=std::string::npos){model_=AssistantModel::ParallaxMath;return "Switched to ParallaxMath — formula-first local scene reasoning.";}if(choice.find("art")!=std::string::npos||choice.find("director")!=std::string::npos){model_=AssistantModel::CinematicArtDirector;return "Switched to CinematicArtDirector — mood, composition, palette, and scene direction.";}return "Choose `model math` or `model art`.";}
 if(q=="help"||q=="?")return "Two offline models: `model math` (depth/projection/formulas) and `model art` (scene design/mood). Shared commands: layers, dramatic, forest, depth TOKEN VALUE, save FILE, load FILE, render [FILE], camera X Y, quit.";
 if(q.rfind("camera ",0)==0)return "Camera command is handled by the CLI. Supply two coordinates: camera X Y.";
 return model_==AssistantModel::ParallaxMath?math_reply(msg,s):art_reply(msg,s);
}
}
