#include "ModelLoader.hpp"

#include <charconv>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace DX12
{
    namespace
    {
        struct OBJFaceVertex
        {
            size_t position = 0;
            size_t normal = 0;
            bool hasNormal = false;
        };

        bool parseOBJIndex(const std::string& value, size_t count, size_t& index)
        {
            int parsedIndex = 0;
            const auto result = std::from_chars(value.data(), value.data() + value.size(), parsedIndex);
            if (result.ec != std::errc{} || result.ptr != value.data() + value.size() || parsedIndex == 0)
            {
                return false;
            }

            if (parsedIndex > 0)
            {
                index = static_cast<size_t>(parsedIndex - 1);
            }
            else
            {
                const auto offset = static_cast<size_t>(-static_cast<int64_t>(parsedIndex));
                if (offset > count)
                {
                    return false;
                }
                index = count - offset;
            }

            return index < count;
        }

        bool parseOBJFaceVertex(const std::string& token,
                                size_t positionCount,
                                size_t normalCount,
                                OBJFaceVertex& vertex)
        {
            const size_t firstSlash = token.find('/');
            const std::string position = token.substr(0, firstSlash);
            if (!parseOBJIndex(position, positionCount, vertex.position))
            {
                return false;
            }

            if (firstSlash == std::string::npos)
            {
                return true;
            }

            const size_t secondSlash = token.find('/', firstSlash + 1);
            if (secondSlash == std::string::npos || secondSlash + 1 == token.size())
            {
                return true;
            }

            const std::string normal = token.substr(secondSlash + 1);
            if (!parseOBJIndex(normal, normalCount, vertex.normal))
            {
                return false;
            }
            vertex.hasNormal = true;
            return true;
        }
    }

    DirectX::XMFLOAT3 normalize(const DirectX::XMFLOAT3& v) {
        const float len = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        if (len == 0.0f) return DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f);
        return DirectX::XMFLOAT3(v.x / len, v.y / len, v.z / len);
    }

    MeshData ModelLoader::createPyramid()
    {
        MeshData data;
        data.name = "Pyramid";

        data.vertices = {
            { DirectX::XMFLOAT3(0.0f, -0.5f, 0.7f),
              DirectX::XMFLOAT4(1.0f, 0.3f, 0.3f, 1.0f),
              DirectX::XMFLOAT3(0.0f, -1.0f, 0.0f) },

            { DirectX::XMFLOAT3(-0.6f, -0.5f, -0.4f),
              DirectX::XMFLOAT4(0.3f, 1.0f, 0.3f, 1.0f),
              DirectX::XMFLOAT3(0.0f, -1.0f, 0.0f) },

            { DirectX::XMFLOAT3(0.6f, -0.5f, -0.4f),
              DirectX::XMFLOAT4(0.3f, 0.3f, 1.0f, 1.0f),
              DirectX::XMFLOAT3(0.0f, -1.0f, 0.0f) },

            { DirectX::XMFLOAT3(0.0f, 0.7f, 0.0f),
              DirectX::XMFLOAT4(1.0f, 0.8f, 0.2f, 1.0f),
              DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f) }
        };

        data.indices = {
            0, 2, 1,
            0, 1, 3,
            1, 2, 3,
            2, 0, 3
        };

        return data;
    }

    MeshData ModelLoader::createCube(const float size) {
        MeshData data;
        data.name = "Cube";

        float half = size * 0.5f;

        const std::vector<DirectX::XMFLOAT3> positions = {
            {-half, -half, -half},
            {-half, -half,  half},
            { half, -half,  half},
            { half, -half, -half},
            {-half,  half, -half},
            {-half,  half,  half},
            { half,  half,  half},
            { half,  half, -half}
        };

        const std::vector<DirectX::XMFLOAT4> colors = {
            {1.0f, 0.0f, 0.0f, 1.0f},
            {0.0f, 1.0f, 0.0f, 1.0f},
            {0.0f, 0.0f, 1.0f, 1.0f},
            {1.0f, 1.0f, 0.0f, 1.0f},
            {1.0f, 0.0f, 1.0f, 1.0f},
            {0.0f, 1.0f, 1.0f, 1.0f}
        };

        const uint32_t indices[] = {
            1, 2, 6, 1, 6, 5,
            0, 4, 7, 0, 7, 3,
            0, 1, 5, 0, 5, 4,
            3, 7, 6, 3, 6, 2,
            4, 5, 6, 4, 6, 7,
            0, 3, 2, 0, 2, 1
        };

        for (int i = 0; i < 36; i++) {
            uint32_t idx = indices[i];
            int faceIndex = i / 6;

            Vertex vert;
            vert.position = positions[idx];
            vert.color = colors[faceIndex];
            vert.normal = DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f);

            data.vertices.push_back(vert);
            data.indices.push_back(i);
        }

        calculateNormals(data);
        return data;
    }

    MeshData ModelLoader::createSphere(const float radius, const int segments) {
        MeshData data;
        data.name = "Sphere";

        for (int i = 0; i <= segments; i++) {
            const float phi = DirectX::XM_PI * static_cast<float>(i) / static_cast<float>(segments);
            const float y = radius * cosf(phi);
            const float sinPhi = sinf(phi);

            for (int j = 0; j <= segments; j++) {
                const float theta = 2.0f * DirectX::XM_PI * static_cast<float>(j) / static_cast<float>(segments);
                const float x = radius * sinPhi * cosf(theta);
                const float z = radius * sinPhi * sinf(theta);

                Vertex vert;
                vert.position = DirectX::XMFLOAT3(x, y, z);

                vert.color = DirectX::XMFLOAT4(
                    (x / radius + 1.0f) * 0.5f,
                    (y / radius + 1.0f) * 0.5f,
                    (z / radius + 1.0f) * 0.5f,
                    1.0f
                );

                vert.normal = DirectX::XMFLOAT3(x, y, z);
                vert.normal = normalize(vert.normal);

                data.vertices.push_back(vert);
            }
        }

        for (int i = 0; i < segments; i++) {
            for (int j = 0; j < segments; j++) {
                int idx = i * (segments + 1) + j;

                data.indices.push_back(idx);
                data.indices.push_back(idx + 1);
                data.indices.push_back(idx + segments + 1);

                data.indices.push_back(idx + 1);
                data.indices.push_back(idx + segments + 2);
                data.indices.push_back(idx + segments + 1);
            }
        }

        return data;
    }

    MeshData ModelLoader::createPlane(const float width, const float depth) {
        MeshData data;
        data.name = "Plane";

        const float halfW = width * 0.5f;
        const float halfD = depth * 0.5f;

        data.vertices = {
            { DirectX::XMFLOAT3(-halfW, 0.0f, -halfD), DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f), DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f) },
            { DirectX::XMFLOAT3( halfW, 0.0f, -halfD), DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f), DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f) },
            { DirectX::XMFLOAT3( halfW, 0.0f,  halfD), DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f), DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f) },
            { DirectX::XMFLOAT3(-halfW, 0.0f,  halfD), DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f), DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f) }
        };

        data.indices = {
            0, 1, 2,
            0, 2, 3
        };

        return data;
    }

    void ModelLoader::calculateNormals(MeshData& meshData)
    {
        for (auto& vert : meshData.vertices)
        {
            vert.normal = DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f);
        }

        for (size_t i = 0; i < meshData.indices.size(); i += 3) {
            Vertex& v1 = meshData.vertices[meshData.indices[i]];
            Vertex& v2 = meshData.vertices[meshData.indices[i + 1]];
            Vertex& v3 = meshData.vertices[meshData.indices[i + 2]];

            const DirectX::XMFLOAT3 normal = calculateFaceNormal(v1, v2, v3);

            v1.normal = normalize(DirectX::XMFLOAT3(
                v1.normal.x + normal.x,
                v1.normal.y + normal.y,
                v1.normal.z + normal.z
            ));

            v2.normal = normalize(DirectX::XMFLOAT3(
                v2.normal.x + normal.x,
                v2.normal.y + normal.y,
                v2.normal.z + normal.z
            ));

            v3.normal = normalize(DirectX::XMFLOAT3(
                v3.normal.x + normal.x,
                v3.normal.y + normal.y,
                v3.normal.z + normal.z
            ));
        }

        for (auto& vert : meshData.vertices) {
            vert.normal = normalize(vert.normal);
        }
    }

    DirectX::XMFLOAT3 ModelLoader::calculateFaceNormal(const Vertex& v1, const Vertex& v2, const Vertex& v3) {
        DirectX::XMFLOAT3 u, w;

        u.x = v2.position.x - v1.position.x;
        u.y = v2.position.y - v1.position.y;
        u.z = v2.position.z - v1.position.z;

        w.x = v3.position.x - v1.position.x;
        w.y = v3.position.y - v1.position.y;
        w.z = v3.position.z - v1.position.z;

        DirectX::XMFLOAT3 normal;
        normal.x = u.y * w.z - u.z * w.y;
        normal.y = u.z * w.x - u.x * w.z;
        normal.z = u.x * w.y - u.y * w.x;

        return normalize(normal);
    }

    MeshData ModelLoader::loadFromOBJ(const std::string& filename) {
        MeshData data;
        std::ifstream file(filename);
        if (!file)
        {
            std::cerr << "[ERROR] Failed to open OBJ file: " << filename << std::endl;
            return data;
        }

        data.name = std::filesystem::path(filename).stem().string();

        std::vector<DirectX::XMFLOAT3> positions;
        std::vector<DirectX::XMFLOAT3> normals;
        std::string line;
        size_t lineNumber = 0;
        while (std::getline(file, line))
        {
            ++lineNumber;
            std::istringstream lineStream(line);
            std::string record;
            lineStream >> record;

            if (record.empty() || record[0] == '#')
            {
                continue;
            }

            if (record == "v")
            {
                DirectX::XMFLOAT3 position;
                if (!(lineStream >> position.x >> position.y >> position.z))
                {
                    std::cerr << "[ERROR] Invalid vertex at " << filename << ':' << lineNumber << std::endl;
                    return MeshData{};
                }
                positions.push_back(position);
            }
            else if (record == "vn")
            {
                DirectX::XMFLOAT3 normal;
                if (!(lineStream >> normal.x >> normal.y >> normal.z))
                {
                    std::cerr << "[ERROR] Invalid normal at " << filename << ':' << lineNumber << std::endl;
                    return MeshData{};
                }
                normals.push_back(normalize(normal));
            }
            else if (record == "f")
            {
                std::vector<OBJFaceVertex> face;
                std::string token;
                while (lineStream >> token)
                {
                    if (token[0] == '#')
                    {
                        break;
                    }

                    OBJFaceVertex vertex;
                    if (!parseOBJFaceVertex(token, positions.size(), normals.size(), vertex))
                    {
                        std::cerr << "[ERROR] Invalid face index at " << filename << ':' << lineNumber << std::endl;
                        return MeshData{};
                    }
                    face.push_back(vertex);
                }

                if (face.size() < 3)
                {
                    std::cerr << "[ERROR] Face has fewer than three vertices at " << filename << ':' << lineNumber
                              << std::endl;
                    return MeshData{};
                }

                for (size_t i = 1; i + 1 < face.size(); ++i)
                {
                    const OBJFaceVertex triangle[] = { face[0], face[i], face[i + 1] };
                    Vertex vertices[3];
                    for (size_t corner = 0; corner < 3; ++corner)
                    {
                        vertices[corner].position = positions[triangle[corner].position];
                        vertices[corner].color = DirectX::XMFLOAT4(0.85f, 0.85f, 0.9f, 1.0f);
                        vertices[corner].normal = DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f);
                    }

                    const DirectX::XMFLOAT3 faceNormal =
                        calculateFaceNormal(vertices[0], vertices[1], vertices[2]);
                    for (size_t corner = 0; corner < 3; ++corner)
                    {
                        vertices[corner].normal = triangle[corner].hasNormal
                            ? normals[triangle[corner].normal]
                            : faceNormal;
                        data.indices.push_back(static_cast<uint32_t>(data.vertices.size()));
                        data.vertices.push_back(vertices[corner]);
                    }
                }
            }
        }

        if (data.isEmpty())
        {
            std::cerr << "[ERROR] OBJ file contains no faces: " << filename << std::endl;
            return MeshData{};
        }

        return data;
    }
}