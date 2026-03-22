inline Font::Font(const std::string& s)
{
    std::ifstream f(s);
    std::string file = {std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
    f.close();
    m_sprWidth = 512;
    m_sprHeight = 512;
    m_vecPixels.resize(m_sprWidth * m_sprHeight, Colors::Transparent);
    [[maybe_unused]] int lineHeight = 64;
    static constexpr std::string_view alpha = " !\"#$%&'()*+`-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
}

inline Rect<std::int32_t> Font::GetCharacter(char c) const
{
    if(std::isspace(c))
        return Rect<std::int32_t>{0, 0};
    
}