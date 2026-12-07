#pragma once
#include "parallaxforge/scene.hpp"
#include <string>
namespace pf {
enum class AssistantModel { ParallaxMath, CinematicArtDirector };
class OfflineChatbot {
public:
 std::string reply(const std::string& message, Scene& scene);
 AssistantModel model() const noexcept { return model_; }
 std::string model_name() const;
private:
 AssistantModel model_{AssistantModel::CinematicArtDirector};
 std::string math_reply(const std::string&, Scene&);
 std::string art_reply(const std::string&, Scene&);
};
}
