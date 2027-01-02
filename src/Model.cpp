#include "Model.h"
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>

namespace {
struct MtlInfo { mm::vec3 color = mm::vec3(0.8f); std::string texture; };

std::string rest(std::istringstream& in) {
    std::string s;
    std::getline(in >> std::ws, s);
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ')) s.pop_back();
    return s;
}
// فهارس OBJ تبدأ من 1 ويمكن أن تكون سالبة
template <class T> T pick(const std::vector<T>& list, const std::string& token) {
    int i = std::atoi(token.c_str());
    if (i < 0) i += static_cast<int>(list.size()) + 1;
    return (i >= 1 && i <= static_cast<int>(list.size())) ? list[i - 1] : T();
}
}

bool Model::load(const std::string& path) {
    std::ifstream file(path);
    if (!file) return false;
    const std::string dir = path.substr(0, path.find_last_of('/') + 1);

    std::vector<mm::vec3> positions, normals;
    std::vector<mm::vec2> uvs;
    std::map<std::string, MtlInfo> materials;
    std::map<std::pair<std::string, std::string>, std::vector<Vertex>> groups;   // (كائن، مادة)
    std::string object;
    std::string current, line;
    low = mm::vec3(1e9f);
    high = mm::vec3(-1e9f);

    while (std::getline(file, line)) {
        std::istringstream in(line);
        std::string key;
        in >> key;
        if (key == "v" || key == "vn") {
            mm::vec3 p;
            in >> p.x >> p.y >> p.z;
            (key == "v" ? positions : normals).push_back(p);
        } else if (key == "vt") {
            mm::vec2 t;
            in >> t.x >> t.y;
            uvs.push_back(t);
        } else if (key == "o") {
            object = rest(in);
        } else if (key == "usemtl") {
            current = rest(in);
        } else if (key == "mtllib") {
            std::ifstream mtl(dir + rest(in));
            std::string name, row;
            while (std::getline(mtl, row)) {
                std::istringstream m(row);
                std::string k;
                m >> k;
                if (k == "newmtl") name = rest(m);
                else if (k == "Kd") m >> materials[name].color.x >> materials[name].color.y >> materials[name].color.z;
                else if (k == "Ke") {              // مادة متوهجة
                    mm::vec3 e;
                    m >> e.x >> e.y >> e.z;
                    const float top = std::max(e.x, std::max(e.y, e.z));
                    if (top > 0.0f) materials[name].color = e * (1.6f / std::max(top, 1.0f));
                }
                else if (k == "map_Kd") materials[name].texture = rest(m);
            }
        } else if (key == "f") {
            std::vector<Vertex> face;
            std::string corner;
            while (in >> corner) {
                std::istringstream c(corner);
                std::string v, t, n;
                std::getline(c, v, '/');
                std::getline(c, t, '/');
                std::getline(c, n, '/');
                face.push_back({ pick(positions, v), pick(normals, n), pick(uvs, t) });
            }
            for (size_t k = 1; k + 1 < face.size(); ++k) {   // تقسيم المضلع إلى مثلثات
                Vertex tri[3] = { face[0], face[k], face[k + 1] };
                mm::vec3 flat = mm::cross(tri[1].position - tri[0].position, tri[2].position - tri[0].position);
                for (Vertex& vx : tri) {
                    if (mm::length(vx.normal) < 0.5f && mm::length(flat) > 0.0f) vx.normal = mm::normalize(flat);
                    const mm::vec3 p = vx.position;
                    low = { std::min(low.x, p.x), std::min(low.y, p.y), std::min(low.z, p.z) };
                    high = { std::max(high.x, p.x), std::max(high.y, p.y), std::max(high.z, p.z) };
                    groups[{ object, current }].push_back(vx);
                }
            }
        }
    }

    std::map<std::string, std::shared_ptr<Texture>> cache;
    for (const auto& g : groups) {
        std::vector<unsigned int> idx(g.second.size());
        for (unsigned int i = 0; i < idx.size(); ++i) idx[i] = i;
        const MtlInfo mat = materials[g.first.second];
        Part part;
        part.color = mat.color;
        part.object = g.first.first;
        if (!mat.texture.empty()) {
            try {
                auto& tex = cache[mat.texture];
                if (!tex) tex = std::make_shared<Texture>(dir + mat.texture);
                part.texture = tex;
                part.color = mm::vec3(1.0f);
            } catch (const std::exception& e) {
                std::cerr << e.what() << "\n";
            }
        }
        part.mesh.reset(new Mesh(g.second, idx));
        m_parts.push_back(std::move(part));
    }
    return loaded();
}

void Model::draw(const Shader& s, const mm::mat4& transform,
                 const std::string& movingName, const mm::mat4& motion) const {
    for (const Part& p : m_parts) {
        if (p.texture) p.texture->bind(0);
        const bool moves = p.object.find(movingName) != std::string::npos;
        drawPart(s, *p.mesh, moves ? transform * motion : transform, p.texture ? TEXTURED : PLAIN, p.color, 16.0f, 0.1f);
    }
}
