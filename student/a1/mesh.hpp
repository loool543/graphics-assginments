#pragma once
#include "course.hpp"
using namespace course;

//test for git
struct Mesh 
{
    GLuint vao=0,vbo=0,ebo=0;
    GLsizei indexCount=0;
    Mesh()=default;
    Mesh(const Mesh&)=delete; 
    Mesh& operator=(const Mesh&)=delete;
    ~Mesh()
    {
        glDeleteVertexArrays(1,&vao);
        glDeleteBuffers(1,&vbo);
        glDeleteBuffers(1,&ebo);
    }
};

inline std::vector<Vertex> houseVertices()
{
    // TODO A1.1: build wall, roof, door, and window vertices (x,y,r,g,b).
    // Hint: Build CPU positions and colors in std::vector<Vertex>; no OpenGL calls are needed here.
    // In A1, (0, 0) maps to the screen center; x/y are normalized coordinates, not pixels.
    // Build the whole house around local (0, 0), using the center of its outer bounds
    // as the origin: (minX + maxX) / 2 = (minY + maxY) / 2 = 0.
    // A2 rotates/scales about this local origin, then places it at Object::position in TRS mode.
    // Center the whole house, not each roof/wall/door/window separately.
    // The starter roof below is only a drawing check; it is not a centered complete house.
    return {
        //Roof : 0 ~ 2
        {-.55f,.25f,1,.3f,.3f},
        {.55f,.25f,1,.3f,.3f},
        {0,.7f,1,.3f,.3f},

        //wall: 3 ~ 6
        {-0.45f, -0.7f, 0.84f, 0.71f, 0.54},
        {0.45f, -0.7f, 0.84f, 0.71f, 0.54},
        {0.45f, 0.25f, 0.84f, 0.71f, 0.54},
        {-0.45f, 0.25f, 0.84f, 0.71f, 0.54},


		//Door: 7 ~ 10
        {-.15f, -.7f, .53f, .33f, .21f},
        { .15f, -.7f, .53f, .33f, .21f},
        { .15f, -.3f, .53f, .33f, .21f},
        {-.15f, -.3f, .53f, .33f, .21f},

        //left window 11 ~ 14
        {-.35f, -.15f, .47f, .78f, .94f},
        {-.15f, -.15f, .47f, .78f, .94f},
        {-.15f,  .10f, .47f, .78f, .94f},
        {-.35f,  .10f, .47f, .78f, .94f},

        // Right Window 15 ~ 18
        {.15f, -.15f, .47f, .78f, .94f},
        {.35f, -.15f, .47f, .78f, .94f},
        {.35f,  .10f, .47f, .78f, .94f},
        {.15f,  .10f, .47f, .78f, .94f},
    };
}
inline std::vector<unsigned> houseIndices()
{
    // TODO A1.2: add triangle indices for all four house parts.
    // Hint: Add vertex indices to std::vector<unsigned>, with three indices per triangle.
    return {
        //roof
        0,1,2,
        
        //wall
        3,4,5,
        3,5,6,

        // Door
        7, 8, 9,
        7, 9, 10,

        // Left Window
        11, 12, 13,
        11, 13, 14,

        // Right Window
        15, 16, 17,
        15, 17, 18
    };
}
inline void createMesh(Mesh& mesh,const std::vector<Vertex>& vertices,const std::vector<unsigned>& indices)
{
    require(mesh.vao==0,"Create each immutable mesh only once");
    if(vertices.empty()||indices.empty())
        return;
    // TODO A1.3: glCreateBuffers + glNamedBufferStorage for VBO/EBO; byte sizes, flags=0.
    // Hint: Use glCreateBuffers(count, names) and glNamedBufferStorage(buffer, byteSize, data, flags). Use size() * sizeof(element type) and data().
    // Create names in mesh.vbo / mesh.ebo and upload the supplied arrays.
    glCreateBuffers(1, &mesh.vbo);
	glNamedBufferStorage(mesh.vbo, vertices.size() * sizeof(Vertex), vertices.data(), 0);

	glCreateBuffers(1, &mesh.ebo);
	glNamedBufferStorage(mesh.ebo, indices.size() * sizeof(unsigned), indices.data(), 0);

    // TODO A1.4: create VAO, attach VBO to binding 0, attach EBO.
    // Hint: Use glCreateVertexArrays, glVertexArrayVertexBuffer(vao, binding, buffer, offset, stride), and glVertexArrayElementBuffer.
    // Binding index 0; offset 0; stride sizeof(Vertex).
	glCreateVertexArrays(1, &mesh.vao);
	glVertexArrayVertexBuffer(mesh.vao, 0, mesh.vbo, 0, sizeof(Vertex));
	glVertexArrayElementBuffer(mesh.vao, mesh.ebo);

    // TODO A1.5: configure position (location 0, 2 floats) and color (location 1, 3 floats).
    // Hint: Use glVertexArrayAttribFormat, glVertexArrayAttribBinding, and glEnableVertexArrayAttrib. Use offsetof(Vertex, x) / offsetof(Vertex, r) for byte offsets.
    // Both attributes use VBO binding index 0. u/v are not enabled yet.
    //position
	glVertexArrayAttribFormat(mesh.vao, 0, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, x));
    glVertexArrayAttribBinding(mesh.vao, 0, 0);
    glEnableVertexArrayAttrib(mesh.vao, 0);
    //color
    glVertexArrayAttribFormat(mesh.vao, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, r));
    glVertexArrayAttribBinding(mesh.vao, 1, 0);
    glEnableVertexArrayAttrib(mesh.vao, 1);

    mesh.indexCount=GLsizei(indices.size());
}
inline void drawMesh(const Mesh& mesh)
{
    if(!mesh.vao)
        return; // Keeps an unfinished starter runnable.
    // TODO A1.6: bind VAO and issue the indexed draw call.
    // Hint: Use glBindVertexArray followed by glDrawElements(mode, count, type, indices), with GL_TRIANGLES, GL_UNSIGNED_INT, and nullptr for the EBO start offset.
    // Count means number of indices, not number of triangles.
	glBindVertexArray(mesh.vao);
	glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, nullptr);
}
