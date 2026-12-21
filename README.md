## OpenGl RayTracer

- a project to learn newer OpenGl functions like DSA (direct state access)
- Learning new ways to manage RAII
- **Right now i am focused on updating from old Opengl 3.3 to OpenGl 4.5**

## todo:
- `Done` Remove Two-Phase initialization
- `Done` switch to using **Uniqe Pointer** or **Optional** 
- `Done` 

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

#### more complications:
* i need to call a [FBO](src/graphics/objects/framebuffer/FBO.h) function inside the [Window](src/graphics/window/Window.h) function `framebuffer_size_callback` now this is an issue i can solve by using `std::function`
``` cpp
// window.h — no FBO include no FBO decl
void onFramebufferResize(std::function<void(int,int)> callback);
// main.cpp 
window.onFramebufferResize([&](int w, int h){ fbo.resize(w, h); });
```


> [!IMPORTANT]
> This repo contains no AI-generated code, and it never will. AI tools may only be used for code review and learning.
> #### Exception:
> * [generated_shaders.h](src/graphics/rendering/shader/generated_shaders.h)
> * Hard Debugging.as
