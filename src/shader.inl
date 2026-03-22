const std::unordered_map<std::string_view, AcceptedType> g_kMapShaderConstants = 
{
    {"MATERIAL_COUNT", g_kMaterialCount},
    {"DIR_LIGHTS_COUNT", g_kDirLightCount},
    {"SPOT_LIGHTS_COUNT", g_kSpotLightCount},
    {"POINT_LIGHTS_COUNT", g_kPointLightCount},
    {"MAX_SPRITES", g_kSpriteBatchMaxSprites},
    {"LOOKUP_FUNCTION", []() -> std::string
    {
        std::string s = "switch(Input.Texture){";
        for(std::uint32_t i = 0u; i < g_kSpriteBatchMaxSprites; i++)
            s += "case " + std::to_string(i) + "u: return texture(u_buffers[" + std::to_string(i) + "u], Input.Texcoord);";
        return s + "default: return vec4(0.0);}";
    }()}
};

template <typename StringT>
inline AcceptedType::AcceptedType(const StringT& s, std::enable_if_t<std::is_convertible_v<StringT, std::string_view>>*) : s(s) {}

template <typename T>
inline AcceptedType::AcceptedType(const T& x, std::enable_if_t<std::is_arithmetic_v<T>>*) : s(std::to_string(x)) {}

inline AcceptedType::operator std::string() const
{
    return s;
}