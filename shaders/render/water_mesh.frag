// Shades the wave field water. The normal comes from the height gradient plus
// a very subtle ambient ripple so the surface is not dead glass. The table
// pass is refracted in screen space with depth absorption, Fresnel blends in
// a dark sky gradient, and GGX gives the highlight.
in vec2 vUv;
in vec3 vWorld;
out vec4 fragColor;

uniform sampler2D uTable;    // rendered table color, sampled for refraction
uniform sampler2D uHeight;   // r = wave height around zero
uniform vec2  uResolution;
uniform vec2  uTexelSim;
uniform float uHeightScale;
uniform float uTime;
uniform vec3  uCameraPos;

float hash(vec2 p)
{
    p = fract(p * vec2(123.34, 456.21));
    p += dot(p, p + 45.32);
    return fract(p.x * p.y);
}

float noise(vec2 p)
{
    vec2 i = floor(p);
    vec2 f = fract(p);
    vec2 u = f * f * (3.0 - 2.0 * f);
    float a = hash(i);
    float b = hash(i + vec2(1.0, 0.0));
    float c = hash(i + vec2(0.0, 1.0));
    float d = hash(i + vec2(1.0, 1.0));
    return mix(mix(a, b, u.x), mix(c, d, u.x), u.y);
}

float fbm(vec2 p)
{
    float sum = 0.0;
    float amp = 0.5;
    for (int i = 0; i < 3; ++i)
    {
        sum += amp * noise(p);
        p *= 2.02;
        amp *= 0.5;
    }
    return sum;
}

// Barely visible ambient ripple, just enough to keep the highlight alive on a
// still surface. Set the strength to zero below for perfectly calm water.
float rippleHeight(vec2 uv)
{
    return fbm(uv * 24.0 + vec2(uTime * 0.03, -uTime * 0.02));
}

void main()
{
    float h = texture(uHeight, vUv).r;

    // Normal from the wave height gradient. World x = (2u - 1) * extent and
    // world z = (1 - 2v) * extent with extent = 1.8, so the v slope flips.
    float hL = texture(uHeight, vUv - vec2(uTexelSim.x, 0.0)).r;
    float hR = texture(uHeight, vUv + vec2(uTexelSim.x, 0.0)).r;
    float hB = texture(uHeight, vUv - vec2(0.0, uTexelSim.y)).r;
    float hT = texture(uHeight, vUv + vec2(0.0, uTexelSim.y)).r;
    float dhdu = (hR - hL) / (2.0 * uTexelSim.x);
    float dhdv = (hT - hB) / (2.0 * uTexelSim.y);
    const float extent = 1.8;
    float slopeScale = uHeightScale / (2.0 * extent);
    vec3 N = normalize(vec3(-dhdu * slopeScale, 1.0, dhdv * slopeScale));

    // Subtle ambient ripple perturbation.
    float e = 1.5 * uTexelSim.x;
    float r0 = rippleHeight(vUv);
    float ru = rippleHeight(vUv + vec2(e, 0.0));
    float rv = rippleHeight(vUv + vec2(0.0, e));
    const float rippleStrength = 0.06;
    N = normalize(N + vec3((r0 - ru) * rippleStrength,
                           0.0,
                           (rv - r0) * rippleStrength));

    vec3 V = normalize(uCameraPos - vWorld);
    vec3 L = normalize(vec3(0.35, 0.8, 0.45));
    vec3 H = normalize(L + V);

    float F0 = 0.02;
    float fresnel = F0 + (1.0 - F0) * pow(1.0 - max(dot(N, V), 0.0), 5.0);

    // Refraction: sample the table pass offset by the surface normal. The
    // offset scales with the wave slope, so still water refracts straight.
    vec2 screenUv = gl_FragCoord.xy / uResolution;
    vec2 refrUv = clamp(screenUv + N.xz * 0.08,
                        vec2(0.001), vec2(0.999));
    vec3 refracted = texture(uTable, refrUv).rgb;

    // Depth absorption. Wave crests are a little thicker, troughs thinner,
    // which tints the rings as they pass over the checkerboard.
    float thickness = clamp(0.55 + h * 0.9, 0.05, 1.4);
    vec3 absorb = exp(-thickness * vec3(1.6, 0.7, 0.45));
    vec3 body = refracted * absorb;

    // Dark blue sky gradient as a cheap environment.
    float up = clamp(reflect(-V, N).y * 0.5 + 0.5, 0.0, 1.0);
    vec3 reflection = mix(vec3(0.01, 0.02, 0.05), vec3(0.06, 0.11, 0.20), up);

    // GGX highlight.
    float roughness = 0.10;
    float a = roughness * roughness;
    float ndoth = max(dot(N, H), 0.0);
    float denom = (ndoth * ndoth * (a * a - 1.0) + 1.0);
    float D = (a * a) / (3.14159265 * denom * denom + 1e-5);
    float specular = D * fresnel * 1.6;

    vec3 color = mix(body, reflection, fresnel) + vec3(specular);
    fragColor = vec4(color, 1.0);
}
