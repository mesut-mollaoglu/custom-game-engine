#ifndef LIGHT_HPP
#define LIGHT_HPP

#include <cstdint>
#include "linalg/vector.hpp"
#include <ostream>

class Shader;

class Light
{
public:
    enum class Type : std::uint8_t
    {
        Point,
        Directional,
        Spot
    };
public:
    bool enabled = false;
    linalg::vec3 lightPos = linalg::vec3::Zero();
    linalg::vec3 colLight = linalg::vec3::One();
public:
    virtual void Set(Shader& shader, const std::string& s) = 0;
    virtual Type GetType() const = 0;
    virtual float Calculate(const linalg::vec3& norm, const linalg::vec3& view) const;
};

class PointLight : public Light
{
public:
    Light::Type GetType() const override;
    void Set(Shader& shader, const std::string& s) override;
    float Calculate(const linalg::vec3& view, const linalg::vec3& norm) const override;
public:
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
public:
    static inline constexpr uint16_t kmaxCount = 4u;
};

class DirectionalLight : public Light
{
public:
    Light::Type GetType() const override;
    void Set(Shader& shader, const std::string& s) override;
    float Calculate(const linalg::vec3& view, const linalg::vec3& norm) const override;
public:
    linalg::vec3 direction = linalg::vec3::Forward();
public:
    static inline constexpr uint16_t kmaxCount = 4u;
};

class SpotLight : public Light
{
public:
    Light::Type GetType() const override;
    void Set(Shader& shader, const std::string& s) override;
    float Calculate(const linalg::vec3& view, const linalg::vec3& norm) const override;
public:
    linalg::vec3 direction = linalg::vec3::Forward();
    float cutOff;
    float outerCutOff;
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
public:
    static inline constexpr uint16_t kmaxCount = 4u;
};

//for debugging
inline std::ostream& operator<<(std::ostream& os, const Light::Type& t)
{
    switch(t)
    {
        case Light::Type::Point: return os << "Light::Type::Point";
        case Light::Type::Spot: return os << "Light::Type::Spot";
        case Light::Type::Directional : return os << "Light::Type::Directional";
    }
    return os;
}

#endif