# Sets the user's Oblivion.ini to max quality, fullscreen with vsync. Backs it up once to Oblivion.ini.pre-ultra.
# usage: python -I apply_ultra.py [--res WxH] [--hz N]   (default: current desktop mode)
import argparse, ctypes, os, shutil, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from test_ini import INI, set_key



def desktop_mode():
    class DEVMODE(ctypes.Structure):
        _fields_ = [('name', ctypes.c_wchar * 32), ('spec', ctypes.c_ushort), ('drv', ctypes.c_ushort),
                    ('size', ctypes.c_ushort), ('extra', ctypes.c_ushort), ('fields', ctypes.c_ulong),
                    ('pos', ctypes.c_long * 2), ('orient', ctypes.c_ulong), ('fixed', ctypes.c_ulong),
                    ('color', ctypes.c_short * 5), ('form', ctypes.c_wchar * 32), ('logpix', ctypes.c_ushort),
                    ('bpp', ctypes.c_ulong), ('w', ctypes.c_ulong), ('h', ctypes.c_ulong), ('flags', ctypes.c_ulong),
                    ('hz', ctypes.c_ulong)]
    dm = DEVMODE()
    dm.size = ctypes.sizeof(DEVMODE)
    ctypes.windll.user32.EnumDisplaySettingsW(None, -1, ctypes.byref(dm))   # ENUM_CURRENT_SETTINGS
    return dm.w, dm.h, dm.hz


ap = argparse.ArgumentParser()
ap.add_argument('--res')
ap.add_argument('--hz', type=int)
a = ap.parse_args()
w, h, hz = desktop_mode()
if a.res:
    w, h = (int(x) for x in a.res.lower().split('x'))
hz = a.hz or hz

SETTINGS = [
    # fullscreen, vsync
    ('Display', 'bFull Screen', '1'), ('Display', 'iSize W', str(w)), ('Display', 'iSize H', str(h)),
    ('Display', 'iPresentInterval', '1'), ('Display', 'iRefreshRate', str(hz)),
    # textures: full resolution
    ('Display', 'iTexMipMapSkip', '0'), ('Display', 'iTexMipMapMinimum', '0'),
    # shadows (self-shadowing stays off: it stripes faces and armour)
    ('Display', 'bDoActorShadows', '1'), ('Display', 'iActorShadowCountExt', '10'),
    ('Display', 'iActorShadowCountInt', '10'), ('Display', 'bShadowsOnGrass', '1'),
    ('Display', 'bDoCanopyShadowPass', '1'), ('Display', 'iShadowFilter', '2'),
    ('Display', 'iShadowMapResolution', '1024'),
    # misc detail
    ('Display', 'bDynamicWindowReflections', '1'), ('Display', 'bDecalsOnSkinnedGeometry', '1'),
    ('Display', 'iMaxDecalsPerFrame', '50'), ('Display', 'fDecalLifetime', '20.0000'),
    ('Display', 'bDoSpecularPass', '1'), ('Display', 'bDoTexturePass', '1'), ('Display', 'bUseRefractionShader', '1'),
    # HDR on, bloom off (HDR disables MSAA, so AA stays 0)
    ('BlurShaderHDR', 'bDoHighDynamicRange', '1'), ('BlurShader', 'bUseBlurShader', '0'), ('Display', 'iMultiSample', '0'),
    # HDR blur target is 512x512 here (retail 256): double the blur to keep the glow size
    ('BlurShaderHDR', 'fBlurRadius', '7.0000'), ('BlurShaderHDR', 'iNumBlurpasses', '3'),
    ('BlurShaderHDRInterior', 'fBlurRadius', '7.0000'), ('BlurShaderHDRInterior', 'iNumBlurpasses', '3'),
    # draw distances: options-menu maximums
    ('Grass', 'fGrassEndDistance', '8000.0000'), ('Grass', 'fGrassStartFadeDistance', '7000.0000'),
    ('LOD', 'fLODMultTrees', '4.0000'), ('LOD', 'fTreeLODMax', '4.0000'),  # free (harness: 1% low 198 fps)
    ('LOD', 'bDisplayLODLand', '1'), ('LOD', 'bDisplayLODBuildings', '1'), ('LOD', 'bDisplayLODTrees', '1'),
    ('SpeedTree', 'bForceFullLOD', '1'),
    # max LOD (200-350 fps uncapped). Grid stays 5x5: 7x7 is CPU-bound at ~130-155 fps. Distant LOD fades at 174k
    # units, inside the 283,840 far plane. *LODMax keys stop the Video menu clamping the fade multipliers.
    ('General', 'uGridDistantCount', '40'), ('General', 'uGridDistantTreeRange', '40'),
    ('General', 'iPreloadSizeLimit', '262144000'),
    # streaming stutter: 2 ms per-frame asset post-process budget (default 5)
    ('BackgroundLoad', 'iPostProcessMilliseconds', '2'),
    ('LOD', 'fLODFadeOutMultActors', '50.0000'), ('LOD', 'fLODFadeOutMultItems', '50.0000'),
    ('LOD', 'fLODFadeOutMultObjects', '50.0000'), ('LOD', 'fActorLODMax', '50.0000'),
    ('LOD', 'fItemLODMax', '50.0000'), ('LOD', 'fObjectLODMax', '50.0000'),
    # water: all reflections, high-res, ripples
    ('Water', 'bUseWaterReflections', '1'), ('Water', 'bUseWaterReflectionsMisc', '1'),
    ('Water', 'bUseWaterReflectionsStatics', '1'), ('Water', 'bUseWaterReflectionsTrees', '1'),
    ('Water', 'bUseWaterReflectionsActors', '1'), ('Water', 'bUseWaterHiRes', '1'),
    ('Water', 'bUseWaterDisplacements', '1'), ('Water', 'bUseWaterDepth', '1'),
]

backup = INI + '.pre-ultra'
if not os.path.exists(backup):
    shutil.copy2(INI, backup)
text = open(INI, 'rb').read().decode('latin-1').replace('\r\n', '\n').replace('\n', '\r\n')
for section, key, value in SETTINGS:
    text = set_key(text, section, key, value)
open(INI, 'wb').write(text.encode('latin-1'))
print(f'applied {len(SETTINGS)} settings; backup at {backup}')
