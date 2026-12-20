#version 450 core

in vec3 vStonePosition;
in vec3 vStoneNormal;
in vec3 vLocalPosition;

flat in vec4 vStoneAppearance;

in float vStoneHeight;

uniform sampler2D uRockTexture;

uniform vec3 uCameraPosition;

layout(location = 0) out vec4 FragColor;

const vec3 ROCK_SUN = normalize(
    vec3(0.394, 0.359, -0.846)
);

vec3 stoneTexture(
    vec3 position,
    vec3 normal)
{
    vec3 weights = pow(
        abs(normal),
        vec3(4.0)
    );

    weights /= max(
        weights.x + weights.y + weights.z,
        0.0001
    );

    vec3 x = texture(
        uRockTexture,
        position.zy
    ).rgb;

    vec3 y = texture(
        uRockTexture,
        position.xz
    ).rgb;

    vec3 z = texture(
        uRockTexture,
        position.xy
    ).rgb;

    return x * weights.x +
           y * weights.y +
           z * weights.z;
}

void main()
{
    vec3 smoothNormal = normalize(
        vStoneNormal
    );

    vec3 faceVector = cross(
        dFdx(vStonePosition),
        dFdy(vStonePosition)
    );

    float faceLength = length(faceVector);

    vec3 faceNormal =
        faceLength > 0.00000001
        ? faceVector / faceLength
        : smoothNormal;

    if (dot(faceNormal, smoothNormal) < 0.0)
    {
        faceNormal = -faceNormal;
    }

    float roughness = vStoneAppearance.w;

    vec3 normal = normalize(
        mix(
            smoothNormal,
            faceNormal,
            0.35 + roughness * 0.40
        )
    );

    float seed = vStoneAppearance.x;

    vec3 coordinates =
        vLocalPosition * 1.85 +
        vec3(
            seed * 17.0,
            seed * 31.0,
            seed * 23.0
        );

    vec3 albedo = stoneTexture(
        coordinates,
        normal
    );

    float gray = dot(
        albedo,
        vec3(0.2126, 0.7152, 0.0722)
    );

    albedo = mix(
        albedo,
        vec3(gray),
        0.47
    );

    albedo = mix(
        albedo,
        vec3(0.165, 0.155, 0.137),
        0.18
    );

    float warmth =
        vStoneAppearance.z;

    albedo *= vec3(
        1.0 + warmth,
        1.0 + warmth * 0.24,
        1.0 - warmth * 0.58
    );

    albedo *= vStoneAppearance.y;

    float dirt = 1.0 - smoothstep(
        0.05,
        0.62,
        vStoneHeight
    );

    albedo *= mix(
        vec3(1.0),
        vec3(0.67, 0.61, 0.51),
        dirt * 0.60
    );

    float ambientOcclusion = mix(
        0.55,
        1.0,
        smoothstep(
            -0.04,
            0.57,
            vStoneHeight
        )
    );

    float diffuse = max(
        dot(normal, ROCK_SUN),
        0.0
    );

    float skyLight =
        0.72 + normal.y * 0.28;

    vec3 ambient =
        vec3(0.50, 0.56, 0.63) *
        skyLight;

    vec3 direct =
        vec3(1.0, 0.93, 0.80) *
        diffuse * 1.10;

    vec3 color =
        albedo *
        (ambient + direct) *
        ambientOcclusion;

    vec3 viewDirection = normalize(
        uCameraPosition - vStonePosition
    );

    vec3 halfVector = normalize(
        viewDirection + ROCK_SUN
    );

    float specular = pow(
        max(dot(normal, halfVector), 0.0),
        24.0
    );

    color += vec3(0.018) *
        specular * diffuse;

    color = pow(
        max(color, vec3(0.0)),
        vec3(1.0 / 2.2)
    );

    FragColor = vec4(color, 1.0);
}
