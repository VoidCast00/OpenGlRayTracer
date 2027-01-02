//
// Created by plutonium on 1. 1. 2027.
//

#ifndef OPENGLRAYTRACER_VISUALINSTANCE3D_H
#define OPENGLRAYTRACER_VISUALINSTANCE3D_H


#include "graphics/rendering/server/RenderingServer.h"
#include "Node/3d/node_3d.h"

class VisualInstance3D: public Node3D
{

public:
    glm::mat4 model{1.0f};

    static void setRenderingServer(RenderingServer* _server)
    {
        if (_server == nullptr)
        {return;} // @todo contract_assert
        renderingServer = _server;
    }

    void uploadModel()
    {
        renderingServer->instanceSetTransform(rid, glm::translate(model, position));
    }
protected:
    VisualInstance3D(const std::string& _name):
        Node3D(_name)
    {
        rid = renderingServer->instanceGenerateRID();
    }
    ~VisualInstance3D() override  // not final other nodes can add their own dectors
    {
        renderingServer->instanceDeleteRID(rid);

    }

    void handleMeshCreation(std::span<const Vertex> vertices, std::span<const GLuint> indicies)
    {
        mesh_rid = renderingServer->meshCreate(vertices, indicies);
        renderingServer->instanceSetMesh(rid, mesh_rid);
    }


private:
    RID rid{};
    RID mesh_rid{};
    static inline RenderingServer* renderingServer;
};


#endif //OPENGLRAYTRACER_VISUALINSTANCE3D_H
