#ifndef TOKENIZER_HPP_
#define TOKENIZER_HPP_

#include <cstdint>
#include <string_view>
#include <vector>

class Token
{
public:
    enum class Type : uint8_t
    {
        COMMA,
        PERIOD,
        OPEN_BRACKET,
        CLOSE_BRACKET,
        OPEN_PARENT,
        CLOSE_PARENT,
        STRING
    };
};

class Parser
{
public:
    static void Tokenize(std::vector<Token>&, const std::string_view&);
};

#include "tokenizer.inl"

#endif /*TOKENIZER_HPP_*/