//
// Created by plutonium on 29. 12. 2026.
//

#ifndef OPENGLRAYTRACER_MESHRESOURCE_H
#define OPENGLRAYTRACER_MESHRESOURCE_H


#include <vector>

#include "glad/glad.h"
#include "glm/glm.hpp"
#include "util/vertex.h"


class MeshResource
{
public:
    MeshResource();
    std::vector<Vertex> vertices{};
    std::vector<GLuint> indices{};

private:
};

#endif //OPENGLRAYTRACER_MESHRESOURCE_H
