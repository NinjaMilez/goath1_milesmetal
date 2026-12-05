// LT2_DIRECT_CLASSIC.GLSL
//
// lt2, lane F: a changing light's term as the game draws it, in Halo's gamma (lt/lt2_direct.comp's changing lights,
// LT2_IMAGE_DIRECT_CHANGING). Included after lt2_lights.glsl, by lt2_direct.comp alone (the bake's kernels, whose code
// keys the bake, do not see it).
//
// Classic adds each dynamic light to the framebuffer in its gamma, a draw of its own (rasterizer_xbox_environment.c's
// _rasterizer_environment_diffuse_lights_begin, ONE by ONE), and the enhanced lights add theirs so too (xgpu.h's light
// model, xgpu_spirv.c's dynamic_light_sum, "as the game adds it"):
//   the structure:  c T(d / r) max(dot(shaded, l), 0) saturate(8 dot(n, l)) gel
//   a model:        c max(1 - d^2 / r^2, 0) saturate(dot(shaded, l)) cone
// c the light's colour as drawn, T the game's distance attenuation (its volume texture, gamma: the dynamic lights'
// cells' XGPU_DYNAMIC_LIGHTS_ATTENUATION, which lane D keeps after the cookie), d and l from the light's own position
// (the flashlight's behind the eye, where the game's gel pass projects it from), the gel in gamma. A fixed shape over
// the light's reach, whatever its power. The power lane D's rows carry (lt_lights_build.c's lt_power_scale: c^2.2 r^2
// J / w, a spot's by its cone's ratio) is the point source holding that light's energy, an inverse square: right for
// what the light does past its first surface, but not the term the game draws. Near the light the two part: a50's
// door light, a third of a unit over the floor, drew a round spot there several times the game's pool. This is the
// term lt2's shadows multiply and the frame lane adds to the rest of the pixel's light in gamma, so that with
// shadows off a changing light is classic's.

#ifndef LT2_DIRECT_CLASSIC_GLSL
#define LT2_DIRECT_CLASSIC_GLSL

// (xgpu_vulkan_lt2_lights_grid.h's: the falloff's first texel of the cookie's rows, its values)
#define LT2_FALLOFF_TEXEL 400
#define LT2_FALLOFF_VALUES 32

// a changing light's row's scale back to its colour as drawn (texel 7's z): c = (power z)^(1 / 2.2); -1 the power is
// c (a block row's); 0 none (a panel, a fixture, an object's glow): its term is the physical light's gamma
float lt2_light_classic_scale(uint row)
{
    return texelFetch(lt2_float[LT2_IMAGE_LIGHTS], ivec2(7, int(row)), 0).z;
}

// whether the frame has the falloff (the dynamic lights' cells came, the cookie and the falloff with them: the lane's
// w) and the light its colour as drawn
bool lt2_light_classic_on(float scale)
{
    return scale != 0.0 && pass.lane[LT2_LANE_LIGHTS].w != 0u;
}

// the game's distance attenuation at x = d / r (0 to 1; gamma), its 32 values linear between them (xgpu_spirv.c's
// light_attenuation)
float lt2_falloff_value(int k)
{
    int t = LT2_FALLOFF_TEXEL + (k >> 2);
    uvec4 words = texelFetch(lt2_uint[LT2_IMAGE_OWN_LIGHTS], ivec2(t & (LT2_GRID_WIDTH - 1),
        LT2_COOKIE_ROW + t / LT2_GRID_WIDTH), 0);
    return uintBitsToFloat(words[k & 3]);
}

float lt2_falloff(float x)
{
    float t = clamp(x, 0.0, 1.0) * float(LT2_FALLOFF_VALUES - 1), f = floor(t);
    int k = clamp(int(f), 0, LT2_FALLOFF_VALUES - 1);
    return mix(lt2_falloff_value(k), lt2_falloff_value(min(k + 1, LT2_FALLOFF_VALUES - 1)), t - f);
}

// ---------- a changing light as a glowing sphere (lt2 alone: classic draws a point)
//
// A point light at a surface lights it edge on: a plasma grenade at rest, its light a tenth of a world unit up, lit the
// floor about it at a grazing cosine and its pool went out as it landed; an explosion's light at the ground's level
// left the ground under it dark; a needle's or a bolt's impact on a wall lit the wall only past its face. Light comes
// from what glows, not from a point: a changing light whose emitter is the thing that glows, whole (lane D's
// LT2_LIGHT_GLOWING: a projectile's light, a powerup's own), is a uniform sphere of that thing's radius (the row's
// extent.x: its bounding sphere); every other one a point (a lamp on a marker, a flashlight, whose gel the point
// projects, an effect's light, whose glowing particles are not all its effect's). The sphere's irradiance is the point's wherever the whole sphere is above the surface's horizon
// (cosine^2 above sin^2 sigma, sigma its angular radius): far from surfaces the game's term exactly. Below that, the
// sphere clipped by the horizon (the irradiance of a uniform sphere partly below the plane: Snyder's, as Lagarde and de
// Rousiers give it, "Moving Frostbite to PBR" 2014, 4.7.2), in the place of the cosine. Its colour, power and falloff
// (T(d / r) at its middle's distance) the game's; its shadow the share of its part above the horizon seen
// (lt2_light_seen, below)

#define LT2_PI 3.14159265358979
// (xgpu_vulkan_lt2_lights_grid.h's LT2_LIGHT_GLOWING)
#define LT2_LIGHT_FLAG_GLOWING 512u

// the sphere's radius (0 a point)
float lt2_light_sphere(Lt2Light l, Lt2LightMore m)
{
    return (m.flags & LT2_LIGHT_FLAG_GLOWING) != 0u ? max(l.extent.x, 0.0) : 0.0;
}

// the sphere's irradiance over a point's of the same intensity at its middle, in the cosine's place: c the cosine at
// the surface to its middle, s2 sin^2 of its angular radius (R^2 / d^2; 1 or more: the surface inside it, as at its
// edge). c itself where the whole sphere is above the horizon, 0 where it is wholly below
float lt2_sphere_cosine(float c, float s2)
{
    if (!(s2 > 1.0e-6))
        return max(c, 0.0);
    s2 = min(s2, 0.9999);
    if (c * c > s2)
        return max(c, 0.0);
    float sin_t = sqrt(max(1.0 - c * c, 1.0e-6)), x = sqrt(1.0 / s2 - 1.0);
    float y = clamp(-x * c / sin_t, -1.0, 1.0);
    float sy = sin_t * sqrt(max(1.0 - y * y, 0.0));
    float e = (c * acos(y) - x * sy) * s2 + atan(sy / x);
    return max(e, 0.0) / (LT2_PI * s2);
}

// ---------- a sphere light's shadow: what share of its visible part the receiver sees
//
// Its light is the clipped sphere's (lt2_sphere_cosine), so its shadow is the share of that part of it the receiver
// sees past what stands between: rays to points of its disk (facing the receiver) above the receiver's horizon, never
// below it, where the surface itself would block them and take the horizon off a second time. A pixel's single ray
// to a point a pixel dithered over the whole disk did both: next to a grenade on the floor the wall's rays to the
// disk's lower half met the floor, a dotted band of them, and every real penumbra came out stippled, there being no
// pass that resolves it (lt2 has no denoiser and no history: docs/lt2.md). The points here are the same for every
// pixel: a grid of LT2_SPHERE_GRID x LT2_SPHERE_GRID over the disk's part above the horizon (the chord the plane
// cuts it at, the disk's frame turned so that the chord is square to it), each weighed by the share of the area it
// stands for; first LT2_SPHERE_FIRST of them spread over the grid, the rest only where those disagree (a penumbra):
// a receiver wholly lit or wholly shadowed pays four rays, one in a penumbra sixteen, and the shadow's edge is
// smooth, without noise, in sixteenths

#define LT2_SPHERE_GRID 4
#define LT2_SPHERE_FIRST 4

// the k-th point of the grid, (0, 1)^2: the first LT2_SPHERE_FIRST one in each row and column, then the rest
vec2 lt2_sphere_cell(int k)
{
    const int order[16] = int[16](1, 7, 8, 14, 0, 2, 3, 4, 5, 6, 9, 10, 11, 12, 13, 15);
    int c = order[k];
    return (vec2(float(c & 3), float(c >> 2)) + 0.5) / float(LT2_SPHERE_GRID);
}

// the light seen at the receiver: its shadow ray's toward to (lt2_light_at's), a sphere light's the share of its
// part above the horizon seen (above). The view's weapon's pixels and a receiver inside the sphere as a point's
vec3 lt2_light_seen(Lt2Light l, Lt2LightMore m, Lt2Receiver r, vec3 to, float short_by)
{
    float radius = lt2_light_sphere(l, m);
    vec3 middle = l.position.xyz, w = r.p - middle;
    float d = length(w);
    if (!(radius > 0.0) || r.weapon || !(d > radius))
        return lt2_light_shadow(m, r, to, short_by);
    w /= d;
    // (a: in the disk, toward the side of the receiver's normal; the chord at x0 along it: a point q = middle +
    // radius (x a + y b) is above the plane through p where dot(middle - p, n) + radius x s > 0, s = a . n)
    vec3 up = r.n - w * dot(r.n, w);
    float s = length(up), h = dot(middle - r.p, r.n);
    vec3 a = s > 1.0e-4 ? up / s :
        normalize(abs(w.z) < 0.9 ? cross(w, vec3(0.0, 0.0, 1.0)) : cross(w, vec3(1.0, 0.0, 0.0)));
    vec3 b = cross(w, a);
    float x0 = s > 1.0e-4 ? clamp(-h / (radius * s), -1.0, 1.0) : (h > 0.0 ? -1.0 : 1.0);
    if (x0 >= 1.0)
        return lt2_light_shadow(m, r, to, short_by);
    vec3 sum = vec3(0.0), first = vec3(0.0);
    float weight = 0.0;
    bool alike = true;
    LT2_DONT_UNROLL for (int k = 0; k < LT2_SPHERE_GRID * LT2_SPHERE_GRID; k++)
    {
        if (k == LT2_SPHERE_FIRST && alike)
            break;
        vec2 u = lt2_sphere_cell(k);
        float x = mix(x0, 1.0, u.x), chord = sqrt(max(1.0 - x * x, 0.0));
        vec3 seen = lt2_light_shadow(m, r, middle + radius * (x * a + (2.0 * u.y - 1.0) * chord * b), short_by);
        if (k == 0)
            first = seen;
        else if (any(notEqual(seen, first)))
            alike = false;
        sum += seen * chord;
        weight += chord;
    }
    return weight > 0.0 ? sum / weight : first;
}

// the light's term at p as the game draws it, in its gamma (0 none: past its reach, facing away); structure: a point of
// the structure (else a model's: an object, the weapon in hand). Only where lt2_light_classic_on. A sphere light's
// cosines its clipped sphere's (above)
vec3 lt2_light_classic(Lt2Light l, Lt2LightMore m, float scale, vec3 p, vec3 n, vec3 shaded, bool structure)
{
    vec3 to = m.gel_origin - p;
    float d2 = max(dot(to, to), 1.0e-8), range = l.position.w;
    if (!(range > 0.0) || d2 >= range * range)
        return vec3(0.0);
    float d = sqrt(d2), x = d / range, radius = lt2_light_sphere(l, m), s2 = radius * radius / d2;
    vec3 dir = to / d;
    vec3 colour = scale > 0.0 ? pow(max(l.colour.rgb * scale, vec3(0.0)), vec3(1.0 / 2.2)) : l.colour.rgb;
    if (structure)
        return colour * (lt2_falloff(x) * lt2_sphere_cosine(dot(shaded, dir), s2) *
            clamp(8.0 * lt2_sphere_cosine(dot(n, dir), s2), 0.0, 1.0)) *
            pow(max(lt2_light_gel(l, m, p), vec3(0.0)), vec3(1.0 / 2.2));
    float spot = int(l.axis.w + 0.5) == LT2_LIGHT_SPOT ? lt2_cone_ramp(dot(l.axis.xyz, -dir), l.extent.w, l.colour.w) :
        1.0;
    return colour * (max(1.0 - x * x, 0.0) * clamp(lt2_sphere_cosine(dot(shaded, dir), s2), 0.0, 1.0) * spot);
}

// the light a changing light adds at the receiver, linear, unshadowed: the game's term to linear (its ^2.2) where the
// game draws it (lt2_light_classic_on), else e, the physical light (lt2_light_at's); the pixel's lights' ray weights
vec3 lt2_light_added(uint row, Lt2Light l, Lt2LightMore m, Lt2Receiver r, vec3 e)
{
    float scale = (m.flags & LT2_LIGHT_FLAG_LIGHTMAP) != 0u ? 0.0 : lt2_light_classic_scale(row);
    return lt2_light_classic_on(scale) ?
        pow(lt2_light_classic(l, m, scale, r.p, r.n, r.shaded, r.owner == 0u), vec3(2.2)) : e;
}

#endif
