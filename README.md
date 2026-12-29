## OpenGl RayTracer

> [!IMPORTANT]
> This repo contains no  AI-generated code, and it never will. AI tools may only be used for code review and learning.
> #### Exception:
> * [generated_shaders.h](src/graphics/rendering/shader/generated_shaders.h)
> * Hard Debugging (nothing so far)


## Current Progress
- learning rendering server. No code yet.

## Scene Graph (current state)
- nodes implemented: `Node` -> `Node3D` -> `Camera3D`, `MeshInstance`, `Viewport`
- `Node` owns children as `std::vector<std::unique_ptr<Node>>`, holds weak/raw parent pointer `std::weak_ptr`
- `addChild<T>` -> ahm pretty self explanatory right (t = type of the node)
-  Recursive `update` loop works. `kill` is private only `queue_free` is safe inside `update`.
- Testing in [main.cpp](src/core/main.cpp) if interested how it works. 
- **IMPORTANT**: decision -> store it as pointer so every same mesh resource shares the mesh or copy it so it really owns it ?

## Renderer
- `Camera3D` + `Viewport` produce the MVP matrices. (Model * view * Projection = MVP) 
- Current draw path: per object upload model, then GL draw with its vertices/indices
- **Next:** move GL state out of the scene tree into a RenderingServer -> nodes hold an `RID`, the server does the rendering trough OpwnGl. Singleton Needed here but not sure hot to do it yet

## Next
- ### New structure to store game objects:
   * I will be using the same structure as Godot or unreal or Unity.
   * How it will look like: 
     * each Object will have vector of unique_ptr (so noone else can own the object that also ensures when the object gets deleted so the children do) and one  normal or weak pointer to the parent
     * every object will inherit for some pre-written Nodes: Node -> Node3D -> Camera3D 
                                                             |   -> Node2D 
     * object can be "observed" by an simple pointer called observer that doesnt own the object it can just reach.It can change it, get  values, run function but ist the owner.   
- Learning new ways to manage RAII


## todo:
- `Done` queueKill replaced Kill. Now its only private also why the fuck is queue written like that why cant it be just "que" ?
- `Done` 98% almost every old OpenGl call has been updated
- `Done` Remove Two-Phase initialization
- `Done` switch to using  **Optional** 
- `Done` FBO texture resize function is now passed inside the window resize callback 
- `Done` Write the texture resize function => its immutable storage so it needs to be deleted first and aster that new texture created  with correct size
- `Done` instead of 4 overloaded functions to send data inside [shader.cpp](src/graphics/rendering/shader/shader.cpp) i created one function with a template and static compile-time type chek 
- In any GLFW callback or library that passes through C canot unwind `throw std::runtimer_error` I need to somehow go around it  


## - to learn:
 * std::ranges::find in ``<algorithms>``
 * `Done` (almost) 
```
std::weak_ptr<>
std::shared_ptr<>
std::unique_ptr<> -- std::make_unique
```
 * `Done` std::string_view
 * struct Extent{uint32_t width, height;}
 * std::expected
 * std explicit
 * std::bit_cast
 * `if (consteval){...}`
 * concept - constrains on templates ``std::derived_from<Node>`` 
 * contracts


### Stack (inline):
```cpp 
std::optional<Renderer> renderer        
renderer.emplace();    // object created 
```

### Heap
```cpp
std::unique_ptr<Renderer> renderer
std::make_unique<Renderer>()       //memroy alocated, safe to use
```

## more complications:
* function resize texture inside [FBO](src/graphics/objects/framebuffer/FBO.h) class needs to be called by the [Window](src/graphics/window/Window.h) function `framebuffer_size_callback` now this is an issue i can solve by using `std::function`
``` cpp
// window.h — no FBO include no FBO decl
void onFramebufferResize(std::function<void(int,int)> callback);
// main.cpp 
window.onFramebufferResize([&](int w, int h){ fbo.resize(w, h); });
```
* Function `framebuffer_size_callback` is a static function that  is called by GLFW (a C library that only accepts functions as pointer) witch means it has no idea about the `Window`. **Solution:** by using `glfwSetWindowUserPointer`  and passing in the current window context and `this` the callback function can retrieve it by using `glfwGetWindowUserPointer` 
``` cpp
//after window context was created and applied 
glfwSetWindowUserPointer(window, this);

//using the resize function inside the callback 
auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window)); 
if (self &&  self->resizeFBO_texture) {
    self->resizeFBO_texture(width, height); 

}
```
* when FBO  is createdthe texture size is set to 1,1 (0,0 would throw high severity warning) bc the FBO doesnt know the correct size at the start. so instead of passing the window size at the start tough renderer->FBO->Texture witch is pointless i utilize the already made function `framebuffer_size_callback`. After the [Renderer.cpp](src/graphics/rendering/renderer/Renderer.cpp) was emplaced (created [std::optional] ) the code calls `Window.notifyResize`. Mentioned Function gets the current size and calls the framebuffer callback:
``` cpp
void Window::notifyResize() const {
    int w,h;
    glfwGetWindowSize(window, &w, &h);
    framebuffer_size_callback(window, w, h);
}
```
