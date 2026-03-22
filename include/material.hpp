#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include <cstdint>
#include "linalg/vector.hpp"

class Shader;

struct Material
{
    bool enabled = false;
    uint32_t mapAlbedo = 0u;
    uint32_t mapRoughness = 0u;
    uint32_t mapEmission = 0u;
    uint32_t mapNormal = 0u;
    uint32_t mapMetallic = 0u;
    linalg::vec3 colAmbient = linalg::vec3::One();
    linalg::vec3 colDiffuse = linalg::vec3::One();
    linalg::vec3 colSpecular = linalg::vec3::One();
    linalg::vec3 colEmission = linalg::vec3::Zero();
    void Set(Shader* shader, const std::string& s);
};

#endif