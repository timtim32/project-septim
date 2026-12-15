# Lit pixel shader audit (package 010, Vulkan replacement shaders)

Sources: src/BSShader/ShadowLightShader.cpp (akB, pixel table, pPixelShader[0x2f + i] = SLS2%03i), ShadowLightShader_Preset_2x.cpp, ParallaxShader(.cpp, _Preset.cpp), SkinShader(.cpp, _Preset.cpp), HairShader.cpp, SpeedTree*Shader*.cpp, TallGrassShader.cpp, DistantLODShader.cpp; pass selection BSShaderPPLightingProperty_Passes_2x.cpp and BSShaderPPLightingProperty.cpp (Add*Pass_2x); bytecode extracted from ~/games/oblivion/Data/Shaders/shaderpackage010.sdp and disassembled with the scratchpad translator (constants and samplers per shader in audit/asm/). Replacement state from src/RHI/Vulkan/VkReplacement.cpp kEntries (line 1457) and the bSunShadow / bPointShadow logic (line ~1590): every kReplaceSLS entry except kDiffusePtPS and every kLandPS entry gets SUN_SHADOWS; entries with POINT_LIGHT, kSlsPointSpecPS, kSlsAmbDiffPS, kDiffusePtPS and kLandLightingPS get POINT_SHADOWS. Draw counts quoted from openspec/changes/add-point-light-shadows/design.md (point survey City Isle/Vilverin, receiver audit Market District).

Light slots: slot 0 = c2 (the sun in every first pass; the one light of SPECULARPT/DiffusePt/landlighting), slot 1 = c3, slot 2 = c4. PROJ = the original canopy/actor projected shadow map (s6/s7 or s2/s3). "Shp" pass suffix = PROJ variant, chosen when bShadowMask (canopy texture present, iEnabledPasses & 0x20, ShadowProjTransform.w, object without NOPROJSHADOW).

## The cobblestone question

- BSSM_ADTS = 172 -> pPixelShader[62] -> akB[62 - 0x2f = 15] = **SLS2015** (ADTS.p SPECULAR, one light, no PROJ_SHADOW), hash `14539bb6f064cea5`. The ADTS family is set only in ShadowLightShader::PresetADTSShadowPasses_2x (ShadowLightShader.cpp:2693-3430, called from ReloadShaders at shader level >= 2); ShadowLightShader_Preset_2x.cpp does not touch any ADTS pass, so nothing overrides it. SpeedTree branches' ADTS_Sb also binds index 0x3e = 62 (SLS2015).
- GetRenderPasses_2x takes the single-pass ADTS path only when the mesh is specular and the sun has a specular colour, the specular LOD fade is exactly 1 (near), there is no point light (else ADTS2 = SLS2021) and either the mesh has vertex colours or glow+spec passes are enabled. With bShadowMask on it picks ADTS_Shp (SLS2018, replaced); with it off (the Imperial City case) it picks ADTS (SLS2015, not replaced): no sun cascades.
- The sidewalk is non-specular, so it takes the split path's ADT (SLS2000, replaced). The same cobblestone beyond the specular LOD distance also splits into ADT (SLS2000, shadowed) + 2x_SPECULARDIR (SLS2037, unshadowed highlight), so the street shadow appears only at a distance.
- SLS2015 differs from SLS2018 only by the shadow-map lines (diffed), i.e. it is kSlsExteriorPS with `SPECULAR` and no `SHADOW_MAP` (samplers 0x03, 8 constants). SLS2002 (`GLOW`, 0x13), SLS2016 (`SPECULAR GLOW`, 0x13), SLS2019 (`SHADOW_MAP SPECULAR GLOW`, 0xD3) fit the same source.

## Table

| Package-010 name | Hash | HLSL + macros | Pass enums | Sun | Points (slots) | Spec | PROJ | Replaced | SUN_SHADOWS | POINT_SHADOWS | Verdict | Notes |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **ShadowLightShader 2x, ADTS.p one light (sun in slot 0, c2; ambient c1)** | | | | | | | | | | | | |
| SLS2000 | `1730d4b5ddbc93da` | ADTS.p.hlsl | ADT, ADT_S, ADT_Sb (branches) | yes | - | no | no | yes | yes | no | **OK** | common base pass (split path) |
| SLS2001 | `4dd74cbc15f69576` | ADTS.p.hlsl MODELSPACENORM LODLANDCLIP | ADT_Mn | yes | - | no | no | yes | yes | no | **OK** | model-space normals, no vertex colour, LOD fade/texkill |
| SLS2002 | `02da0d555c8b8a78` | ADTS.p.hlsl SI | ADT_G, ADT_SG | yes | - | no | no | no | no | no | **sun shadow missing** | glow map (SI, s4/c6); survey: drawn without cascades |
| SLS2003 | `e69ffe796cecd0c8` | ADTS.p.hlsl PROJ_SHADOW | ADT_Shp, ADT_SShp, ADT_SbShp | yes | - | no | yes | yes | yes | no | **OK** |  |
| SLS2004 | `07864287af9f54d1` | ADTS.p.hlsl MODELSPACENORM PROJ_SHADOW LODLANDCLIP | ADT_MnShp | yes | - | no | yes | no | no | no | **sun shadow missing** | Shp twin of SLS2001 (replaced only without PROJ) |
| SLS2005 | `5400766592bb3925` | ADTS.p.hlsl SI PROJ_SHADOW | ADT_GShp, ADT_SGShp | yes | - | no | yes | yes | yes | no | **OK** |  |
| SLS2006 | `4e18460f8526df27` | ADTS.p.hlsl STBB | ADT_Sbb (billboard-tree flag) | yes | - | no | no | yes | yes | no | **OK** |  |
| SLS2007 | `04b7a12a449a0925` | ADTS.p.hlsl HAIR | ADT_H, ADT_SH | yes | - | no | no | no | no | no | **sun shadow missing** | PPLSP hair flag (v0.xy, s4) |
| SLS2008 | `62595302804eb1f3` | ADTS.p.hlsl HAIR PROJ_SHADOW | ADT_HShp, ADT_SHShp | yes | - | no | yes | no | no | no | **sun shadow missing** |  |
| **ShadowLightShader 2x, ADTS.p LIGHTS=2 (sun slot 0 c2 + one point slot 1 c3, s5 attenuation)** | | | | | | | | | | | | |
| SLS2009 | `d9b5311ad6f3ee4d` | ADTS.p.hlsl LIGHTS=2 | ADT2, ADT2_S, ADT2_Sb | yes | 1 (c3) | no | no | yes | yes | yes | **OK** |  |
| SLS2010 | `5e4c35cc73732894` | ADTS.p.hlsl LIGHTS=2 SI | ADT2_G, ADT2_SG | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** | glow; survey: no point shadows |
| SLS2011 | `f10a9968c0b924ec` | ADTS.p.hlsl LIGHTS=2 HAIR | ADT2_H, ADT2_SH | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| SLS2012 | `a1743b488e3b5c9e` | ADTS.p.hlsl LIGHTS=2 PROJ_SHADOW | ADT2_Shp, ADT2_SShp, ADT2_SbShp | yes | 1 (c3) | no | yes | yes | yes | yes | **OK** |  |
| SLS2013 | `d8fd476addfd27e8` | ADTS.p.hlsl LIGHTS=2 SI PROJ_SHADOW | ADT2_GShp, ADT2_SGShp | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| SLS2014 | `859e6e641682dec3` | ADTS.p.hlsl LIGHTS=2 HAIR PROJ_SHADOW | ADT2_HShp (ADT2_SHShp: the preset writes ADT2_SGShp twice) | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| **ShadowLightShader 2x, ADTS.p SPECULAR (single-pass specular: ADTS family, set only in PresetADTSShadowPasses_2x, ShadowLightShader.cpp:2693+)** | | | | | | | | | | | | |
| SLS2015 | `14539bb6f064cea5` | ADTS.p.hlsl SPECULAR | **ADTS (172)** = pPixelShader[62], ADTS_S, ADTS_Sb | yes | - | yes | no | no | no | no | **sun shadow missing** | **the cobblestone street**: specular, no point light, specular LOD = 1, no canopy mask. Survey 14 232 draws |
| SLS2016 | `d7b225bc58e9da33` | ADTS.p.hlsl SPECULAR SI | ADTS_G, ADTS_SG | yes | - | yes | no | no | no | no | **sun shadow missing** | survey: drawn without cascades |
| SLS2017 | `c30856e9f1ff623d` | ADTS.p.hlsl SPECULAR HAIR | ADTS_H, ADTS_SH | yes | - | yes | no | no | no | no | **sun shadow missing** |  |
| SLS2018 | `d4e10c7441c338b0` | ADTS.p.hlsl SPECULAR PROJ_SHADOW | ADTS_Shp, ADTS_SShp, ADTS_SbShp | yes | - | yes | yes | yes | yes | no | **OK** | the same surface with the canopy mask on |
| SLS2019 | `6ed25471b0c0c19a` | ADTS.p.hlsl SPECULAR SI PROJ_SHADOW | ADTS_GShp, ADTS_SGShp | yes | - | yes | yes | no | no | no | **sun shadow missing** |  |
| SLS2020 | `e63fd1cdf82a8c30` | ADTS.p.hlsl SPECULAR HAIR PROJ_SHADOW | ADTS_HShp, ADTS_SHShp | yes | - | yes | yes | no | no | no | **sun shadow missing** |  |
| SLS2021 | `e48492c5f597f7d7` | ADTS.p.hlsl SPECULAR LIGHTS=2 | ADTS2, ADTS2_S, ADTS2_Sb | yes | 1 (c3) | yes | no | yes | yes | yes | **OK** | spec + one point (no Shp twin exists; point + canopy mask splits instead) |
| SLS2022 | `512916aa7393132a` | ADTS.p.hlsl SPECULAR LIGHTS=2 SI | ADTS2_G, ADTS2_SG | yes | 1 (c3) | yes | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| SLS2023 / SLS2024 | - | null (akB[23..26] empty) | ADTS2_H/ADTS2_SH ([70]), ADTS2_SbShp (branch preset, 0x47) | | | | | | | | n/a | passes bound to a null pixel shader |
| **ShadowLightShader 2x, AD.p (light only, texture multiplied by a later TEXTURE pass): used when the mesh has no vertex colours and >1 point light (AD3), AD2 only when the glow pass bit is off** | | | | | | | | | | | | |
| SLS2027 | `def7031c62436b5f` | AD.p.hlsl LIGHTS=2 | AD2, AD2_S, AD2_Sb | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** | rare (aiEnabledPasses without bit 2) |
| SLS2028 | `fbf9688aeeb13325` | AD.p.hlsl LIGHTS=2 SI | AD2_G, AD2_SG | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** | rare |
| SLS2029 | `229babaca9b5e66f` | AD.p.hlsl LIGHTS=2 PROJ_SHADOW | AD2_Shp, AD2_SShp, AD2_SbShp | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** | rare |
| SLS2030 | `5c8e5edb0d5bd041` | AD.p.hlsl LIGHTS=2 SI PROJ_SHADOW | AD2_GShp, AD2_SGShp | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** | rare |
| SLS2031 | `cc549554898b5335` | AD.p.hlsl LIGHTS=3 | AD3, AD3_S, AD3_Sb | yes | 1, 2 (c3, c4) | no | no | yes | yes | yes | **OK** |  |
| SLS2032 | `62d140c5d26c26cb` | AD.p.hlsl LIGHTS=3 SI | AD3_G, AD3_SG | yes | 1, 2 (c3, c4) | no | no | no | no | no | **sun shadow missing + point shadow missing** | survey: no point shadows |
| SLS2033 | `fb9f61e0c1fca7cd` | AD.p.hlsl LIGHTS=3 PROJ_SHADOW | AD3_Shp, AD3_SShp, AD3_SbShp | yes | 1, 2 (c3, c4) | no | yes | no | no | no | **sun shadow missing + point shadow missing** | outdoors at night with 2+ lights and the canopy mask |
| SLS2034 | `f8aad53f0152fbdf` | AD.p.hlsl LIGHTS=3 SI PROJ_SHADOW | AD3_GShp, AD3_SGShp | yes | 1, 2 (c3, c4) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| **ShadowLightShader 2x, extra lights and additive specular** | | | | | | | | | | | | |
| SLS2035 | `c68c680608894da4` | DiffusePt.p.hlsl LIGHTS=2 | DIFFUSEPT2 (_S, _Sb) | no | 0, 1 (c2, c3) | no | no | yes | no | yes | **OK** |  |
| SLS2036 | `ec75258975449373` | DiffusePt.p.hlsl LIGHTS=3 | DIFFUSEPT3 (_S, _Sb) | no | 0, 1, 2 (c2-c4) | no | no | yes | no | yes | **OK** |  |
| SLS2037 | `46e2fd838289979a` | Specular.p.hlsl | 2x_SPECULARDIR (_S, _Sb) | yes | - | yes | no | no | no | no | **sun shadow missing** | sun specular of every split specular mesh (spec LOD < 1, points + canopy mask, facegen, no vcol+no glow...). Survey 79 650 |
| SLS2038 | `37d24e168e53be03` | Specular.p.hlsl HAIR | 2x_SPECULARDIR_H (_SH) | yes | - | yes | no | no | no | no | **sun shadow missing** |  |
| SLS2039 | `3287e42207327b3a` | Specular.p.hlsl PROJ_SHADOW | 2x_SPECULARDIR_Shp (_SShp, _SbShp) | yes | - | yes | yes | no | no | no | **sun shadow missing** |  |
| SLS2040 | `44a4a021810422cd` | Specular.p.hlsl PROJ_SHADOW HAIR | 2x_SPECULARDIR_HShp (_SHShp) | yes | - | yes | yes | no | no | no | **sun shadow missing** |  |
| SLS2041 | `a4948475f2659462` | Specular.p.hlsl POINT | 2x_SPECULARPT (_S, _Sb) | no | 0 (c2) | yes | no | no | no | no | **point shadow missing** | one pass per point light; point survey 76 665 (design non-goal so far) |
| SLS2042 | `2d6ac9168f09befd` | Specular.p.hlsl POINT HAIR | 2x_SPECULARPT_H (_SH) | no | 0 (c2) | yes | no | no | no | no | **point shadow missing** |  |
| SLS2043 | `6507630320a10ea8` | EnvMap.p.hlsl | 2x_ENVMAP (_S) | no | - | no | no | no | no | no | **no lights** | env reflection, c1.w only |
| SLS2044 | `6507630320a10ea8` | EnvMap.p.hlsl WINDOW | 2x_ENVMAP_W | no | - | no | no | no | no | no | **no lights** | window env map |
| SLS2045 | `6e226ad6ba08a0c0` | EnvMap.p.hlsl EYE | 2x_ENVMAP_EYE | yes | - | no | no | no | no | no | **sun shadow missing** | eye reflection scaled by the sun colour c2 (minor) |
| SLS2046 | `54ca5e0e92574270` | decal.p.hlsl DECAL MAXDECALS | DECAL | no | - | no | no | no | no | no | **no lights** | decal atlas |
| SLS2047 | `ef9d5edef7f50b97` | decal.p.hlsl DECAL ALPHA MAXDECALS | DECAL_A | no | - | no | no | no | no | no | **no lights** |  |
| **Terrain (land.p, landlighting.p)** | | | | | | | | | | | | |
| SLS2066 | `e4b3988129d509b9` | land.p.hlsl | LANDAD | yes | - | no | no | yes | yes | no | **OK** |  |
| SLS2067 | `7ed80b9a1aa98530` | land.p.hlsl LANDALPHA | LANDAD_A | yes | - | no | no | yes | yes | no | **OK** |  |
| SLS2068 | `cd8c6ebe1c7d28f4` | land.p.hlsl LANDALPHA LANDLO | LANDLO_A | yes | - | no | no | yes | yes | no | **OK** |  |
| SLS2048 | `d68cb3e6a2e887af` | land.p.hlsl PROJ_SHADOW | LANDAD_Shp | yes | - | no | yes | yes | yes | no | **OK** |  |
| SLS2049 | `938efae6b3250190` | land.p.hlsl PROJ_SHADOW LANDALPHA | LANDAD_AShp | yes | - | no | yes | yes | yes | no | **OK** |  |
| SLS2050 | `010c941bc548049b` | landlighting.p.hlsl DIFF PTLIGHT | LAND2xDIFF | no | 0, 1, 2 (c2-c4) | no | no | yes | no | yes | **OK** |  |
| SLS2053 | `e7b0a9f118d02ca4` | landlighting.p.hlsl LANDALPHA DIFF PTLIGHT | LAND2xDIFF_A | no | 0, 1, 2 (c2-c4) | no | no | yes | no | yes | **OK** |  |
| SLS2069 | `8490566190900ef4` | land.p.hlsl SI | LAND_G | no | - | no | no | no | no | no | **no lights** | glow only |
| SLS2070 | `c8dd7a8571aa3c16` | land.p.hlsl LANDALPHA SI | LAND_GA | no | - | no | no | no | no | no | **no lights** | glow only |
| SLS2051 | `28b800cd2d4c8e8d` | landlighting.p.hlsl SPECULAR | LAND2xSPECDIR | yes | - | yes | no | no | no | no | **unused at 2x (sun shadow missing if it drew)** | never emitted by AddLandscapePasses_2x (unused) |
| SLS2054 | `5df22fd4888b50c4` | landlighting.p.hlsl LANDALPHA SPECULAR | LAND2xSPECDIR_A | yes | - | yes | no | no | no | no | **unused at 2x (sun shadow missing if it drew)** | unused |
| SLS2056 | `83aed21cfdd57b89` | landlighting.p.hlsl SPECULAR PROJ_SHADOW | LAND2xSPECDIR_Shp | yes | - | yes | yes | no | no | no | **unused at 2x (sun shadow missing if it drew)** | unused |
| SLS2057 | `577e03ccb1a99fd8` | landlighting.p.hlsl LANDALPHA SPECULAR PROJ_SHADOW | LAND2xSPECDIR_AShp | yes | - | yes | yes | no | no | no | **unused at 2x (sun shadow missing if it drew)** | unused |
| SLS2071 | `a7a7de5c7747ec54` | land.p.hlsl PTLIGHT | LANDDIFF | no | 0 (c2, per light) | no | no | no | no | no | **unused at 2x (point shadow missing if it drew)** | shader level <= 1 only (unused at 2x) |
| SLS2072 | `f0cc6c9ffd3b33a1` | land.p.hlsl LANDALPHA PTLIGHT | LANDDIFF_A | no | 0 (c2, per light) | no | no | no | no | no | **unused at 2x (point shadow missing if it drew)** | shader level <= 1 only (unused at 2x) |
| **ParallaxShader (PAR2xxx, ADTS.p/AD.p/DiffusePt.p/Specular.p + PARALLAX; own pass array, enums *_Px)** | | | | | | | | | | | | |
| PAR2000 | `76cd2b83d9353c50` | ADTS.p PARALLAX | ADT_Px, ADT_SPx | yes | - | no | no | no | no | no | **sun shadow missing** | survey 140 330 draws (most drawn lit shader in Market District) |
| PAR2001 | `5a82c314c119cd92` | ADTS.p PARALLAX SI | ADT_GPx, ADT_SGPx | yes | - | no | no | no | no | no | **sun shadow missing** |  |
| PAR2002 | `314832e2f22f509d` | ADTS.p PARALLAX PROJ_SHADOW | ADT_PxShp, ADT_SPxShp | yes | - | no | yes | no | no | no | **sun shadow missing** |  |
| PAR2003 | `513cabc0dca88d9f` | ADTS.p PARALLAX SI PROJ_SHADOW | ADT_GPxShp, ADT_SGPxShp | yes | - | no | yes | no | no | no | **sun shadow missing** |  |
| PAR2004 | `71ac7420bd56cfe1` | ADTS.p LIGHTS=2 PARALLAX | ADT2_Px, ADT2_SPx | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** | survey: no point shadows |
| PAR2005 | `0b45e75853c8ad18` | ADTS.p LIGHTS=2 PARALLAX SI | ADT2_GPx, ADT2_SGPx | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2006 | `e3ac7d8310d98635` | ADTS.p LIGHTS=2 PARALLAX PROJ_SHADOW | ADT2_PxShp, ADT2_SPxShp | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2007 | `04dc3ccaf76157a3` | ADTS.p LIGHTS=2 PARALLAX SI PROJ_SHADOW | ADT2_GPxShp, ADT2_SGPxShp | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2008 | `3217d594134dc96a` | ADTS.p SPECULAR PARALLAX | ADTS_Px, ADTS_SPx | yes | - | yes | no | no | no | no | **sun shadow missing** | survey: drawn without cascades |
| PAR2009 | `170b2653bc223e9d` | ADTS.p SPECULAR PARALLAX SI | ADTS_GPx, ADTS_SGPx | yes | - | yes | no | no | no | no | **sun shadow missing** |  |
| PAR2010 | `297c0025431bcbd1` | ADTS.p SPECULAR PARALLAX PROJ_SHADOW | ADTS_PxShp, ADTS_SPxShp | yes | - | yes | yes | no | no | no | **sun shadow missing** |  |
| PAR2011 | `e8d77209b86bd7b1` | ADTS.p SPECULAR PARALLAX SI PROJ_SHADOW | ADTS_GPxShp, ADTS_SGPxShp | yes | - | yes | yes | no | no | no | **sun shadow missing** |  |
| PAR2012 | `de96de2ac6baf3b1` | AD LIGHTS=2 PARALLAX | AD2_Px, AD2_SPx | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2013 | `301dad8bf1cf72d7` | AD LIGHTS=2 PARALLAX SI | AD2_GPx, AD2_SGPx | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2014 | `ee3802cbb0f379df` | AD LIGHTS=2 PARALLAX PROJ_SHADOW | AD2_PxShp, AD2_SPxShp | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2015 | `b4cd0da4362eea89` | AD LIGHTS=2 PARALLAX SI PROJ_SHADOW | AD2_GPxShp, AD2_SGPxShp | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2016 | `0d6251c0e468dcf6` | AD LIGHTS=3 PARALLAX | AD3_Px, AD3_SPx | yes | 1, 2 (c3, c4) | no | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2017 | `e4eed81ac32622a1` | AD LIGHTS=3 PARALLAX SI | AD3_GPx, AD3_SGPx | yes | 1, 2 (c3, c4) | no | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2018 | `0612fbdba15ac08c` | AD LIGHTS=3 PARALLAX PROJ_SHADOW | AD3_PxShp, AD3_SPxShp | yes | 1, 2 (c3, c4) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2019 | `b6fa919c1830aed7` | AD LIGHTS=3 PARALLAX SI PROJ_SHADOW | AD3_GPxShp, AD3_SGPxShp | yes | 1, 2 (c3, c4) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2020 | `a2c43f939c56c808` | DiffusePt LIGHTS=2 PARALLAX | DIFFUSEPT2_Px (_SPx) | no | 0, 1 (c2, c3) | no | no | no | no | no | **point shadow missing** |  |
| PAR2021 | `6067a74a3872c144` | DiffusePt LIGHTS=3 PARALLAX | DIFFUSEPT3_Px (_SPx) | no | 0, 1, 2 (c2-c4) | no | no | no | no | no | **point shadow missing** |  |
| PAR2022 | `6ca8cca14ff55107` | Texture PARALLAX | TEXTURE_Px (_SPx) | no | - | no | no | no | no | no | **no lights** |  |
| PAR2023 | `3fe246c967868e58` | Specular PARALLAX | 2x_SPECULARDIR_Px (_SPx) | yes | - | yes | no | no | no | no | **sun shadow missing** | survey: drawn without cascades |
| PAR2024 | `82096e3c81655cd4` | Specular PARALLAX PROJ_SHADOW | 2x_SPECULARDIR_PxShp (_SPxShp) | yes | - | yes | yes | no | no | no | **sun shadow missing** |  |
| PAR2025 | `074f6deb6e152b3d` | Specular POINT PARALLAX | 2x_SPECULARPT_Px (_SPx) | no | 0 (c2) | yes | no | no | no | no | **point shadow missing** | survey: no point shadows |
| PAR2026 | `01e41d76464d4038` | ADTS.p SPECULAR LIGHTS=2 PARALLAX | ADTS2_Px (_SPx) | yes | 1 (c3) | yes | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2027 | `588356b4359f8bf4` | ADTS.p SPECULAR LIGHTS=2 PARALLAX SI | ADTS2_GPx (_SGPx) | yes | 1 (c3) | yes | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| PAR2028 | `fedd1ee85e5e0f12` | ADTS.p SPECULAR LIGHTS=2 PARALLAX PROJ_SHADOW | ADTS2_PxShp (_SPxShp) | yes | 1 (c3) | yes | yes | no | no | no | **sun shadow missing + point shadow missing** | never built by GetRenderPasses_2x (point + mask splits) |
| PAR2029 | `6b576b040712d9b6` | ADTS.p SPECULAR LIGHTS=2 PARALLAX SI PROJ_SHADOW | ADTS2_GPxShp (_SGPxShp) | yes | 1 (c3) | yes | yes | no | no | no | **sun shadow missing + point shadow missing** | never built (point + mask splits) |
| **SkinShader (FaceGen heads; FACEGENBLEND, s2/s3 facegen maps; enums *_Fg)** | | | | | | | | | | | | |
| SKIN2000 | `8c8d137b0cee5138` | ADTS.p FACEGENBLEND | ADT_Fg, ADT_SFg | yes | - | no | no | no | no | no | **sun shadow missing** | survey 63 082 draws |
| SKIN2001 | `aaa596b79ab403c1` | ADTS.p FACEGENBLEND PROJ_SHADOW | ADT_FgShp, ADT_SFgShp | yes | - | no | yes | no | no | no | **sun shadow missing** |  |
| SKIN2002 | `fef80e95bae8a9da` | ADTS.p LIGHTS=2 FACEGENBLEND | ADT2_Fg, ADT2_SFg | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** | survey: no point shadows |
| SKIN2003 | `5280c836b7bd0cb2` | ADTS.p LIGHTS=2 FACEGENBLEND PROJ_SHADOW | ADT2_FgShp, ADT2_SFgShp | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| SKIN2004 | `eebc3d78810532bb` | AD.p LIGHTS=2 FACEGENBLEND | AD2_Fg, AD2_SFg | yes | 1 (c3) | no | no | no | no | no | **sun shadow missing + point shadow missing** | rare |
| SKIN2005 | `3681c3ada211c515` | AD.p LIGHTS=2 FACEGENBLEND PROJ_SHADOW | AD2_FgShp, AD2_SFgShp | yes | 1 (c3) | no | yes | no | no | no | **sun shadow missing + point shadow missing** | rare |
| SKIN2006 | `ce6c638b4d8bb754` | AD.p LIGHTS=3 FACEGENBLEND | AD3_Fg, AD3_SFg | yes | 1, 2 (c3, c4) | no | no | no | no | no | **sun shadow missing + point shadow missing** | survey: no point shadows |
| SKIN2007 | `a7c3b195082d2b41` | AD.p LIGHTS=3 FACEGENBLEND PROJ_SHADOW | AD3_FgShp, AD3_SFgShp | yes | 1, 2 (c3, c4) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| SKIN2008 | `5e6f3a9596dd4561` | DiffusePt.p LIGHTS=2 FACEGENBLEND | DIFFUSEPT2_Fg (_SFg) | no | 0, 1 (c2, c3) | no | no | no | no | no | **point shadow missing** | survey: no point shadows |
| SKIN2009 | `920c33605076274f` | DiffusePt.p LIGHTS=3 FACEGENBLEND | DIFFUSEPT3_Fg (_SFg) | no | 0, 1, 2 (c2-c4) | no | no | no | no | no | **point shadow missing** |  |
| **HairShader (hair/2x/hair.p.hlsl; HAIR2000-2002 are one bytecode)** | | | | | | | | | | | | |
| HAIR2000 | `098721a5e35acd78` | hair.p TEX DIR (POINT=1/2 give the same code) | HairShader pass 0xE0/0xE1 (pPixel[0..2]) | yes | primary light only (c2; a point when it outshines the sun), other lights per vertex (v0) | no | no | no | no | no | **sun shadow missing + point shadow missing** | also HAIR2001/HAIR2002 (same hash); sun via c2, s3 = Lighting30 target lookup |
| **SpeedTree** | | | | | | | | | | | | |
| STB1000-1009 | (ps_1_3) | lighting/1x/p base/ambDiffDirTexture/ambDiffDirAndPt/diffuseDir/diffusePt/specularDir/specularPt + TREE | *_Sb 1x passes (shader level <= 1; at 2x the branch 2x passes use the SLS2 shaders above via GetShadowLightPixelShader) | | | | | no | no | no | n/a at 2x | branch 2x mapping: ADT_Sb->SLS2000, ADT_SbShp->2003, ADT2_Sb->2009, ADT2_SbShp->2012, ADTS_Sb->2015, ADTS_SbShp->2018, ADTS2_Sb->2021, AD2/AD3_Sb->2027/2031, Shp->2029/2033, DIFFUSEPT2/3_Sb->2035/2036, SPECULARDIR_Sb->2037, _SbShp->2039, SPECULARPT_Sb->2041 |
| STFROND2000 | `b6e88d20e74deaa4` | speedtree/frond.p | frond passes (GetRenderPasses_1x path) | yes | per vertex (frond.v PT) | no | no | no | no | no | **sun shadow missing + point shadow missing** | light summed per vertex: v0 + c0.x*v1; no per-light term in the PS |
| STFROND2001 | `e23de19ca48bb8aa` | speedtree/frond.p FOG | frond passes, fogged | yes | per vertex | no | no | no | no | no | **sun shadow missing + point shadow missing** |  |
| STLEAF2000 | `f4b781a1654e734f` | speedtree/leaf.p | leaf passes (GetRenderPasses_1x path) | yes | per vertex (leaf.v PT) | no | no | no | no | no | **sun shadow missing + point shadow missing** | lit colour in t1 from the VS; survey: drawn without cascades |
| STLEAF2001 | `4aa850c96b01adfe` | speedtree/leaf.p FOG | leaf passes, fogged | yes | per vertex | no | no | no | no | no | **sun shadow missing + point shadow missing** | survey: drawn without cascades |
| **TallGrass / DistantLOD (lighting per vertex: t5 the sun term, t4 ambient; GRASS2004 multiplies t5 alone by the canopy mask)** | | | | | | | | | | | | |
| GRASS2002 | `5a869f345767f3bb` | tallgrass highDetail.p PS_2_0 | grass, no point light | yes | - | no | no | no | no | no | **sun shadow missing** | same bytecode as DISTLOD2001 |
| GRASS2003 | `fd500668ee8be151` | tallgrass highDetail_1pt.p PS_2_0 | grass, one point light | yes | 0 (0.4*c2*attenuation, s1) | no | no | no | no | no | **sun shadow missing + point shadow missing** | grass is a design non-goal for point shadows |
| GRASS2004 | `0ffc6eb05bde5e18` | tallgrass highDetail.p PS_2_0 PROJ_SHADOW | grass, canopy mask | yes | - | no | yes | no | no | no | **sun shadow missing** |  |
| GRASS2005 | `6ccc167a99fa2694` | tallgrass highDetail_1pt.p PS_2_0 PROJ_SHADOW | grass, point + canopy mask | yes | 0 (c2) | no | yes | no | no | no | **sun shadow missing + point shadow missing** |  |
| GRASS2006 | `c0ba1214f392c69c` | tallgrass highDetail.p PS_2_0 SHADOWMAP DEPTHBIAS=-0.7 SAMPLE/PASSES | grass receiving projected actor shadows | yes | - | no | no | no | no | no | **sun shadow missing** | GRASS2007/2008 same hash; actor shadows are forced off outdoors with the sun cascades |
| DISTLOD2001 | `5a869f345767f3bb` | tallgrass highDetail.p PS_2_0 (DistantLOD.v) | distant LOD | yes | - | no | no | no | no | no | **sun shadow missing** | same bytecode as GRASS2002: one hash entry would replace both |
| **Water, sky, particles (brief)** | | | | | | | | | | | | |
| WATER000 | `9a8b3ecb02535001` | water.p DEPTH | water surface | yes | - | yes | no | yes | no | no | **sun shadow missing** | sun glint gated by the game sun visibility c2.w only; replaced (kWaterPS) without SUN_SHADOWS. Also WATER001/007 (replaced), WATER002-015 (translated) |
| SKY | `2178e0f97b59baaf` | - | sky / effects | no | - | no | no | no | no | no | **no lights** |  |
| SKYTEX | `f2e403db5ddd5ab0` | - | sky / effects | no | - | no | no | no | no | no | **no lights** |  |
| SKYSICLOUDS | `999ee2a70b90be6d` | - | sky / effects | no | - | no | no | no | no | no | **no lights** |  |
| PARTICLE | `75d127cc7e90db87` | - | sky / effects | no | - | no | no | no | no | no | **no lights** |  |
| PRECIP000 | `197a4d8a6adff61c` | - | sky / effects | no | - | no | no | no | no | no | **no lights** |  |
| GDECAL | `05fcc6fe70141028` | - | sky / effects | no | - | no | no | no | no | no | **no lights** |  |
| BOLT | `60891b6f9500ccab` | - | sky / effects | no | - | no | no | no | no | no | **no lights** |  |
| REFRACT2000 | `a13ae22ade26c942` | - | sky / effects | no | - | no | no | no | no | no | **no lights** |  |

## Not listed

- SLS1000-1046 (40 ps_2_0 entries of the 1x family): at shader level >= 2 only the 1x helper passes use them (z-only for fading alphas, ambient when the light passes are off, fog, LOD render normals, texture multiply); the lit 1x passes (AMBDIFFTEX, DIFFUSEDIR/PT, SPECULARDIR/PT 1x) are reached only at shader level <= 1, and AddDiffusePass_1x in GetRenderPasses_2x only when the base pass bit is off.
- Depth/shadow-map/normals/local-map/texture-effect shaders: SLS2058-2065, SLS2073-2075, SimpleShadow SLS2076-2081 (projected actor shadow receivers, multiplicative, no lights), HDR/ISBLUR/ISHIT/COPY/NIGHTEYE/MAP/MENUBG/DEBUG, WATERDISPLACE/WATERHMAP.
- Lighting30Shader: no entries in package 010.
