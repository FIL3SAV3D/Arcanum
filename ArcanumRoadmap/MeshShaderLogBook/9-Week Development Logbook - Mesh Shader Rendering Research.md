## Week 1 — Engine Architecture and Project Cleanup

### Work Completed

This week focused on improving the overall architecture of the engine before starting the rendering research itself. I wanted a cleaner separation between the engine framework, editor systems, and standalone game runtime.

The main goal was to make each layer responsible for specific tasks:

- the framework would handle managers and low-level systems
- the editor would interface with engine tools and rendering systems
- the game layer would only contain gameplay logic

A significant amount of time was spent experimenting with architecture patterns similar to dependency injection in order to reduce tight coupling between systems. This involved multiple refactors and a lot of trial and error before finding a structure that felt maintainable.

I also cleaned up the project repository and reorganized the premake build files for each project configuration. The workspace structure became much cleaner and easier to navigate.

Git work during this period included:

- project structure cleanup
- build file removal and regeneration
- git attribute setup
- improved repository organization
### Problems Encountered

Designing a flexible engine structure without overengineering the system was difficult. Some solutions initially created unnecessary complexity, which forced several refactors.

Premake configuration also required experimentation to properly separate projects and build targets.

### Reflection

Although no rendering features were implemented yet, this week established a much stronger foundation for the remainder of the project. The repository and engine structure felt significantly more professional and scalable afterward.

---

## Week 2 — Researching Mesh Shaders and Renderer Direction

### Goals

- Learn how mesh shaders function
- Research OpenGL mesh shader extensions
- Plan renderer integration

### Work Completed

This week focused mostly on research and planning for mesh shader rendering.

I studied:

- `GL_NV_mesh_shader`
- `GL_EXT_mesh_shader`
- GPU-driven rendering concepts
- meshlets
- task shaders
- workgroup-based rendering

I also reviewed examples and documentation to better understand how mesh shaders differ from traditional vertex pipelines.

At the same time, I continued improving renderer abstraction layers and experimenting with more graphics abstraction inside the engine.

Git commits during this stage included:

- more graphics abstraction
- Vulkan backend rework planning
- switching from GLFW to SDL
- initial Vulkan work-in-progress systems

### Problems Encountered

Most learning material focused on Vulkan and DirectX 12 implementations rather than OpenGL, making it difficult to directly apply examples to my renderer.

### Reflection

This week helped establish a clearer understanding of modern rendering workflows, even though the implementation details were still unclear.

---

## Week 3 — Starting Mesh Shader Implementation

### Goals

- Integrate mesh shader support
- Compile mesh shaders
- Begin experimenting with mesh shader pipelines

### Work Completed

This week marked the beginning of the actual mesh shader implementation work.

I began integrating mesh shader stages into the renderer and experimented with:

- mesh shader initialization
- shader compilation
- mesh shader models
- GPU pipeline setup

I also began experimenting with Vulkan shader systems and shader reflection tooling alongside the OpenGL mesh shader work.

Relevant commits included:

- `MeshShaders Init`
- `MeshShader Models WIP`
- `Vulkan WIP & Shader Reflection`
- `Reading reflection data`
- `CumulativeOffset Calculations`

### Problems Encountered

Shader compilation and mesh shader syntax were difficult to debug. Understanding output layouts, primitive emission, and workgroup structures took significant experimentation.

### Reflection

Progress was slower than expected because mesh shaders required a very different rendering mindset compared to traditional graphics pipelines.

---

## Week 4 — Meshlets and Resource Systems

### Goals

- Understand meshlet structures
- Create GPU-side meshlet data
- Improve resource management

### Work Completed

This week focused on understanding meshlets and preparing engine systems to support them.

I experimented with:

- meshlet asset handling
- serialization
- resource management
- shader managers
- data layout calculations

I also spent time restructuring parts of the engine to make rendering systems cleaner and easier to debug.

Relevant commits included:

- `Meshlet Asset Handling WIP`
- `Folder Structure & Serialization`
- `Vulkan Shader Manager`
- `Refactor Structure for Clarity`

### Problems Encountered

Creating efficient meshlet structures required repeatedly redesigning the data layout. Resource management systems also became increasingly complex as rendering systems expanded.

### Reflection

Although visual rendering progress was still limited, the underlying engine systems became significantly more capable and organized.

---

## Week 5 — Rendering Attempts and Refactoring

### Goals

- Render geometry from meshlets
- Dispatch mesh shader workgroups
- Continue renderer restructuring

### Work Completed

This week focused on attempting to render geometry through the mesh shader pipeline.

I experimented with:

- meshlet rendering
- primitive output
- GPU buffer layouts
- workgroup dispatch behavior

At the same time, a large amount of effort went into refactoring the renderer and restoring rendering functionality after architectural changes.

Relevant commits included:

- `Mesh Shaders WIP`
- `More Refactoring & Rendering Back Online`
- `ECS Driven Camera System & Optimizing Build Linking`

### Problems Encountered

Most rendering attempts either failed completely or produced corrupted output. OpenGL debugging support for mesh shaders was also fairly limited.

Frequent renderer refactors occasionally broke working systems, which slowed progress further.

### Reflection

This week involved more debugging and restructuring than visible progress, but the renderer architecture became much cleaner afterward.

---

## Week 6 — Successfully Rendering a Meshlet

### Goals

- Render a working meshlet
- Validate the mesh shader pipeline

### Work Completed

This week I successfully rendered a single meshlet for the first time.

The renderer could:

- upload meshlet data
- process geometry through mesh shaders
- emit triangles correctly to the rasterizer

This was the first fully working visual result of the project.

I also continued improving editor systems and engine architecture while stabilizing the rendering backend.

Relevant commits included:

- `Editor Mode & UI Rendering`
- `Architectural Testing`
- `Resource Management, Components & Resources`

### Problems Encountered

The implementation still only supported rendering a single meshlet reliably. Scaling the system further would have required more time for optimization and debugging.

### Reflection

Successfully rendering a meshlet confirmed that the mesh shader pipeline itself was functioning correctly and represented a major milestone in the project.

---

## Week 7 — Transitioning Toward Vulkan Backend Development

### Goals

- Begin rebuilding the rendering backend in Vulkan
- Create a more scalable rendering foundation

### Work Completed

At this point I shifted focus away from the OpenGL implementation and started rebuilding the renderer backend using Vulkan.

This decision was made because:

- Vulkan is more suited for modern rendering techniques
- mesh shaders are more commonly implemented in Vulkan
- the renderer architecture would scale better long-term

Work during this period included:

- logical device setup
- physical device selection
- validation layer handling
- renderer abstraction improvements

Relevant commits included:

- `Following New VK Guide`
- `Extensions & Validation Layers`
- `Vulkan Selection of Physical Device`

### Problems Encountered

Vulkan setup was significantly more complicated than OpenGL. Rebuilding low-level rendering systems consumed a large amount of development time.

### Reflection

Although the transition slowed mesh shader progress, the Vulkan backend provided a much stronger long-term rendering foundation.

---

## Week 8 — Vulkan Backend Reconstruction

### Goals

- Continue Vulkan backend implementation
- Restore rendering functionality
- Improve renderer architecture

### Work Completed

This week focused almost entirely on Vulkan backend development.

I rebuilt:

- device systems
- command handling
- synchronization systems
- rendering abstractions
- editor rendering support

I also continued improving ECS systems and resource handling inside the engine.

Relevant commits included:

- `Removal of GLFW`
- `Reviving Network Code`
- `Resource Management, Components & Resources`

### Problems Encountered

A significant amount of time was spent rebuilding systems that already existed in the OpenGL renderer, leaving little time for Vulkan mesh shader integration.

### Reflection

Although mesh shader progress temporarily stalled, the engine itself became far cleaner and more maintainable.

---

## Week 9 — Final Vulkan Work and Project Evaluation

### Goals

- Continue Vulkan backend work
- Evaluate overall project progress
- Prepare final documentation

### Work Completed

During the final week I continued working on the Vulkan backend and logical device setup.

The renderer now had:

- Vulkan initialization
- physical device selection
- validation layer support
- rendering infrastructure prepared for future expansion

However, due to time limitations, I was not able to implement meshlet rendering inside the Vulkan renderer before the end of the project.

The final state of the project included:

- a partially working OpenGL mesh shader implementation
- successful rendering of a single meshlet
- a rebuilt Vulkan renderer backend prepared for future mesh shader integration
- significantly improved engine architecture and modularity

The final commits included:

- `Start of Logical Device`
- `New-VK-Backend`

### Problems Encountered

The largest challenge throughout the project was balancing:

- engine architecture work
- renderer refactoring
- mesh shader research
- Vulkan backend reconstruction

Switching rendering APIs midway through development also greatly increased the workload.

### Reflection

Even though the original goal of implementing Vulkan meshlet rendering was not completed, the project provided valuable experience in:

- mesh shaders
- GPU-driven rendering
- meshlet systems
- Vulkan renderer architecture
- engine modularization
- rendering abstraction design

The project also demonstrated how complex modern rendering systems are and how important long-term engine architecture is when implementing advanced graphics features.