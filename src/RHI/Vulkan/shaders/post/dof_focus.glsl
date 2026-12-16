// Auto focus, one pixel: the focus state (uTex4, RGBA: focus and candidate as view depth / far, candidate time in
// seconds, 1 while settling on a new focus) carried one frame on.
// The target: pc.b.y when above 0 (the dialogue speaker, or the crosshair's activation point), else the centre area:
// 25 samples on a Vogel disc of radius 5% of the image height plus the centre, Gaussian weights (sigma half the
// radius), sky left out, the weighted median of 1/depth (diopters, which the blur is linear in). Under a quarter of
// the weight on the world, the fallback (pc.b.x, the sky).
// The movement: a target within the deadband of the focus (pc.frame.x, a difference of 1/depth) drifts it slowly
// (1 s); one outside becomes the candidate, and once targets stay within the deadband of it for 0.2 s the focus
// settles on it (0.18 s farther, 0.25 s nearer) until within a quarter of the deadband. Both ease in 1/depth
// (diopters), as the eye accommodates and as the blur grows, so the blur on the new target fades evenly. The dialogue
// speaker (flag 2) is followed directly in log space with 0.15 s, as in add-depth-of-field; a hold (flag 1) freezes
// the focus. The crosshair's activation point (flag 4) is the target only where one of the inner samples (within half
// the radius) lies within the deadband of it: the game's pick is a sphere cast and can hit something beside the
// crosshair (a trunk at the edge of the view while the crosshair is on the distance).
// In third person (pc.frame.w above 0) the samples within the player's depth range (pc.frame.z..w, over far) are left
// out of the area, weights included, so the focus lies past the player; with all of them on the player the focus
// stays where it is.
// pc.b = (fallback / far, target / far or 0, frame seconds, 1 = reset); pc.c.xy = the image size.
// The image is 2x1: the second texel is for the focus trace (the centre area's target, the 9-sample median of
// add-depth-of-field for comparison, this frame's target, the share of the area's weight on the world).
float OldMedian() {
    float z[9];
    int n = 0;
    for (int j = -1; j <= 1; j++)
        for (int i = -1; i <= 1; i++) {
            float d = LinearAt(DepthPixel(vec2(0.5) + vec2(float(i), float(j) * pc.c.x / pc.c.y) * 0.012));
            if (d < 0.999) z[n++] = d;
        }
    for (int i = 1; i < n; i++) {
        float v = z[i];
        int j = i - 1;
        while (j >= 0 && z[j] > v) { z[j + 1] = z[j]; j--; }
        z[j + 1] = v;
    }
    return n > 0 ? z[n / 2] : pc.b.x;
}
float Ease(float from, float to, float tau) {
    return exp(mix(log(from), log(to), 1.0 - exp(-pc.b.z / tau)));
}
float EaseD(float from, float to, float tau) {
    return 1.0 / mix(1.0 / from, 1.0 / to, 1.0 - exp(-pc.b.z / tau));
}
void main() {
    const int N = 26;
    float u[N], wt[N];
    int n = 0;
    float wAll = 0.0, wWorld = 0.0;
    int flags = int(pc.frame.y);
    bool bPick = (flags & 4) != 0 && pc.b.y > 0.0, bPickSeen = false;
    float uPick = bPick ? 1.0 / pc.b.y : 0.0;
    vec2 rad = vec2(0.05 * pc.c.y / pc.c.x, 0.05);
    bool bIgnore = pc.frame.w > 0.0;
    for (int i = 0; i < N; i++) {
        float r = i == 0 ? 0.0 : sqrt((float(i) - 0.5) / float(N - 1)), t = float(i) * 2.39996323;
        float w = exp(-2.0 * r * r);
        float d = LinearAt(DepthPixel(vec2(0.5) + r * vec2(cos(t), sin(t)) * rad));
        if (bIgnore && d >= pc.frame.z && d <= pc.frame.w) continue;   // the third person player
        wAll += w;
        if (d < 0.999) {
            u[n] = 1.0 / max(d, 1e-6);
            if (bPick && r <= 0.5 && abs(u[n] - uPick) < pc.frame.x) bPickSeen = true;
            wt[n] = w;
            wWorld += w;
            n++;
        }
    }
    for (int i = 1; i < n; i++) {   // insertion sort by 1/depth, weights along
        float v = u[i], vw = wt[i];
        int j = i - 1;
        while (j >= 0 && u[j] > v) { u[j + 1] = u[j]; wt[j + 1] = wt[j]; j--; }
        u[j + 1] = v;
        wt[j + 1] = vw;
    }
    vec4 s = texelFetch(uTex4, ivec2(0), 0);
    // All of the area on the player: the focus where it is (the fallback when there is none yet).
    float centre = wAll > 0.0 || !(s.x > 0.0) ? pc.b.x : s.x;
    if (n > 0 && wWorld >= 0.25 * wAll) {
        float acc = 0.0;
        for (int i = 0; i < n; i++) {
            acc += wt[i];
            if (acc >= 0.5 * wWorld) { centre = 1.0 / u[i]; break; }
        }
    }
    float target = max(pc.b.y > 0.0 && (!bPick || bPickSeen) ? pc.b.y : centre, 1e-6);
    if (gl_FragCoord.x > 1.0) {
        outColor = vec4(centre, OldMedian(), target, wAll > 0.0 ? wWorld / wAll : 0.0);
        return;
    }

    if (pc.b.w > 0.5 || !(s.x > 0.0)) {
        outColor = vec4(target, target, 0.0, 0.0);
        return;
    }
    if ((flags & 1) != 0) {   // hold
        outColor = vec4(s.x, s.x, 0.0, 0.0);
        return;
    }
    if ((flags & 2) != 0) {   // dialogue speaker
        float f = Ease(s.x, target, 0.15);
        outColor = vec4(f, f, 0.0, 0.0);
        return;
    }
    float dead = pc.frame.x;
    float f = s.x, cand = s.y, tm = s.z, settle = s.w;
    if (settle > 0.5) {
        if (abs(1.0 / target - 1.0 / cand) >= dead) {   // looked elsewhere while settling: wait again
            settle = 0.0;
            cand = target;
            tm = 0.0;
        } else {
            f = EaseD(f, target, target > f ? 0.18 : 0.25);
            if (abs(1.0 / target - 1.0 / f) < 0.25 * dead) settle = 0.0;
        }
    } else if (abs(1.0 / target - 1.0 / f) < dead) {
        f = EaseD(f, target, 1.0);
        cand = f;
        tm = 0.0;
    } else {
        if (abs(1.0 / target - 1.0 / cand) < dead) {
            tm += pc.b.z;
        } else {
            cand = target;
            tm = 0.0;
        }
        if (tm >= 0.2) {
            settle = 1.0;
            cand = target;
            tm = 0.0;
            f = EaseD(f, target, target > f ? 0.18 : 0.25);
        }
    }
    outColor = vec4(f, cand, tm, settle);
}
