// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileImage.cpp).
#include "TESShared/FileIO/FileFinder.h"
#ifdef XENON
#include "Oblivion/Misc/XFileCache.h"
#endif
#include "BSShared/BSAssert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include <mbstring.h>
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileImage.h"
#include "TESShared/BSScissorTriShape.h"
#include "Types.h"
#ifdef VIBLIVION_SDL
#include "Oblivion/Interface/GamepadUI.h"
#endif
extern void (Error)(const char* format, ...);

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00581980 XB1.2.1 0x822E1128 PC1.2 0x005818D0 PC1.1 0x00573D40 PC1.0 0x00578A00 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00590F80 XB1.2.1 0x822F1EB8 PC1.2 0x00590EE0 PC1.1 0x00584210 PC1.0 0x005843D0 XB1.0 ?.
void TileImage::Init(Tile* apParent, const char* apName, Tile* apReplacedTile)
{
    Tile::Init(apParent, apName, apReplacedTile);
    Set(Tile::eRed, 255.0f);
    Set(Tile::eGreen, 255.0f);
    Set(Tile::eBlue, 255.0f);
    Set(Tile::eAlpha, 255.0f);
    fScale = 1.0f;
    spTexture = 0;
    bIsScissor = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00591030 XB1.2.1 0x822F1F98 PC1.2 0x00590F90 PC1.1 0x00583EE0 PC1.0 0x005840A0 XB1.0 ?.
void TileImage::ConvertToActualFilename(const char* apFilename, float& afScale, float afZoom, char* axOut)
{
    char pfilestring[0x104];
    char pname50[0x104];
    char pname80[0x104];
    if (!apFilename || !*apFilename || *apFilename == ' ')
        return;
    char pmessage[0x100] = "";
    strncpy(pfilestring, apFilename, 0x103);
    if (strstr(pfilestring, "Data") == pfilestring)
        sprintf(pmessage, "%s", apFilename);
    else if (strstr(pfilestring, "\\Textures") == pfilestring)
        sprintf(pmessage, "Data%s", apFilename);
    else if (strstr(pfilestring, "Textures") == pfilestring)
        sprintf(pmessage, "Data\\%s", apFilename);
    else if (strstr(pfilestring, "\\Menus") == pfilestring)
        sprintf(pmessage, "Data\\Textures%s", apFilename);
    else if (strstr(pfilestring, "Menus") == pfilestring)
        sprintf(pmessage, "Data\\Textures\\%s", apFilename);
    else if (strstr(pfilestring, "\\") == pfilestring)
        sprintf(pmessage, "Data\\Textures\\Menus%s", apFilename);
    else
        sprintf(pmessage, "Data\\Textures\\Menus\\%s", apFilename);
    char* pname = strstr(pmessage, "\\Menus\\");
    if (pname && (pname += 7) != 0)
    {
        sprintf(pname80, "Data\\Textures\\Menus80\\%s", pname);
        sprintf(pname50, "Data\\Textures\\Menus50\\%s", pname);
    }
    else
    {
        strcpy(pname80, pmessage);
        strcpy(pname50, pmessage);
    }
    float fHeight = (float)Renderer::GetScreenHeight();
    float aspect = (float)(fHeight / InterfaceManager::GetScreenHeight());
    char* pfile = pmessage;
    afScale = 1.0f;
    if (aspect <= 0.5f)
    {
        pfile = pname50;
        afScale = 0.5f;
    }
    else if (aspect <= 0.8f && afZoom >= 0.0f)
    {
        pfile = pname80;
        afScale = 0.8f;
    }
    if (FileFinder::pFinder->Exist(pfile, 0, 0, 0xFFFFFFFF))
        strcpy(axOut, pfile);
    else if (pfile != pmessage && FileFinder::pFinder->Exist(pmessage, 0, 0, 0xFFFFFFFF))
    {
        afScale = 1.0f;
        strcpy(axOut, pmessage);
    }
}

// Loads a tile texture, sharing it through the texture palette.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00591360 XB1.2.1 0x822F24D0 PC1.2 0x005912C0 PC1.1 0x00584840 PC1.0 0x00584A30 XB1.0 ?.
NiPointer<NiTexture> TileImage::AddToTesTextures(const char* apFilename, BSStringT<char> axName, float& afScale, float afZoom, NiPointer<NiTexture> apDataImage)
{
    BSTexturePalette* ppal = spTexturePalette;
    NiPointer<NiTexture> pimage;
    if (!apDataImage)
    {
#ifdef VIBLIVION_SDL  // the controller in use's own button art, shipped beside the binary
        char acGlyph[MAX_PATH];   // FileFinder's buffers
        if (GamepadUI::GlyphTexture(apFilename, acGlyph, sizeof(acGlyph)))
        {
            if (ppal)
                pimage = ppal->GetTexture(acGlyph, 0);
            if (!pimage && FileFinder::pFinder->Exist(acGlyph, 0, 0, 0xFFFFFFFF))
            {
                pimage = NiSourceTexture::Create(acGlyph, NiSourceTexture::ms_kDefaultPrefs, true);
                if (pimage && ppal)
                    ppal->SetTexture(acGlyph, pimage);
            }
            if (pimage)
            {
                afScale = 1.0f;
                return pimage;
            }
        }
#endif
        char pfname[0x104] = "";
        TileImage::ConvertToActualFilename(apFilename, afScale, afZoom, pfname);
        if (pfname[0])
        {
            if (ppal)
                pimage = ppal->GetTexture(pfname, 0);
            if (!ppal || !pimage)
            {
#ifdef XENON // loading the texture reads the DVD
                XFileCachePause kPause;
#endif
                if (FileFinder::pFinder->Exist(pfname, 0, 0, 0xFFFFFFFF))
                {
                    pimage = NiSourceTexture::Create(pfname, NiSourceTexture::ms_kDefaultPrefs, true);
                    if (!pimage)
                    {
                        Error("*** ERROR: Could not create ptexture '%s'!", pfname);
                        return 0;
                    }
                    if (ppal && !_mbsstr((const unsigned char*)pfname, (const unsigned char*)"oading\\load_"))
                        ppal->SetTexture(pfname, pimage);
                    return pimage;
                }
            }
        }
    }
    else
        pimage = apDataImage;
    return pimage;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00591600 XB1.2.1 0x822F26F8 PC1.2 0x00591560 PC1.1 0x00584360 PC1.0 0x00584520 XB1.0 ?.
NiNode* TileImage::MakeNode()
{
    NiNode* apParent = GetParentModel();
    NiPointer<NiTriShape> pbar;
    NiPoint3* pvertices = (NiPoint3*)operator new(sizeof(NiPoint3) * 4);
    NiPoint2* ptextures = (NiPoint2*)operator new(sizeof(NiPoint2) * 4);
    UInt16* pvert_order = (UInt16*)operator new(sizeof(UInt16) * 6);
    BS_ASSERT_LINE(pvertices, "C:\\Projects\\tes4\\Oblivion\\Interface\\TileImage.cpp", 343);
    NiPoint3 corner0( 0.0f, 0.0f, 0.0f );
    pvertices[0] = corner0;
    NiPoint3 corner1( 0.0f, 0.0f, -1.0f );
    pvertices[1] = corner1;
    NiPoint3 corner2( 1.0f, 0.0f, 0.0f );
    pvertices[2] = corner2;
    NiPoint3 corner3( 1.0f, 0.0f, -1.0f );
    pvertices[3] = corner3;
    pvert_order[0] = 0;
    pvert_order[1] = 1;
    pvert_order[2] = 2;
    pvert_order[3] = 2;
    pvert_order[4] = 1;
    pvert_order[5] = 3;
    BS_ASSERT_LINE(ptextures, "C:\\Projects\\tes4\\Oblivion\\Interface\\TileImage.cpp", 356);
    NiPoint2 uv0( 0.0f, 0.0f );
    ptextures[0] = uv0;
    NiPoint2 uv1( 0.0f, 1.0f );
    ptextures[1] = uv1;
    NiPoint2 uv2( 1.0f, 0.0f );
    ptextures[2] = uv2;
    NiPoint2 uv3( 1.0f, 1.0f );
    ptextures[3] = uv3;
    if (GetFloat(Tile::eClips) == 2.0f)
    {
        pbar = new BSScissorTriShape(4, pvertices, 0, 0, ptextures, 1, NiGeometryData::NBT_METHOD_NONE, 2, pvert_order, 0, 0, (SInt32)InterfaceManager::GetScreenWidth(), (SInt32)InterfaceManager::GetScreenHeight());
        bIsScissor = true;
    }
    else
    {
        pbar = new NiTriShape(4, pvertices, 0, 0, ptextures, 1, NiGeometryData::NBT_METHOD_NONE, 2, pvert_order);
        bIsScissor = false;
    }
    NiTexturingProperty* ptexture_property = new NiTexturingProperty;
    ptexture_property->SetBaseTexture(0);
    if (GetFloat(Tile::eTile) == 2.0f)
        ptexture_property->SetBaseClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
    else
        ptexture_property->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    ptexture_property->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
    pbar->AttachProperty(ptexture_property);
    NiMaterialProperty* pmaterial = new NiMaterialProperty;
    pmaterial->SetAlpha(0.0f);
    pmaterial->SetEmittance(NiColor(1.0f, 1.0f, 1.0f));
    pbar->AttachProperty(pmaterial);
    pModel = new NiNode(0);
    pModel->AttachChild(pbar, true);
    if (!apParent)
        apParent = InterfaceManager::Instance(false, true)->GetInterfaceRoot();
    apParent->AttachChild(pModel, true);
    pModel->SetName(xName.m_data);
    pModel->AttachProperty(InterfaceManager::Instance(false, true)->GetAlphaProp());
    pModel->UpdateEffects();
    pModel->UpdateProperties();
    InterfaceManager::Instance(false, true)->bNeedToUpdate = 1;
    pModel->AddExtraData(new Tile::Extra(this, pModel));
    FinalPostParse(0xFAB, GetFloat(Tile::eDepth), 0);
    if (GetFloat(Tile::eClips) == 2.0f)
        bfNeedsUpdate |= 0x200;
    bfNeedsUpdate |= 0x3D;
    return pModel;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00590F30 XB1.2.1 0x822F2E70 PC1.2 0x00590E90 PC1.1 0x005841C0 PC1.0 0x00584380 XB1.0 ?.
Tile* TileImage::PostParse(SInt32 aiTrait, float afValue, const char* axString)
{
    if ((aiTrait == 0xFAD || aiTrait == 0xFAC) && !(bfNeedsUpdate & 1))
        bfNeedsUpdate |= 1;
    if ((aiTrait == 0xFCB || aiTrait == 0xFCA) && !(bfNeedsUpdate & 0x10))
        bfNeedsUpdate |= 0x10;
    return 0;
}

// FUNCTION PC1.2.1 0x00581810 XB1.2.1 0x822E0DF8 PC1.2 0x00581760 PC1.1 0x00573C70 PC1.0 0x00573ED0 XB1.0 ?.
TileImage::TileImage()
{
    fScale = 1.0f;
    spTexture = 0;
    bIsScissor = false;
}

// FUNCTION PC1.2.1 0x005818F0 XB1.2.1 ? PC1.2 0x00581840 PC1.1 0x00573D60 PC1.0 0x00573FC0 XB1.0 ?.
TileImage::~TileImage()
{
    if (!bReleased)
        Release();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00591A80 XB1.2.1 0x822F2ED8 PC1.2 0x005919E0 PC1.1 0x005842B0 PC1.0 0x00584470 XB1.0 ?.
void TileImage::SetSourceTexture(NiPointer<NiTexture> apTexture)
{
    Set(Tile::eFilename, "");
    spTexture = apTexture;
    bfNeedsUpdate |= 0x30;
}
