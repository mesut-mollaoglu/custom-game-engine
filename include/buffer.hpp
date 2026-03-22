#ifndef BUFFER_HPP
#define BUFFER_HPP

inline constexpr std::size_t GetGLenumSize(const GLenum& type)
{
    switch(type)
    {
    	case GL_BYTE:
    	case GL_UNSIGNED_BYTE:
    		return sizeof(GLbyte);
    	case GL_SHORT:
    	case GL_UNSIGNED_SHORT:
    		return sizeof(GLshort);
    	case GL_INT_2_10_10_10_REV:
    	case GL_INT:
    	case GL_UNSIGNED_INT_2_10_10_10_REV:
    	case GL_UNSIGNED_INT:
    		return sizeof(GLint);
    	case GL_FLOAT:
    		return sizeof(GLfloat);
    	case GL_DOUBLE:
    		return sizeof(GLdouble);
    	case GL_FIXED:
    		return sizeof(GLfixed);
    	case GL_HALF_FLOAT:
    		return sizeof(GLhalf);
    }
    return 0;
}

class VAO
{
public:
    inline VAO(const VAO& vao) = delete;
    inline VAO& operator=(const VAO& vao) = delete;
    VAO(VAO&& vao);
    VAO();
    VAO& operator=(VAO&& vao);
public:
    void Build();
public:
    void Bind();
    void Unbind();
public:
    const GLuint& GetId() const;
public:
    void Release();
    virtual ~VAO();
private:
    GLuint m_id;
};

template <class ObjectT, GLint Type> 
class Buffer
{
public:
    inline Buffer(const Buffer& buf) = delete;
    inline Buffer& operator=(const Buffer& buf) = delete;
    Buffer(Buffer&& buf);
    Buffer(const std::size_t& size = 0ull, const GLint& flag = GL_STATIC_DRAW);
    Buffer& operator=(Buffer&& buf);
public:
    template <typename ContT, typename ObjT = ObjectT>
    void Build(const ContT& cont,
        const GLint& flag = GL_STATIC_DRAW,
        std::enable_if_t<is_contiguous_v<ContT> &&
            std::is_same_v<ObjT, inner_type_t<ContT>>>* = nullptr);
    void Build(const GLint& flag = GL_STATIC_DRAW);
    void Build(const ObjectT* data,
        const std::size_t& size,
        const GLint& flag = GL_STATIC_DRAW);
public:
    template <typename ContT, typename ObjT = ObjectT>
    void Map(const ContT& cont,
        const std::size_t& offset = 0ull,
        std::enable_if_t<is_contiguous_v<ContT> &&
            std::is_same_v<ObjT, inner_type_t<ContT>>>* = nullptr);
    void Map(const ObjectT* data, 
        const std::size_t& size, 
        const std::size_t& offset = 0ull);
public:
    template <GLint T = Type, typename = std::enable_if_t<T == GL_ARRAY_BUFFER>>
    void AddAttrib(const std::size_t& index, 
        const std::size_t& size, 
        const std::size_t& offset, 
        const GLint& type = GL_FLOAT);
    void AddMatrixAttrib(
        const std::size_t& index, 
        const std::size_t& size, 
        const std::size_t& offset, 
        const GLint& type = GL_FLOAT);
public:
    void Bind();
    void Unbind();
public:
    const GLuint& GetId() const;
public:
    void Release();
    virtual ~Buffer();
private:
    GLuint m_id;
    GLint m_flag;
    std::size_t m_size;
};

#endif