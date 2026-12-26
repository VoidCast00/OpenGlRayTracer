//
// Created by plutonium on 26. 12. 2026.
//

#ifndef OPENGLRAYTRACER_NODE_H
#define OPENGLRAYTRACER_NODE_H
#include <memory>
#include <vector>
#include <string>
class node
{
public:
    explicit node(std::string _name) ;
    virtual ~node();
    

private:
    std::string name{};
    node* parent = nullptr;

    std::vector<std::unique_ptr<node>> children{};
};


#endif //OPENGLRAYTRACER_NODE_H
