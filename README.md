## OpenGl RayTracer

- a project to learn newer OpenGl functions like DSA (direct state access)
- Learning new ways to manage RAII
- **Right now i am focused on updating from old Opengl 3.3 to OpenGl 4.5**

## todo:
- Remove Two-Phase initialization
- switch to using **Uniqe Pointer** or **Optional**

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

-


> [!IMPORTANT]
> This repo contains no AI-generated code, and it never will. AI tools may only be used for code review and learning.
> #### Exception:
> * [generated_shaders.h](src/graphics/rendering/shader/generated_shaders.h)
> * Hard Debugging.as
