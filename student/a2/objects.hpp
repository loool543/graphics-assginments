#pragma once

#include "mesh.hpp"
#include <algorithm>


// CPU scene data. Mesh is shared; each Object owns only its transform state.
struct Object
{
    const Mesh* mesh = nullptr;
    Vec2 position{};
    float angle = 0; // radians
    Vec2 size{1, 1};
};

inline Mat3 translation(float x, float y)
{
    // TODO A2.1a: homogeneous 2D translation matrix.
    // Hint: Initialize Mat3 with nine entries in braces, written row by row as on paper.
    return {
        1, 0, x,
        0, 1, y,
        0, 0, 1
    };
}

inline Mat3 rotation(float radians)
{
    // TODO A2.1b: counterclockwise 2D rotation matrix.
    // Hint: Use std::cos(radians), std::sin(radians), and a Mat3 initializer. Write entries row by row.
    float c = std::cos(radians);
	float s = std::sin(radians);
    return {
        c, -s, 0,
        s, c, 0,
        0, 0, 1
    };
}

inline Mat3 scaling(float x, float y)
{
    // TODO A2.1c: independent x/y scaling matrix.
    // Hint: Initialize Mat3 with x/y scale factors and the homogeneous coordinate entry. No OpenGL calls are needed here.
    return {
        x, 0, 0,
        0, y, 0,
        0, 0, 1
    };
}

inline Mat3 modelMatrix(const Object& o, bool useSRT = false)
{
    // TODO A2.2: TRS normally, SRT when useSRT is true.
    // Hint: Reuse translation, rotation, scaling, and Mat3::operator*. A * B applies B first.
	const Mat3 T = translation(o.position.x, o.position.y);
	const Mat3 R = rotation(o.angle);
	const Mat3 S = scaling(o.size.x, o.size.y);

    if (useSRT)
        return S * R * T;
    else
		return T * R * S;

    return Mat3::identity();
}

inline std::vector<Object> makeObjects(const Mesh& mesh)
{
    // TODO A2.3: create three objects sharing mesh, with distinct position/angle/size.
    // Hint: Add Object{mesh pointer, position, angle, size} entries to std::vector<Object>. A2 positions are not measured in pixels.
    return {
        {&mesh, {-0.6f, 0.3f}, 0.0f, {0.4f, 0.4f}},
        {&mesh, {0.6f, 0.3f}, 0.3f, {0.3f, 0.3f}},
        {&mesh, {0.0f, -0.5f}, -0.2f, {0.6f, 0.6f}}

    }; // Prior assignment's single house.
}

inline void updateObject(Object& o, const App& app)
{
    // TODO A2.4: WASD translation, Q/E rotation, Z/X scale, R resets position/angle/size to (0,0)/0/(1,1); use app.dt.
    // Hint: Use app.down(GLFW_KEY_...) for held keys, app.pressed(...) for a new key press, and app.dt for frame time in seconds.
    // Only modify o; do not recreate the VBO or modify shared mesh vertices.
    const float moveSpeed = 0.6f;
    const float rotationSpeed = 1.5f;
    const float scaleSpeed = 0.5f;

    //Translation
    if (app.down(GLFW_KEY_W))
		o.position.y += moveSpeed * app.dt;

	if (app.down(GLFW_KEY_S))
		o.position.y -= moveSpeed * app.dt;

	if (app.down(GLFW_KEY_A))
		o.position.x -= moveSpeed * app.dt;

	if (app.down(GLFW_KEY_D))
        o.position.x += moveSpeed * app.dt;
	
    //Rotation
    if (app.down(GLFW_KEY_Q))
        o.angle += rotationSpeed * app.dt;

    if (app.down(GLFW_KEY_E))
        o.angle -= rotationSpeed * app.dt;

    // Scaling
    if (app.down(GLFW_KEY_Z))
    {
        o.size.x -= scaleSpeed * app.dt;
        o.size.y -= scaleSpeed * app.dt;
    }

    if (app.down(GLFW_KEY_X))
    {
        o.size.x += scaleSpeed * app.dt;
        o.size.y += scaleSpeed * app.dt;
    }

    // Keep scale positive
    o.size.x = std::max(o.size.x, 0.1f);
    o.size.y = std::max(o.size.y, 0.1f);

    // Reset
    if (app.pressed(GLFW_KEY_R))
    {
        o.position = { 0.0f, 0.0f };
        o.angle = 0.0f;
        o.size = { 1.0f, 1.0f };
    }

}

inline void drawObject(const Object& o, GLuint program, bool useSRT = false)
{
    if (!o.mesh) return;

    // TODO A2.5: compute model matrix and upload uModel
    // Hint: Use the GLint returned by glGetUniformLocation(program, "uModel") with glProgramUniformMatrix3fv(program, location, count, transpose, data). Access matrix data with m.data().
    // (column-major, transpose GL_FALSE).
    // glProgramUniformMatrix3fv uploads to the named program.
    const Mat3 model = modelMatrix(o, useSRT);

    const GLint location = glGetUniformLocation(program, "uModel");

    glProgramUniformMatrix3fv(program, location, 1, GL_FALSE, model.m.data());

    drawMesh(*o.mesh);
}
