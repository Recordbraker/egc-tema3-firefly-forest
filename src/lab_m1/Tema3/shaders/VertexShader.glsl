#version 330

layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec2 v_texture_coord;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;
uniform float Time;

uniform int object_type;

out vec2 texcoord;
out vec3 world_position;
out vec3 world_normal;

void main()
{
    vec3 pos = v_position;

    if (object_type == 1)
    {
        float height = pos.y;
        float taper = mix(1.0, 0.2, height);
        pos.x *= taper;
        pos.z *= taper;
    }

    if (object_type == 2)
    {
        // Wind from +X direction, all trees sway together
        float windStrength = sin(Time * 2.0) * 0.2 * pos.y;  // Global wind, based on height
        pos.x -= windStrength;  // Push toward -X (wind from +X)
        pos.z -= windStrength * 0.3;  // Slight Z movement for realism
    }

    world_position = (Model * vec4(pos, 1.0)).xyz;
    world_normal = normalize(mat3(Model) * v_normal);
    texcoord = v_texture_coord;

    gl_Position = Projection * View * Model * vec4(pos, 1.0);
}
