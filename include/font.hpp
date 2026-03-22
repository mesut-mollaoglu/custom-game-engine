#ifndef FONT_HPP
#define FONT_HPP

class Font : public Sprite
{
public:
    Font(const std::string& s);
public:
    Rect<std::int32_t> GetCharacter(char c) const;
};

#endif