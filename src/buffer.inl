inline VAO::VAO(VAO&& vao) : m_id(vao.m_id) {vao.m_id = 0u;}

inline VAO::VAO() : m_id(0u) {}

inline VAO& VAO::operator=(VAO&& vao)
{
    if(this != &vao)
    {
        Release();
        m_id = vao.m_id;
        vao.m_id = 0u;
    }
    return *this;
}

inline void VAO::Build()
{
    glGenVertexArrays(1, &m_id);
    glBindVertexArray(m_id);
}

inline void VAO::Bind()
{
    if(!m_id) Build();
    glBindVertexArray(m_id);
}

inline void VAO::Unbind()
{
    glBindVertexArray(0);
}

inline const GLuint& VAO::GetId() const
{
    return m_id;
}

inline void VAO::Release()
{
    if(!m_id) return;
    glDeleteVertexArrays(1, &m_id);
    m_id = 0u;
}

inline VAO::~VAO()
{
    Release();
}

template <class ObjectT, GLint Type>
inline Buffer<ObjectT, Type>::Buffer(Buffer<ObjectT, Type>&& buf)
: m_id(buf.m_id), m_flag(buf.m_flag), m_size(buf.m_size)
{
    buf.m_id = 0u;
    buf.m_size = 0ull;
}

template <class ObjectT, GLint Type>
inline Buffer<ObjectT, Type>::Buffer(const std::size_t& size, const GLint& flag) 
: m_id(0u), m_flag(flag), m_size(size) {}

template <class ObjectT, GLint Type>
inline Buffer<ObjectT, Type>& Buffer<ObjectT, Type>::operator=(Buffer<ObjectT, Type>&& buf)
{
    if(this != &buf)
    {
        Release();
        m_id = buf.m_id;
        m_size = buf.m_size;
        m_flag = buf.m_flag;
        buf.m_id = 0u;
        buf.m_size = 0ull;
    }
    return *this;
}

template <class ObjectT, GLint Type>
template <typename ContT, typename ObjT>
inline void Buffer<ObjectT, Type>::Build(
    const ContT& cont,
    const GLint& flag,
    std::enable_if_t<is_contiguous_v<ContT> &&
        std::is_same_v<ObjT, inner_type_t<ContT>>>*)
{
    Build(cont.data(), cont.size(), flag);
}

template <class ObjectT, GLint Type>
inline void Buffer<ObjectT, Type>::Build(const GLint& flag)
{
    Build(NULL, 0ull, flag);
}

template <class ObjectT, GLint Type>
inline void Buffer<ObjectT, Type>::Build(
    const ObjectT* data,
    const std::size_t& size,
    const GLint& flag) 
{
    glGenBuffers(1, &m_id);
    glBindBuffer(Type, m_id);
    glBufferData(Type, (m_size = size) * sizeof(ObjectT), data, m_flag = flag);
}

template <class ObjectT, GLint Type>
template <typename ContT, typename ObjT>
inline void Buffer<ObjectT, Type>::Map(
    const ContT& cont,
    const std::size_t& offset,
    std::enable_if_t<is_contiguous_v<ContT> &&
        std::is_same_v<ObjT, inner_type_t<ContT>>>*)
{
    this->Map(cont.data(), cont.size(), offset);
}

template <class ObjectT, GLint Type>
inline void Buffer<ObjectT, Type>::Map(
    const ObjectT* data, 
    const std::size_t& size, 
    const std::size_t& offset)
{
    if(!m_id) return Build(data, size, m_flag);
    glBindBuffer(Type, m_id);
    if(size + offset <= m_size)
        glBufferSubData(Type, sizeof(ObjectT) * offset, sizeof(ObjectT) * size, data);
    else
        glBufferData(Type, sizeof(ObjectT) * (m_size = size + offset), data, m_flag);
}

template <class ObjectT, GLint Type>
template <GLint T, typename>
inline void Buffer<ObjectT, Type>::AddAttrib(
    const std::size_t& index, 
    const std::size_t& size, 
    const std::size_t& offset, 
    const GLint& type)
{
    if(!m_id) Build(m_flag);
    glVertexAttribPointer(index, size, type, GL_FALSE, sizeof(ObjectT), (void*)offset);
    glEnableVertexAttribArray(index);
}

template <class ObjectT, GLint Type>
inline void Buffer<ObjectT, Type>::AddMatrixAttrib(
    const std::size_t& index, 
    const std::size_t& size, 
    const std::size_t& offset, 
    const GLint& type)
{
    for(std::size_t i = 0ull; i < size; i++)
        AddAttrib(index + i, size, offset + i * GetGLenumSize(type) * size);
}

template <typename ObjectT, GLint Type>
inline void Buffer<ObjectT, Type>::Bind()
{
    if(!m_id) Build(m_flag);
    glBindBuffer(Type, m_id);
}

template <typename ObjectT, GLint Type>
inline void Buffer<ObjectT, Type>::Unbind() 
{
    glBindBuffer(Type, 0);
}

template <typename ObjectT, GLint Type>
inline const GLuint& Buffer<ObjectT, Type>::GetId() const
{
    return m_id;
}

template <typename ObjectT, GLint Type>
inline void Buffer<ObjectT, Type>::Release()
{
    if(!m_id) return;
    glDeleteBuffers(1, &m_id);
    m_id = 0u;
    m_size = 0ull;
}

template <typename ObjectT, GLint Type>
inline Buffer<ObjectT, Type>::~Buffer()
{
    Release();
}