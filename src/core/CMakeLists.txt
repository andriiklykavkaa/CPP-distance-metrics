
add_library(Core STATIC
    Shader.h
    Shader.cpp
    GraphicsContext.h
    VertexArray.h
    VertexBuffer.h
    IndexBuffer.h
)

target_link_libraries(Core PUBLIC
        glm::glm
        glad::glad
)

target_include_directories(Core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)