#version 450 core

in vec3 vStonePosition;
in vec3 vStoneNormal;
in vec3 vLocalPosition;

flat in vec4 vStoneAppearance;

in float vStoneHeight;

uniform sampler2D uRockTexture;
uniform vec3 uCameraPosition;

layout(location = 0) out vec4 FragColor;

const vec3 ROCK_SUN = normalize(vec3(0.394, 0.359, -0.846));

vec3 stoneTexture(vec3 position, vec3 normal)
{
    vec3 weights = pow(abs(normal), vec3(4.0));
    weights /= max(weights.x + weights.y + weights.z, 0.0001);

    vec3 x = texture(uRockTexture, position.zy).rgb;
    vec3 y = texture(uRockTexture, position.xz).rgb;
    vec3 z = texture(uRockTexture, position.xy).rgb;

    return x * weights.x + y * weights.y + z * weights.z;
}

void main()
{
    vec3 smoothNormal = normalize(vStoneNormal);

    vec3 faceVector = cross(
        dFdx(vStonePosition),
        dFdy(vStonePosition)
    );

    float faceLength = length(faceVector);
    vec3 faceNormal = faceLength > 0.00000001
        ? faceVector / faceLength
        : smoothNormal;

    if (dot(faceNormal, smoothNormal) < 0.0)
    {
        faceNormal = -faceNormal;
    }

    float roughness = vStoneAppearance.w;
    vec3 normal = normalize(
        mix(smoothNormal, faceNormal, 0.30 + roughness * 0.45)
    );

    float seed = vStoneAppearance.x;

    vec3 coordinates =
        vLocalPosition * 1.65 +
        vec3(seed * 17.0, seed * 31.0, seed * 23.0);

    vec3 albedo = stoneTexture(coordinates, normal);

    float gray = dot(albedo, vec3(0.2126, 0.7152, 0.0722));
    albedo = mix(albedo, vec3(gray), 0.38);

    // Lift overly dark linear sRGB rock tones so distant boulders blend naturally.
    albedo = mix(albedo, vec3(0.265, 0.255, 0.232), 0.26);
    albedo *= 1.18;

    float warmth = vStoneAppearance.z;
    albedo *= vec3(
        1.0 + warmth,
        1.0 + warmth * 0.22,
        1.0 - warmth * 0.52
    );

    albedo *= vStoneAppearance.y;

    // Subtle earthy/mossy grounding right where rock meets grass.
    float baseBlend = 1.0 - smoothstep(0.02, 0.52, vStoneHeight);
    vec3 baseTint = mix(
        vec3(0.16, 0.14, 0.10),
        vec3(0.14, 0.18, 0.09),
        smoothstep(0.25, 0.85, seed)
    );
    albedo = mix(albedo, baseTint, baseBlend * 0.36);

    // Subtle lichen / dust on upward facing rock tops.
    float topMask = smoothstep(0.55, 0.96, normal.y) * smoothstep(0.25, 0.90, vStoneHeight);
    albedo = mix(albedo, vec3(0.22, 0.24, 0.18), topMask * 0.16);

    float ambientOcclusion = mix(
        0.58,
        1.0,
        smoothstep(-0.04, 0.58, vStoneHeight)
    );

    float diffuse = max(dot(normal, ROCK_SUN), 0.0);
    float skyLight = 0.78 + normal.y * 0.22;

    vec3 ambient = vec3(0.54, 0.60, 0.68) * skyLight;
    vec3 direct = vec3(1.05, 0.96, 0.82) * diffuse * 1.15;

    vec3 color = albedo * (ambient + direct) * ambientOcclusion;

    vec3 viewDirection = normalize(uCameraPosition - vStonePosition);
    vec3 halfVector = normalize(viewDirection + ROCK_SUN);

    float specular = pow(
        max(dot(normal, halfVector), 0.0),
        mix(36.0, 14.0, roughness)
    );

    color += vec3(mix(0.045, 0.015, roughness)) * specular * diffuse;

    // Aerial perspective haze matching world distance fog.
    float dist = length(uCameraPosition - vStonePosition);
    float meadowHaze = smoothstep(45.0, 150.0, dist) * 0.12;
    color = mix(color, vec3(0.23, 0.26, 0.18), meadowHaze);

    float fog = 1.0 - exp(-dist * dist * 0.000000085);
    color = mix(color, vec3(0.27, 0.42, 0.58), clamp(fog, 0.0, 1.0));

    color = pow(max(color, vec3(0.0)), vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
