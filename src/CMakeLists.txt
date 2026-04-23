add_executable(Sandbox
        main.cpp
) 

target_compile_features(Sandbox PRIVATE cxx_std_20)


add_subdirectory(core)
target_link_libraries(Sandbox PRIVATE 
    Core
    glfw
    OpenGL::GL
)

copy_assets(Sandbox)