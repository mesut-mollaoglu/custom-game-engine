inline Light::Type PointLight::GetType() const
{
    return Light::Type::Point;
}

inline void PointLight::Set(Shader& shader, const std::string& s)
{
    shader.SetUniform(s + ".Enabled", enabled);
    shader.SetUniform(s + ".Position", lightPos);
    shader.SetUniform(s + ".Color", colLight);
    shader.SetUniform(s + ".Constant", constant);
    shader.SetUniform(s + ".Linear", linear);
    shader.SetUniform(s + ".Quadratic", quadratic);
}

inline float PointLight::Calculate(const vec3& view, const vec3& norm) const
{
    return 0.0f;
}

inline Light::Type DirectionalLight::GetType() const
{
    return Light::Type::Directional;
}

inline void DirectionalLight::Set(Shader& shader, const std::string& s)
{
    shader.SetUniform(s + ".Enabled", enabled);
    shader.SetUniform(s + ".Direction", direction);
    shader.SetUniform(s + ".Color", colLight);
}

inline float DirectionalLight::Calculate(const vec3& view, const vec3& norm) const
{
    const float diffuse = 0.5f * Max(Dot(norm, direction.Norm()), 0.0f);
    const vec3 refl = Reflect(-direction.Norm(), norm);
    const float specular = 0.8f * std::pow(Max(Dot(view, refl), 0.0f), 32.0f);
    return 0.1f + diffuse + specular;
}

inline Light::Type SpotLight::GetType() const
{
    return Light::Type::Spot;
}

inline void SpotLight::Set(Shader& shader, const std::string& s)
{
    shader.SetUniform(s + ".Enabled", enabled);
    shader.SetUniform(s + ".Color", colLight);
    shader.SetUniform(s + ".Constant", constant);
    shader.SetUniform(s + ".Linear", linear);
    shader.SetUniform(s + ".Quadratic", quadratic);
    shader.SetUniform(s + ".CutOff", cutOff);
    shader.SetUniform(s + ".OuterCutOff", outerCutOff);
    shader.SetUniform(s + ".Position", lightPos);
    shader.SetUniform(s + ".Direction", direction);
}

inline float SpotLight::Calculate(const vec3& view, const vec3& norm) const
{
    return 0.0f;
}