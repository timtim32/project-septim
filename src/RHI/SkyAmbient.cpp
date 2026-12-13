// Sky ambient: the spherical harmonics of a sky built from the weather colours (RHI.h, SkyAmbientParams).
//
// The sky's radiance L(d) is defined per direction, projected onto bands 0..2 of the real spherical harmonics by
// summing over an equal-area grid, convolved with the clamped cosine (irradiance / pi: band factors 1, 2/3, 1/4) and
// divided by the luminance of its mean, so F(n) has a mean luminance of 1. Only the colour and the direction come
// from the sky; the shaders take the level from their flat ambient constant. Built on the CPU once per frame: a grid
// of 24 x 48 directions [estimate: well under 0.05 ms].
#include "RHI/RHI.h"

#include <math.h>
#include <string.h>

namespace rhi
{

namespace
{

float Luma(const float* c)
{
    return 0.2126f * c[0] + 0.7152f * c[1] + 0.0722f * c[2];
}

void Basis(const float* n, float* y)
{
    float x = n[0], yy = n[1], z = n[2];
    y[0] = 0.282095f;
    y[1] = 0.488603f * yy;
    y[2] = 0.488603f * z;
    y[3] = 0.488603f * x;
    y[4] = 1.092548f * x * yy;
    y[5] = 1.092548f * yy * z;
    y[6] = 0.315392f * (3.0f * z * z - 1.0f);
    y[7] = 1.092548f * x * z;
    y[8] = 0.546274f * (x * x - yy * yy);
}

void Mix(const float* a, const float* b, float t, float* out)
{
    for (int c = 0; c < 3; c++)
        out[c] = a[c] + (b[c] - a[c]) * t;
}

}  // namespace

void BuildSkyAmbient(const FrameParams& f, float fGroundBounce, SkyAmbientParams& k)
{
    fGroundBounce = fGroundBounce < 0.0f ? 0.0f : fGroundBounce > 1.0f ? 1.0f : fGroundBounce;
    float afSH[9][3] = {};
    // The sunlit ground: an albedo of 0.3 [assumption] under the sun (by its height) and the sky's zenith colour.
    float fSunUp = f.afSunDir[2] > 0.0f ? f.afSunDir[2] : 0.0f;
    float afBounce[3], afGround[3];
    for (int c = 0; c < 3; c++)
        afBounce[c] = 0.3f * (f.afSunColor[c] * f.fSunIntensity * fSunUp + f.afSkyUpper[c]);
    Mix(f.afSkyLower, afBounce, fGroundBounce, afGround);
    const int kRows = 24, kCols = 48;
    const float kPi = 3.14159265f, kWeight = 4.0f * kPi / (kRows * kCols);
    for (int i = 0; i < kRows; i++)
    {
        float z = -1.0f + (i + 0.5f) * 2.0f / kRows;   // equal-area rows
        float r = sqrtf(1.0f - z * z);
        float afL[3];
        if (f.bInterior)
            afL[0] = afL[1] = afL[2] = 1.0f + 0.25f * z;   // mild, neutral [assumption]
        else if (z >= 0.0f)
            Mix(f.afHorizon, f.afSkyUpper, sqrtf(z), afL);
        else
            Mix(f.afHorizon, afGround, sqrtf(-z), afL);
        for (int j = 0; j < kCols; j++)
        {
            float phi = (j + 0.5f) * 2.0f * kPi / kCols;
            float n[3] = {r * cosf(phi), r * sinf(phi), z}, y[9];
            Basis(n, y);
            for (int b = 0; b < 9; b++)
                for (int c = 0; c < 3; c++)
                    afSH[b][c] += afL[c] * y[b] * kWeight;
        }
    }
    if (!f.bInterior && f.fSunIntensity > 0.0f)
    {
        // A lobe toward the light: the sun colour over 0.3 sr [assumption], far below the sun's direct light.
        float y[9];
        Basis(f.afSunDir, y);
        for (int b = 0; b < 9; b++)
            for (int c = 0; c < 3; c++)
                afSH[b][c] += 0.3f * f.afSunColor[c] * f.fSunIntensity * y[b];
    }
    static const float kafBand[9] = {1.0f, 2.0f / 3.0f, 2.0f / 3.0f, 2.0f / 3.0f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f};
    float afMean[3] = {afSH[0][0] * 0.282095f, afSH[0][1] * 0.282095f, afSH[0][2] * 0.282095f};
    float fMean = Luma(afMean);
    float fScale = fMean > 1e-6f ? 1.0f / fMean : 0.0f;
    memset(k.afSH, 0, sizeof(k.afSH));
    if (fScale == 0.0f)
    {
        // A black sky: F = 1 everywhere, so the ambient stays flat.
        k.afSH[0][0] = k.afSH[0][1] = k.afSH[0][2] = 1.0f / 0.282095f;
    }
    else
    {
        for (int b = 0; b < 9; b++)
            for (int c = 0; c < 3; c++)
                k.afSH[b][c] = afSH[b][c] * kafBand[b] * fScale;
    }
    k.fGroundBounce = fGroundBounce;
}

void EvalSkyAmbient(const SkyAmbientParams& k, const float* n, float* rgb)
{
    float y[9];
    Basis(n, y);
    rgb[0] = rgb[1] = rgb[2] = 0.0f;
    for (int b = 0; b < 9; b++)
        for (int c = 0; c < 3; c++)
            rgb[c] += k.afSH[b][c] * y[b];
}

}  // namespace rhi
