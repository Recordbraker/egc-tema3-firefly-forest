#version 330

in vec2 texcoord;
in vec3 world_position;
in vec3 world_normal;

uniform sampler2D texture_1;
uniform vec3 camera_position;
uniform int object_type;

uniform vec3 emissive_color;

#define MAX_LIGHTS 32
uniform int num_point_lights;
uniform vec3 point_light_pos[MAX_LIGHTS];
uniform vec3 point_light_color[MAX_LIGHTS];
uniform float point_light_intensity[MAX_LIGHTS];

#define MAX_SPOTS 2
uniform int num_spot_lights;
uniform vec3 spot_pos[MAX_SPOTS];
uniform vec3 spot_dir[MAX_SPOTS];
uniform vec3 spot_color[MAX_SPOTS];
uniform float spot_intensity[MAX_SPOTS];
uniform float spot_inner_cut;
uniform float spot_outer_cut;

uniform int use_cookie;
uniform sampler2D cookie_texture0;
uniform sampler2D cookie_texture1;
uniform mat4 cookie_light_vp[MAX_SPOTS];
uniform float cookie_ground_max_y;

layout(location = 0) out vec4 out_color;

void main()
{
    vec4 fogColor = vec4(0.55, 0.55, 0.65, 1.0);

    vec3 N = normalize(world_normal);
    vec3 V = normalize(camera_position - world_position);

    float distCam = distance(world_position, camera_position);

    float fogDensity = 0.045;
    float fogFactor = exp(-fogDensity * distCam);
    fogFactor = clamp(fogFactor, 0.0, 1.0);

    if (object_type == 4)
    {
        float ndv = max(dot(N, V), 0.0);
        float fresnel = pow(1.0 - ndv, 4.0);

        vec3 c = emissive_color * (1.0 + 1.35 * fresnel);

        vec4 color = vec4(c, 1.0);
        out_color = mix(fogColor, color, fogFactor);
        return;
    }

    // Scale texture coordinates for ground to show detail (plane is scaled 30x30)
    vec2 uv = texcoord;
    if (object_type == 0) {
        uv = texcoord * 15.0;  // Tile the texture 15 times across the ground
    }

    vec4 tex = texture(texture_1, uv);
    if ((object_type == 2 || object_type == 0) && tex.a < 0.5) discard;

    vec3 albedo = tex.rgb;

    if (object_type == 1 || object_type == 3)
        albedo *= vec3(0.75, 0.45, 0.2);
    else if (object_type == 2)
        albedo *= vec3(0.5, 0.95, 0.4);
    else if (object_type == 5)
        albedo *= vec3(0.06, 0.06, 0.06);
    else
        albedo *= 1.20;

    float shininess = 32.0;
    float ks = 0.28;
    float kd = 1.0;

    vec3 result = 0.46 * albedo;

    float att_lin = 0.55;
    float att_quad = 0.35;

    for (int i = 0; i < num_point_lights; i++)
    {
        vec3 Lvec = point_light_pos[i] - world_position;
        float dist = length(Lvec);
        vec3 L = Lvec / max(dist, 1e-5);

        float atten = 1.0 / (1.0 + att_lin * dist + att_quad * dist * dist);

        float diff = max(dot(N, L), 0.0);

        vec3 R = reflect(-L, N);
        float spec = pow(max(dot(R, V), 0.0), shininess);

        vec3 lightCol = point_light_color[i] * point_light_intensity[i];

        vec3 diffuseTerm = kd * diff * albedo;
        vec3 specTerm = ks * spec * vec3(1.0);

        result += (diffuseTerm + specTerm) * lightCol * atten;
    }

    for (int i = 0; i < num_spot_lights; i++)
    {
        vec3 Lvec = spot_pos[i] - world_position;
        float dist = length(Lvec);
        vec3 L = Lvec / max(dist, 1e-5);

        float theta = dot(normalize(-spot_dir[i]), L);
        float eps = max(spot_inner_cut - spot_outer_cut, 1e-5);
        float cone = clamp((theta - spot_outer_cut) / eps, 0.0, 1.0);

        float att = 1.0 / (1.0 + 0.08 * dist + 0.020 * dist * dist);

        float diff = max(dot(N, L), 0.0);
        vec3 R = reflect(-L, N);
        float spec = pow(max(dot(R, V), 0.0), shininess);

        vec3 lightCol = spot_color[i] * spot_intensity[i];

        vec3 diffuseTerm = kd * diff * albedo;
        vec3 specTerm = ks * spec * vec3(1.0);

        float cookie = 1.0;

        if (use_cookie == 1)
        {
            if (world_position.y > cookie_ground_max_y)
            {
                cookie = 0.0;
            }
            else
            {
                vec4 lp = cookie_light_vp[i] * vec4(world_position, 1.0);
                vec3 ndc = lp.xyz / max(lp.w, 1e-5);
                vec2 uv = ndc.xy * 0.5 + 0.5;

                if (ndc.z > 0.0 && uv.x >= 0.0 && uv.x <= 1.0 && uv.y >= 0.0 && uv.y <= 1.0)
                {
                    float c;
                    if (i == 0) c = texture(cookie_texture0, uv).r;
                    else        c = texture(cookie_texture1, uv).r;

                    cookie = smoothstep(0.25, 0.90, c);
                }
                else
                {
                    cookie = 0.0;
                }
            }
        }

        result += (diffuseTerm + specTerm) * lightCol * att * cone * cookie;
    }

    vec4 color = vec4(result, 1.0);
    out_color = mix(fogColor, color, fogFactor);
}
