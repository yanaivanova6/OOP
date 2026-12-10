#include <vector>
#include <iostream>
#include <functional>
#include <string>

struct Vertex{
    float x, y, z;
};
struct Face{
    std::vector<int> indices;
};
class Object3d{
    private:
        std::vector<Vertex> vertices;
        std::vector<Face> faces;

        void readFromStream(std::istream &input);

    public:
        Object3d();
        explicit Object3d(const std::string &filename);
        explicit Object3d(std::istream &input);
        
        int getVertexCount() const;
        int getFaceCount() const;    

        void save(const std::string& filename) const;
        void print(std::ostream& output) const;

        Object3d cut(std::function<bool(float, float, float)> predicate) const;
        void flip();

        static Object3d createCube(float edgeLength);
        static Object3d createSphere(float radius);
        static Object3d createBunny();
}; 

