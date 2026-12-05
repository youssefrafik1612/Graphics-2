#include "render/Model.h"

#include "core/Paths.h"
#include "render/Texture.h"

#include <assimp/Importer.hpp>
#include <assimp/config.h>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <system_error>

Model::Model(const std::string& projectRelativePath)
{
    Load(projectRelativePath);
}

bool Model::Load(const std::string& projectRelativePath, bool keepParts)
{
    Release();
    path = projectRelativePath;

    const std::string full = Paths::Resolve(projectRelativePath);
    const size_t slash = full.find_last_of("/\\");
    directory = (slash == std::string::npos) ? std::string(".") : full.substr(0, slash);

    Assimp::Importer importer;
    // Drop point/line primitives: we only draw triangles.
    importer.SetPropertyInteger(AI_CONFIG_PP_SBP_REMOVE, aiPrimitiveType_POINT | aiPrimitiveType_LINE);
    // Normally parts that share a material are merged into one mesh. keepParts stops
    // that, so separate parts (doors, lids...) keep their own mesh and name.
    if (keepParts)
        importer.SetPropertyBool(AI_CONFIG_PP_PTV_KEEP_HIERARCHY, true);

    const unsigned int flags =
        aiProcess_Triangulate |            // quads / n-gons -> triangles
        aiProcess_FlipUVs |                // image (0,0) is top-left, OpenGL's is bottom-left
        aiProcess_GenSmoothNormals |       // make normals if the file has none (lighting!)
        aiProcess_JoinIdenticalVertices |  // smaller vertex buffers
        aiProcess_PreTransformVertices |   // bake node transforms: parts of the model line up
        aiProcess_SortByPType;             // needed for AI_CONFIG_PP_SBP_REMOVE

    const aiScene* scene = importer.ReadFile(full, flags);
    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
    {
        std::cerr << "[Model] Assimp could not load " << full << ": " << importer.GetErrorString() << "\n";
        return false;
    }

    ProcessNode(scene->mRootNode, scene);
    ComputeBounds();
    m_loaded = !meshes.empty();

    const glm::vec3 size = BoundsSize();
    std::cout << "[Model] " << projectRelativePath << ": " << meshes.size() << " meshes, "
              << VertexCount() << " vertices, size " << size.x << " x " << size.y << " x " << size.z;
    if (!HasAllDiffuseTextures())
        std::cout << "  <-- WARNING: some meshes have no diffuse texture (set SceneObject::overrideTexture)";
    std::cout << "\n";
    if (keepParts)
    {
        std::cout << "         parts:";
        for (const Mesh& m : meshes) std::cout << " [" << m.name << "]";
        std::cout << "\n";
    }
    return m_loaded;
}

std::unique_ptr<Model> Model::FromMeshes(std::vector<Mesh> meshList, const std::string& name)
{
    std::unique_ptr<Model> model(new Model());
    model->meshes = std::move(meshList);
    model->path = name;
    model->directory = ".";
    model->ComputeBounds();
    model->m_loaded = !model->meshes.empty();
    return model;
}

void Model::Draw(const Shader& shader, unsigned int overrideDiffuse,
                 const std::string& onlyPart, const std::string& hidePart) const
{
    for (const Mesh& mesh : meshes)
    {
        if (!onlyPart.empty() && mesh.name.find(onlyPart) == std::string::npos) continue;
        if (!hidePart.empty() && mesh.name.find(hidePart) != std::string::npos) continue;
        mesh.Draw(shader, overrideDiffuse);
    }
}

void Model::SplitByHeight(float y, const std::string& upperName)
{
    for (const Mesh& m : meshes)
        if (m.name == upperName) return;  // already split

    std::vector<Mesh> result;
    for (Mesh& src : meshes)
    {
        // Each side gets its own vertex list; old index -> new index per side.
        std::vector<Vertex> verts[2];
        std::vector<unsigned int> inds[2];
        std::vector<int> remap[2] = { std::vector<int>(src.vertices.size(), -1),
                                      std::vector<int>(src.vertices.size(), -1) };
        for (size_t i = 0; i + 2 < src.indices.size(); i += 3)
        {
            const unsigned int a = src.indices[i], b = src.indices[i + 1], c = src.indices[i + 2];
            const float centroidY = (src.vertices[a].Position.y + src.vertices[b].Position.y + src.vertices[c].Position.y) / 3.0f;
            const int side = centroidY > y ? 1 : 0;
            for (unsigned int v : { a, b, c })
            {
                if (remap[side][v] < 0)
                {
                    remap[side][v] = static_cast<int>(verts[side].size());
                    verts[side].push_back(src.vertices[v]);
                }
                inds[side].push_back(static_cast<unsigned int>(remap[side][v]));
            }
        }
        const std::string names[2] = { src.name, upperName };
        for (int side = 0; side < 2; ++side)
        {
            if (inds[side].empty()) continue;
            Mesh part(std::move(verts[side]), std::move(inds[side]), src.textures, src.baseColor);
            part.name = names[side];
            result.push_back(std::move(part));
        }
        src.Release();  // old GPU buffers (the textures are shared and kept)
    }
    meshes = std::move(result);
}

bool Model::PartBounds(const std::string& part, glm::vec3& outMin, glm::vec3& outMax) const
{
    bool found = false;
    for (const Mesh& mesh : meshes)
    {
        if (mesh.name.find(part) == std::string::npos) continue;
        for (const Vertex& v : mesh.vertices)
        {
            if (!found) { outMin = outMax = v.Position; found = true; }
            outMin = glm::min(outMin, v.Position);
            outMax = glm::max(outMax, v.Position);
        }
    }
    return found;
}

void Model::Release()
{
    for (Mesh& mesh : meshes) mesh.Release();
    meshes.clear();
    for (const MeshTexture& t : m_texturesLoaded) Texture::Delete(t.id);
    m_texturesLoaded.clear();
    m_loaded = false;
}

bool Model::HasAllDiffuseTextures() const
{
    for (const Mesh& mesh : meshes)
        if (!mesh.HasDiffuseTexture()) return false;
    return !meshes.empty();
}

size_t Model::VertexCount() const
{
    size_t n = 0;
    for (const Mesh& mesh : meshes) n += mesh.vertices.size();
    return n;
}

void Model::ProcessNode(aiNode* node, const aiScene* scene)
{
    for (unsigned int i = 0; i < node->mNumMeshes; ++i)
    {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        if (mesh->mNumVertices == 0) continue;
        meshes.push_back(ProcessMesh(mesh, scene));
    }
    for (unsigned int i = 0; i < node->mNumChildren; ++i)
        ProcessNode(node->mChildren[i], scene);
}

Mesh Model::ProcessMesh(aiMesh* mesh, const aiScene* scene)
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<MeshTexture> textures;
    glm::vec3 baseColor(1.0f);

    vertices.reserve(mesh->mNumVertices);
    for (unsigned int i = 0; i < mesh->mNumVertices; ++i)
    {
        Vertex v;
        v.Position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
        if (mesh->HasNormals())
            v.Normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
        if (mesh->mTextureCoords[0])
            v.TexCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
        vertices.push_back(v);
    }

    indices.reserve(static_cast<size_t>(mesh->mNumFaces) * 3);
    for (unsigned int i = 0; i < mesh->mNumFaces; ++i)
    {
        const aiFace& face = mesh->mFaces[i];
        if (face.mNumIndices != 3) continue;  // safety: triangles only
        indices.push_back(face.mIndices[0]);
        indices.push_back(face.mIndices[1]);
        indices.push_back(face.mIndices[2]);
    }

    if (scene->mMaterials && mesh->mMaterialIndex < scene->mNumMaterials)
    {
        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

        std::vector<MeshTexture> diffuse = LoadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse", scene);
        if (diffuse.empty())  // glTF / PBR models store the colour map as BASE_COLOR
            diffuse = LoadMaterialTextures(material, aiTextureType_BASE_COLOR, "texture_diffuse", scene);
        textures.insert(textures.end(), diffuse.begin(), diffuse.end());

        std::vector<MeshTexture> specular = LoadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular", scene);
        textures.insert(textures.end(), specular.begin(), specular.end());

        aiColor4D c;
        if (aiGetMaterialColor(material, AI_MATKEY_BASE_COLOR, &c) == AI_SUCCESS ||
            aiGetMaterialColor(material, AI_MATKEY_COLOR_DIFFUSE, &c) == AI_SUCCESS)
            baseColor = glm::vec3(c.r, c.g, c.b);
    }

    Mesh result(std::move(vertices), std::move(indices), std::move(textures), baseColor);
    result.name = mesh->mName.C_Str();
    return result;
}

std::vector<MeshTexture> Model::LoadMaterialTextures(aiMaterial* material, int textureType,
                                                     const std::string& typeName, const aiScene* scene)
{
    std::vector<MeshTexture> result;
    const aiTextureType type = static_cast<aiTextureType>(textureType);
    for (unsigned int i = 0; i < material->GetTextureCount(type); ++i)
    {
        aiString str;
        if (material->GetTexture(type, i, &str) != AI_SUCCESS) continue;
        const std::string key = str.C_Str();

        bool cached = false;
        for (const MeshTexture& t : m_texturesLoaded)
        {
            if (t.path == key)
            {
                MeshTexture copy = t;
                copy.type = typeName;
                result.push_back(copy);
                cached = true;
                break;
            }
        }
        if (cached) continue;

        const unsigned int id = LoadTexture(key, scene);
        if (!id) continue;
        MeshTexture tex;
        tex.id = id;
        tex.type = typeName;
        tex.path = key;
        result.push_back(tex);
        m_texturesLoaded.push_back(tex);
    }
    return result;
}

unsigned int Model::LoadTexture(const std::string& texturePath, const aiScene* scene) const
{
    // 1) Embedded in the file (.glb / some .fbx): "*0", "*1" or a matching name.
    if (const aiTexture* emb = scene->GetEmbeddedTexture(texturePath.c_str()))
    {
        if (emb->mHeight == 0)  // compressed PNG/JPG bytes, mWidth = byte count
            return Texture::LoadFromMemory(reinterpret_cast<const unsigned char*>(emb->pcData),
                                           static_cast<int>(emb->mWidth));

        std::vector<unsigned char> rgba(static_cast<size_t>(emb->mWidth) * emb->mHeight * 4);
        for (size_t i = 0; i < static_cast<size_t>(emb->mWidth) * emb->mHeight; ++i)
        {
            const aiTexel& t = emb->pcData[i];
            rgba[i * 4 + 0] = t.r;
            rgba[i * 4 + 1] = t.g;
            rgba[i * 4 + 2] = t.b;
            rgba[i * 4 + 3] = t.a;
        }
        return Texture::CreateFromPixels(rgba.data(), static_cast<int>(emb->mWidth), static_cast<int>(emb->mHeight));
    }

    // 2) A file on disk. Artists often export absolute paths from their own PC,
    //    so also try just the file name next to the model / in a textures folder.
    std::string p = texturePath;
    std::replace(p.begin(), p.end(), '\\', '/');
    const std::string fileName = p.substr(p.find_last_of('/') + 1);  // npos + 1 == 0

    const std::string candidates[] = {
        directory + "/" + p,
        p,
        directory + "/" + fileName,
        directory + "/textures/" + fileName,
        directory + "/Textures/" + fileName,
        directory + "/../textures/" + fileName,
    };
    for (const std::string& c : candidates)
    {
        std::error_code ec;
        if (std::filesystem::is_regular_file(std::filesystem::path(c), ec))
            return Texture::LoadFromFile(c);
    }
    std::cerr << "[Model] texture not found: \"" << texturePath << "\" (model folder: " << directory << ")\n";
    return 0;
}

void Model::ComputeBounds()
{
    bool first = true;
    for (const Mesh& mesh : meshes)
        for (const Vertex& v : mesh.vertices)
        {
            if (first) { m_min = m_max = v.Position; first = false; }
            m_min = glm::min(m_min, v.Position);
            m_max = glm::max(m_max, v.Position);
        }
    if (first) m_min = m_max = glm::vec3(0.0f);
}
