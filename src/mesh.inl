template <typename ContTL, typename ContTR>
inline void Mesh::Build(
    const ContTL& vertices,
    const ContTR& indices,
    int flag, std::enable_if_t<is_container_v<ContTL, ContTR> && 
        std::is_same_v<default_3d_vertex, inner_type_t<ContTL>> &&
        std::is_same_v<std::uint32_t, inner_type_t<ContTR>>>*)
{
    m_vao.Build();
    m_vbo.Build(vertices, flag);
    m_vbo.AddAttrib(0, 3, offsetof(default_3d_vertex, position));
    m_vbo.AddAttrib(1, 3, offsetof(default_3d_vertex, normal));
    m_vbo.AddAttrib(2, 2, offsetof(default_3d_vertex, texcoord));
    m_vbo.AddAttrib(3, 4, offsetof(default_3d_vertex, color));
    if((m_useIndexBuffer = !indices.empty())) 
    {
        m_numIndices = indices.size();
        m_ebo.Build(indices, flag);
    }
    else
        m_numIndices = vertices.size();
}

template <typename ContTL, typename ContTR>
inline void Mesh::Map(
    const ContTL& vertices,
    const ContTR& indices,
    std::enable_if_t<is_container_v<ContTL, ContTR> &&
        std::is_same_v<default_3d_vertex, inner_type_t<ContTL>> &&
        std::is_same_v<std::uint32_t, inner_type_t<ContTR>>>*)
{
    m_vao.Bind();
    m_vbo.Map(vertices);
    if((m_useIndexBuffer = !indices.empty()))
    {
        m_numIndices = indices.size();
        m_ebo.Map(indices);
    }
    else
    {
        m_numIndices = vertices.size();
        m_ebo.Release();
    }
    m_vao.Unbind();
}

inline void Mesh::Draw(Window* windowHandle)
{
    if(!m_numIndices) return;
    windowHandle->SetShader(3);
    windowHandle->GetActiveShader()->SetUniform("u_meshWorldMatrix", transform.GetWorldMatrix());
    for(std::int32_t i = 0; i < g_kMaterialCount; i++)
        materials[i].Set(windowHandle->GetActiveShader(), "u_materials[" + std::to_string(i) + "]");
    m_vao.Bind();
    if(m_useIndexBuffer)
        glDrawElements(m_drawMode, m_numIndices, GetGLIndexType<std::uint32_t>(), NULL);
    else
        glDrawArrays(m_drawMode, 0, m_numIndices);
    m_vao.Unbind();
}