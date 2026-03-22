std::uint32_t Random::Seed::s_state = 0u;

inline std::size_t std::hash<TypeInfoRef>::operator()(const TypeInfoRef& key) const
{
    return key.get().hash_code();
}

inline bool std::equal_to<TypeInfoRef>::operator()(const TypeInfoRef& lhs, const TypeInfoRef& rhs) const
{
    return lhs.get() == rhs.get();
}

inline std::size_t std::hash<MapKey>::operator()(const MapKey& key) const
{
    return std::hash<std::variant<std::size_t, std::string>>()(*const_cast<MapKey&>(key).GetAddressOf());
}