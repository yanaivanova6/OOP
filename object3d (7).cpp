#include <iostream>
#include <fstream>
#include "object3d.hpp"
#include <cmath>

void Object3d::readFromStream(std::istream &input){
    std::string line;
    int vertexCount = 0, faceCount = 0;

    while (std::getline(input, line)) {
        if (line.find("element vertex") == 0) {
            
            int i = 15; 
            while (i < line.size() && line[i] == ' ') i++; 
            while (i < line.size() && line[i] >= '0' && line[i] <= '9') {
                vertexCount = vertexCount * 10 + (line[i] - '0');
                i++;
            }
        }
        else if (line.find("element face") == 0) {
            int i = 13; 
            while (i < line.size() && line[i] == ' ') i++; 
            while (i < line.size() && line[i] >= '0' && line[i] <= '9') {
                faceCount = faceCount * 10 + (line[i] - '0');
                i++;
            }
        }
        else if (line == "end_header") {
            break;
        }
    }

    for (int i = 0; i < vertexCount; i++){
        float x, y, z;
        input >> x >> y >> z;
        Vertex v;
        v.x = x;
        v.y = y;
        v.z = z;
        vertices.push_back(v);
    }

    for (int i = 0; i < faceCount; i++)
    {
        int count;
        input >> count;
        Face f;
        for (int j = 0; j < count; j++)
        {
            int index;
            input >> index;
            f.indices.push_back(index);
        }
        faces.push_back(f);
    }
}
Object3d::Object3d() = default;

Object3d::Object3d(const std::string& filename){
    std::ifstream file(filename);
    if (!file){
        std::cout << "Cannot open this file: " << filename << "\n";
        return;
    }
    readFromStream(file);
}

Object3d::Object3d(std::istream& input){
    readFromStream(input);
}

int Object3d::getVertexCount() const{
    return vertices.size();
}

int Object3d::getFaceCount() const{
    return faces.size();
}

void Object3d::save(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        std::cout << "Cannot write to file: " << filename << "\n";
        return;
    }
    print(file);
}

void Object3d::print(std::ostream& output) const {
    output << "ply\n";
    output << "format ascii 1.0\n";
    output << "element vertex " << vertices.size() << "\n";
    output << "property float x\nproperty float y\nproperty float z\n";
    output << "element face " << faces.size() << "\n";
    output << "property list uchar int vertex_indices\n";
    output << "end_header\n";

    for (std::size_t i = 0; i < vertices.size(); i++){
        const Vertex& v = vertices[i];
        output << v.x << " " << v.y << " " << v.z << "\n";
    }

    for (std::size_t i = 0; i < faces.size(); i++){
        const Face& f = faces[i];
        output << f.indices.size();
        for (std::size_t j = 0; j < f.indices.size(); j++){
            output << " " << f.indices[j];
        }
        output << "\n";
    }
}

void Object3d::flip(){
    for (std::size_t i = 0; i < faces.size(); i++){
        Face &face = faces[i];
        int n = face.indices.size();
        for (int j = 0; j < n / 2; j++){
            int temp = face.indices[j];
            face.indices[j] = face.indices[n - 1 - j];
            face.indices[n - 1 - j] = temp;
        }
    }
}

Object3d Object3d::createCube(float edgeLength) {
    Object3d result;
    float s = edgeLength / 2.0f;

    result.vertices = {
        {-s, -s, -s}, {s, -s, -s}, {s, -s, s}, {-s, -s, s},
        {-s, s, -s},  {s, s, -s},  {s, s, s},  {-s, s, s}
    };

    result.faces = {
        {{0, 1, 2, 3}},
        {{7, 6, 5, 4}},
        {{0, 4, 5, 1}},
        {{1, 5, 6, 2}},
        {{2, 6, 7, 3}},
        {{3, 7, 4, 0}}
    };

    return result;
}

Object3d Object3d::createSphere(float radius) {
    Object3d result;
    const int latDiv = 12;
    const int lonDiv = 24;

    for (int i = 0; i <= latDiv; ++i) {
        float phi = M_PI * i / latDiv;
        float y = radius * cos(phi);
        float r = radius * sin(phi);

        for (int j = 0; j <= lonDiv; ++j) {
            float theta = 2 * M_PI * j / lonDiv;
            float x = r * cos(theta);
            float z = r * sin(theta);
            result.vertices.push_back({x, y, z});
        }
    }

    for (int i = 0; i < latDiv; ++i) {
        for (int j = 0; j < lonDiv; ++j) {
            int a = i * (lonDiv + 1) + j;
            int b = a + lonDiv + 1;
            result.faces.push_back({{a, b, a + 1}});
            result.faces.push_back({{b, b + 1, a + 1}});
        }
    }

    return result;
}

Object3d Object3d::cut(std::function<bool(float, float, float)> predicate) const {
    Object3d result;
    std::vector<int> newIndices(vertices.size(), -1);
    int invalidVertexCount = 0;

    for (size_t i = 0; i < vertices.size(); i++) {
        const Vertex& v = vertices[i];
        if (predicate(v.x, v.y, v.z)) {
            newIndices[i] = i-invalidVertexCount;
            result.vertices.push_back(v);
        }else{
            invalidVertexCount++;
        }
    }

    for (const Face& face : faces) {
        bool isFaceValid = true;
        Face newFace;

        for (int oldIndex : face.indices) {
            if (newIndices[oldIndex] == -1) {
                isFaceValid = false;
                break;
            }
        }
        if (isFaceValid) {
            for (int oldIndex : face.indices) {
                newFace.indices.push_back(newIndices[oldIndex]); 
            }
            result.faces.push_back(newFace);
        }
    }

    return result;
}


int main() {
    Object3d b("./bunny.ply");
    Object3d b_cut = b.cut([](float x, float y, float z) -> bool {
        return y +z < .12;
    });
    b_cut.save("./bunny_cut.ply");

    Object3d cube = Object3d::createCube(2.0f);
    cube.flip();
    cube.save("cube_flipped.ply");

  
    Object3d sphere = Object3d::createSphere(1.0f);
    sphere.save("sphere2.ply");

    std::cout << "Ready files:\n";
    std::cout << " - bunny_cut.ply\n";
    std::cout << " - cube_flipped.ply\n";
    std::cout << " - sphere2.ply\n";

    return 0;
}
