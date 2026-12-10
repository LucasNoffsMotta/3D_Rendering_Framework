#pragma once

#include "Texture.h"
#include <unordered_map>
#include <glm/glm.hpp>


static class ShadowMapManager
{
private:
	std::vector<Texture*> ShadowMaps;
	
	std::vector<glm::vec4> GetFrustrumCornersWorldSpace(const glm::mat4& proj, const glm::mat4& view);

};
