#include "mesh.hpp"

void BuildCube(Mesh& mesh, bool map)
{
    static constexpr std::array<default_3d_vertex, 36> vertices = 
    {
        {{-0.5f, -0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}, vec4::One()},
        {{ 0.5f,  0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}, vec4::One()},
        {{ 0.5f, -0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {1.0f, 0.0f}, vec4::One()},
        {{ 0.5f,  0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}, vec4::One()},
        {{-0.5f, -0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}, vec4::One()},
        {{-0.5f,  0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {0.0f, 1.0f}, vec4::One()},
        {{-0.5f, -0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}, vec4::One()},
        {{ 0.5f, -0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {1.0f, 0.0f}, vec4::One()},
        {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}, vec4::One()},
        {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}, vec4::One()},
        {{-0.5f,  0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {0.0f, 1.0f}, vec4::One()},
        {{-0.5f, -0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}, vec4::One()},
        {{-0.5f,  0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}, vec4::One()},
        {{-0.5f,  0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}, vec4::One()},
        {{-0.5f, -0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}, vec4::One()},
        {{-0.5f, -0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}, vec4::One()},
        {{-0.5f, -0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}, vec4::One()},
        {{-0.5f,  0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}, vec4::One()},
        {{ 0.5f,  0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}, vec4::One()},
        {{ 0.5f, -0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}, vec4::One()},
        {{ 0.5f,  0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}, vec4::One()},
        {{ 0.5f, -0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}, vec4::One()},
        {{ 0.5f,  0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}, vec4::One()},
        {{ 0.5f, -0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}, vec4::One()},
        {{-0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}, vec4::One()},
        {{ 0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 1.0f}, vec4::One()},
        {{ 0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}, vec4::One()},
        {{ 0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}, vec4::One()},
        {{-0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 0.0f}, vec4::One()},
        {{-0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}, vec4::One()},
        {{-0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}, vec4::One()},
        {{ 0.5f,  0.5f , 0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}, vec4::One()},
        {{ 0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f}, vec4::One()},
        {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}, vec4::One()},
        {{-0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}, vec4::One()},
        {{-0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 0.0f}, vec4::One()}
    };
    if(map)
        mesh.Map(vertices);
    else
        mesh.Build(vertices);
}

void BuildCylinderCap(std::vector<default_3d_vertex>& vertices, std::vector<std::uint32_t>& indices, bool isTop, const std::size_t& offset, const std::size_t& tesselation)
{
    const float ang = twoPi<float> / tesselation;
    const float y = isTop ? 1.0f : -1.0f;
    for(std::size_t i = 0; i < tesselation; i++)
    {
        const vec2 uv = {std::cos(ang * i), std::sin(ang * i)};
        const vec3 pos = {uv.x, y, uv.y};
        vertices.push_back({
            .position = pos * 0.5f,
            .normal = pos,
            .texcoord = uv * 0.5f + 0.5f,
            .color = vec4::One()
        });
    }
    for(std::size_t i = 0; i < tesselation - 2; i++)
    {
        indices.push_back(offset + 1);
        indices.push_back(offset + i + 1);
        indices.push_back(offset + i + 2);
    }
}

void BuildCone(Mesh& mesh, const std::size_t& tesselation, bool map)
{
    std::vector<default_3d_vertex> vertices;
    std::vector<std::uint32_t> indices;
    const float ang = twoPi<float> / tesselation;
    vertices.reserve(tesselation + 1);
    indices.reserve(3 * tesselation);
    for(std::size_t i = 0; i < tesselation; i++)
    {
        const vec3 pos = {std::cos(ang * i), -1.0f, std::sin(ang * i)};
        vertices.push_back({
            .position = pos * 0.5f,
            .normal = pos,
            .texcoord = {(float)i / tesselation, 1.0f},
            .color = vec4::One()
        });
    }
    vertices.push_back({
        .position = {0.0f, 0.5f, 0.0f},
        .normal = vec3::Up(),
        .texcoord = vec2::Zero(),
        .color = vec4::One()
    });
    for(std::size_t i = 0; i < tesselation; i++) 
    {
    	indices.push_back(i);
    	indices.push_back(tesselation);
    	indices.push_back((i + 1) % tesselation);
    }
    BuildCylinderCap(vertices, indices, false, tesselation, tesselation);
    if(map)
        mesh.Map(vertices, indices);
    else
        mesh.Build(vertices, indices);
}

void BuildCylinder(Mesh& mesh, const std::size_t& tesselation, bool map)
{
    std::vector<default_3d_vertex> vertices;
    std::vector<std::uint32_t> indices;
    const float ang = twoPi<float> / tesselation;
    vertices.reserve(2 * tesselation);
    for(std::size_t i = 0; i < tesselation; i++)
    {
        const vec3 top = {std::cos(ang * i), 1.0f, std::sin(ang * i)};
        const vec2 uv = {(float)i / tesselation, 0.0f};
        vertices.push_back({
            .position = top * 0.5f,
            .normal = top,
            .texcoord = uv,
            .color = vec4::One()
        });
        const vec3 bottom = {top.x, -1.0f, top.z};
        vertices.push_back({
            .position = bottom * 0.5f,
            .normal = bottom,
            .texcoord = {uv.x, 1.0f},
            .color = vec4::One()
        });
    }
    const std::size_t size = 2 * tesselation;
    indices.reserve(6 * size);
    for(std::size_t i = 0; i < size; i++)
    {
        indices.push_back(i);
        indices.push_back((i + 1) % size);
        indices.push_back((i + 2) % size);
        indices.push_back((i + 1) % size);
        indices.push_back((i + 2) % size);
        indices.push_back((i + 3) % size);
    }
    BuildCylinderCap(vertices, indices, false, 2 * tesselation, tesselation);
    BuildCylinderCap(vertices, indices, true, 3 * tesselation, tesselation);
    if(map)
        mesh.Map(vertices, indices);
    else
        mesh.Build(vertices, indices);
}

void BuildIcosehadron(Mesh& mesh, int depth, bool map)
{
    static constexpr float x = 0.525731112119133606f;
    static constexpr float z = 0.850650808352039932f;
    static constexpr vec3 s_kDefaultVertices[12] = 
    {
        {-x, 0.0f, z}, {x, 0.0f, z}, {-x, 0.0f, -z}, {x, 0.0f, -z},
        {0.0f, z, x}, {0.0f, z, -x}, {0.0f, -z, x}, {0.0f, -z, -x},
        {z, x, 0.0f}, {-z, x, 0.0f}, {z, -x, 0.0f}, {-z, -x, 0.0f}
    };
    static constexpr usvec3 s_kDefaultIndices[20] = 
    {
        {0,4,1}, {0,9,4}, {9,5,4}, {4,5,8}, {4,8,1},
        {8,10,1}, {8,3,10}, {5,3,8}, {5,2,3}, {2,7,3},
        {7,10,3}, {7,6,10}, {7,11,6}, {11,0,6}, {0,1,6},
        {6,1,10}, {9,0,11}, {9,11,2}, {9,2,5}, {7,2,11}
    };
    auto CalculateTexcoord = [](const vec3& pos) -> const vec2
    {
        return {0.5f * (1.0f + std::atan2(pos.z, pos.x) * oneOverPi<float>), std::acos(pos.y) * oneOverPi<float>};
    };
    std::vector<default_3d_vertex> vertices;
    for(std::size_t i = 0; i < std::size(s_kDefaultIndices); i++)
        SubdivideFace(vertices, s_kDefaultVertices[s_kDefaultIndices[i][0]], s_kDefaultVertices[s_kDefaultIndices[i][1]], s_kDefaultVertices[s_kDefaultIndices[i][2]], depth);
    for(std::size_t i = 0; i < vertices.size(); i+=3)
    {
        const vec3 normal = GetSurfaceNormal(vertices[i].position, vertices[i + 1].position, vertices[i + 2].position);
        vertices[i].normal = vertices[i + 1].normal = vertices[i + 2].normal = normal;
        vertices[i].color = vertices[i + 1].color = vertices[i + 2].color = vec4::One();
        vertices[i].texcoord = CalculateTexcoord(vertices[i].position);
        vertices[i + 1].texcoord = CalculateTexcoord(vertices[i + 1].position);
        vertices[i + 2].texcoord = CalculateTexcoord(vertices[i + 2].position);
    }
    if(map)
        mesh.Map(vertices);
    else
        mesh.Build(vertices);
}

void BuildCapsule(Mesh& mesh, float height, const std::size_t& tesselation, bool map)
{
    const std::size_t sectorCount = tesselation * 2;
    const std::size_t stackCount = tesselation;
    std::vector<default_3d_vertex> vertices;
    std::vector<std::uint32_t> indices;
    const float sectorStep = twoPi<float> / sectorCount;
    const float stackStep = pi<float> / stackCount;
    vertices.reserve(stackCount * sectorCount);
    for(std::size_t i = 0; i <= stackCount; i++)
    {
        const float stackAngle = halfPi<float> - i * stackStep;    
        for(std::size_t j = 0; j <= sectorCount; j++)
        {
            const float sectorAngle = j * sectorStep;
            const vec3 pos = 
            {
                std::cos(stackAngle) * std::cos(sectorAngle),
                std::cos(stackAngle) * std::sin(sectorAngle) + (j >= stackCount ? -height : height),
                std::sin(stackAngle)
            };
            vec2 uv = {(float)j / sectorCount, (float)i / stackCount};
            if(j == stackCount && height != 0.0f)
                uv.x = 1.0f;
            vertices.push_back({
                .position = pos * 0.5f,
                .normal = pos,
                .texcoord = uv,
                .color = vec4::One()
            });
        }
    }
    const std::size_t stride = sectorCount + 1;
    indices.reserve(stride * stackCount);
    for (std::size_t i = 0; i < stackCount; i++)
        for (std::size_t j = 0; j <= sectorCount; j++)
        {
            const std::size_t offset0 = i + 1;
            const std::size_t offset1 = (j + 1) % stride;
            indices.push_back(i * stride + j);
            indices.push_back(offset0 * stride + j);
            indices.push_back(i * stride + offset1);
            indices.push_back(i * stride + offset1);
            indices.push_back(offset0 * stride + j);
            indices.push_back(offset0 * stride + offset1);
        }
    if(map)
        mesh.Map(vertices, indices);
    else
        mesh.Build(vertices, indices);
}

void BuildSphere(Mesh& mesh, const std::size_t& tesselation, bool map)
{
    BuildCapsule(mesh, 0.0f, tesselation, map);
}

void BuildModelFromFile(std::vector<Mesh>& model, const std::string& file)
{
    model.clear();
    Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(file, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals);
    if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
        return;
    auto processNode = [&](aiNode* node, const aiScene* scene)
    {
        auto processNodeHelper = [&](aiNode* node, const aiScene* scene, auto& processNodeRef) mutable -> void
        {
            for(std::size_t i = 0; i < node->mNumMeshes; i++)
            {
                Mesh newMesh;
                aiMesh *mesh = scene->mMeshes[node->mMeshes[i]]; 
                std::vector<default_3d_vertex> vertices;
                std::vector<std::uint32_t> indices;
                for(std::size_t j = 0; j < mesh->mNumVertices; j++)
                    vertices.push_back({
                        .position = FromAssimpVector3(mesh->mVertices[j]),
                        .normal = FromAssimpVector3(mesh->mNormals[j]),
                        .texcoord = mesh->mTextureCoords[0] ? (vec2)FromAssimpVector3(mesh->mTextureCoords[0][j]).xy : vec2::Zero(),
                        .color = vec4::One()
                    });
                for(std::size_t j = 0; j < mesh->mNumFaces; j++)
                    for(std::size_t k = 0; k < mesh->mFaces[j].mNumIndices; k++)
                        indices.push_back(mesh->mFaces[j].mIndices[k]);
                newMesh.Build(vertices, indices);
                model.push_back(std::move(newMesh));
                //TODO: Process materials
            }
            for(std::size_t i = 0; i < node->mNumChildren; i++)
                processNodeRef(node->mChildren[i], scene, processNodeRef);
        };
        processNodeHelper(node, scene, processNodeHelper);
    };
    processNode(scene->mRootNode, scene);
}