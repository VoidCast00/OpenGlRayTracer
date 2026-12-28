//
// Created by plutonium on 26. 12. 2026.
//

#ifndef OPENGLRAYTRACER_NODE_H
#define OPENGLRAYTRACER_NODE_H
#include <memory>
#include <span>
#include <vector>
#include <string>
class Node
{
public:
    explicit Node(std::string _name) ;
    virtual ~Node();

    template<std::derived_from<Node> T>
    T& addChild(std::unique_ptr<T> child)  {
        if ( !child) {
            throw std::runtime_error("you forgot the child behind ");
        }
        if (child.get() == this) {
            throw std::runtime_error("cant assign parent and child at the same time");
        }
        T& ref = *child; // save so it can still use it later on
        children.push_back(std::move(child)); // child is now null
        ref.setParent(this);
        return ref; //non owning access.That means it just an observant
    }

    template<std::derived_from<Node> T>
    [[nodiscard]]T* findChildAsType(const std::string_view _name) {
        return  dynamic_cast<T*>(findChild(_name)); // if it cant be cast-ed or wasnt found nullptr
    }


    [[nodiscard]]Node* findChild(std::string_view name);



    void queueKill() noexcept;
    void kill();

    [[nodiscard]] bool is_dying() const noexcept;
    [[nodiscard]] std::string_view getName() const { return static_cast<std::string_view>(name);}
    [[nodiscard]] std::span<const std::unique_ptr<Node>> getChildren() const {return children;}


private:
    bool dying = false;
    std::string name{};
    Node* parent = nullptr;
    void setParent(Node* node) noexcept;

    std::vector<std::unique_ptr<Node>> children{};
};


#endif //OPENGLRAYTRACER_NODE_H
