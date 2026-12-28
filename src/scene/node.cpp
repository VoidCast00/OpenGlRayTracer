//
// Created by plutonium on 26. 12. 2026.
//

#include "node.h"

#include <iostream>
#include <oneapi/tbb/partitioner.h>


Node::Node(std::string _name):
    name(std::move(_name))
{

}


Node::~Node() =default;




void Node::setParent(Node *node) {
    if (node != nullptr) {
        parent = node;
    }
}


void Node::queueKill() noexcept{
    //outside update loop handles  the actually killing
    dying = true;
}

[[nodiscard]] bool Node::is_dying() const noexcept { return dying; }

[[deprecated("use queueKill for safer killing")]] void Node::kill(){
    // WARNING:  THIS FUNCTION IS UNSAFE in update  loop bc it directly modifies the vector witch means it can crash on it when  iterating over it. use queue_kill instead when  updating
    if (parent == nullptr) {
        throw std::runtime_error("the object has no parent something is very wrong or the object is root");
    }
    // no idea what it returns. jk i know what it returns borrowed_iterator_t<vector<unique_ptr<Node>> &> but HOLY shit aint no way i writing all of that
    //                                          vector            what to find      a  way to access the parameter it is compared against
    const auto iterator = std::ranges::find(parent->children, this, &std::unique_ptr<Node>::get);
    if (iterator == parent->children.end()) {
        throw std::runtime_error("you just created a whole paradox: the child has a parent but the parent doesnt own the child nice work buddy");
    }
    parent->children.erase(iterator); // also runs the deconstructor for me
}

Node *Node::findChild(const std::string_view _name) {

    auto iterator = std::ranges::find(children, _name, &Node::getName);
    if (iterator == children.end()) {
        return nullptr;
    }
    return iterator->get();
}

