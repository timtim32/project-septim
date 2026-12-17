// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/OptionsMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/AudioMenu.h"
#include "Oblivion/Interface/Menus/ControlsMenu.h"
#include "Oblivion/Interface/Menus/GameplayMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include "Types.h"
#ifdef VIBLIVION
#include "TESShared/FileIO/FileFinder.h"
#include <regex>
#include <string>
#endif
#ifdef XENON
#include "Oblivion/Interface/Menus/DownloadsMenu.h"
#include "Oblivion/Misc/XGamerProfile.h"
#endif

// FUNCTION PC1.2.1 0x005BD650 XB1.2.1 0x82335AB8 PC1.2 0x005BD520 PC1.1 0x005AEAD0 PC1.0 0x005AEDE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005BD580 XB1.2.1 ? PC1.2 0x005BD450 PC1.1 0x005AE9F0 PC1.0 0x005AED00 XB1.0 ?.
OptionsMenu::OptionsMenu()
{
    pDownloadsButton = 0;
    pControlsButton = 0;
    pAudioButton = 0;
    pVideoButton = 0;
    pGamePlayButton = 0;
    pReturnButton = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD680 XB1.2.1 0x82335B20 PC1.2 0x005BD550 PC1.1 0x005AEAF0 PC1.0 0x005AEE00 XB1.0 ?.
#ifdef VIBLIVION
// The Game Feel button (openspec: gameplay-settings-menu): options_menu.xml with a copy of the Video button right
// under it (id 10, "Game Feel"), the buttons below it one place down, the pad's up/down chain through it, the list's
// count and the background one button taller. A mod's menu of the same shape (DarNified UI) takes it the same way;
// "" when the file has no Video button rect, and the menu then loads as it is, without the button.
static std::string WithGameFeelButton(const std::string& akText)
{
    std::string s = akText;
    size_t a = s.find("<rect name=\"options_video_button\">");
    if (a == std::string::npos)
        return "";
    size_t b = a, iDepth = 0;
    for (size_t p = a; p < s.size(); p++)   // the matching </rect>
    {
        if (!s.compare(p, 5, "<rect"))
            iDepth++;
        else if (!s.compare(p, 7, "</rect>") && --iDepth == 0)
        {
            b = p + 7;
            break;
        }
    }
    if (b == a)
        return "";
    std::string kVideo = s.substr(a, b - a);
    std::smatch m;
    static const std::regex kIndex("<listindex>\\s*(\\d+)\\s*</listindex>");
    static const std::regex kDown("<xdown>\\s*<ref src=\"([a-z_]+)\"");
    if (!std::regex_search(kVideo, m, kIndex))
        return "";
    int iVideo = atoi(m[1].str().c_str());
    std::string kBelow = std::regex_search(kVideo, m, kDown) ? m[1].str() : "";
    std::string kButton = kVideo;
    kButton = std::regex_replace(kButton, std::regex("options_video_button"), "options_gamefeel_button");
    kButton = std::regex_replace(kButton, std::regex("<id>\\s*6\\s*</id>"), "<id> 10 </id>");
    kButton = std::regex_replace(kButton, std::regex("<string>.*?</string>"), "<string> Game Feel </string>");
    kButton = std::regex_replace(kButton, kIndex, "<listindex>" + std::to_string(iVideo + 1) + "</listindex>");
    kButton = std::regex_replace(kButton, std::regex("<xup>\\s*<ref src=\"[a-z_]+\""),
        "<xup> <ref src=\"options_video_button\"");
    if (!kBelow.empty())
        kVideo = std::regex_replace(kVideo, kDown, "<xdown> <ref src=\"options_gamefeel_button\"");
    // The buttons below Video move one place down; the one under it points up to Game Feel.
    std::string kRest = s.substr(0, a) + "\x01" + s.substr(b);
    static const std::regex kRect("<rect name=\"(options_[a-z]+_button)\">");
    std::string kOut;
    size_t uiPos = 0;
    for (std::sregex_iterator it(kRest.begin(), kRest.end(), kRect), end; it != end; ++it)
    {
        size_t uiStart = (size_t)it->position(0), uiEnd = kRest.find("</rect>", uiStart);
        if (uiEnd == std::string::npos)
            return "";
        std::string kBlock = kRest.substr(uiStart, uiEnd - uiStart);
        if (std::regex_search(kBlock, m, kIndex) && atoi(m[1].str().c_str()) > iVideo)
            kBlock = std::regex_replace(kBlock, kIndex, "<listindex>" + std::to_string(atoi(m[1].str().c_str()) + 1)
                + "</listindex>");
        if ((*it)[1].str() == kBelow)
            kBlock = std::regex_replace(kBlock, std::regex("<xup>\\s*<ref src=\"options_video_button\""),
                "<xup> <ref src=\"options_gamefeel_button\"");
        kOut += kRest.substr(uiPos, uiStart - uiPos) + kBlock;
        uiPos = uiEnd;
    }
    kOut += kRest.substr(uiPos);
    size_t uiMark = kOut.find('\x01');
    kOut.replace(uiMark, 1, kVideo + "\n\t\t" + kButton);
    // The visible count in _top_button_y, and the background one button taller.
    size_t uiTop = kOut.find("<_top_button_y>"), uiMult = uiTop == std::string::npos ? uiTop : kOut.find("<mult>", uiTop);
    if (uiMult == std::string::npos || !std::regex_search(kOut.cbegin() + uiMult, kOut.cend(), m, std::regex("<copy>\\s*(\\d+)\\s*</copy>")))
        return "";
    size_t uiCount = uiMult + (size_t)m.position(0);
    kOut.replace(uiCount, (size_t)m.length(0), "<copy>" + std::to_string(atoi(m[1].str().c_str()) + 1) + "</copy>");
    size_t uiBack = kOut.find("<rect name=\"options_background\">");
    size_t uiUser1 = uiBack == std::string::npos ? uiBack : kOut.find("<user1>", uiBack);
    size_t uiCopyEnd = uiUser1 == std::string::npos ? uiUser1 : kOut.find("</copy>", uiUser1);
    if (uiCopyEnd == std::string::npos)
        return "";
    kOut.insert(uiCopyEnd + 7, "\n\t\t\t<add src=\"OptionsMenu\" trait=\"_button_rect_height\"/>");
    return kOut;
}

static std::string ReadMenuText(const char* apPath)
{
    BSFile* pFile = FileFinder::GetBSFile(apPath, NiFile::READ_ONLY, 0x2800, 4);
    if (!pFile || !*pFile)
    {
        if (pFile)
            delete pFile;
        return "";
    }
    UInt32 uiSize = pFile->GetSize();
    std::string kText(uiSize, '\0');
    unsigned int uiRead = 1;
    pFile->BinaryRead(&kText[0], uiSize, &uiRead, 1);
    delete pFile;
    kText.resize(strlen(kText.c_str()));
    return kText;
}

bool OptionsMenu::bGameFeelButton = false;
#endif

bool OptionsMenu::Create()
{
    Tile* old = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
    if (old)
        delete old;
    InterfaceManager* mgr = InterfaceManager::Instance(false, true);
    float depth = Tile::GetMaximumDepth();
#ifdef VIBLIVION
    static const char kacPath[] = "Data\\Menus\\Options\\options_menu.xml";
    std::string kPort = WithGameFeelButton(ReadMenuText(kacPath));
    // The same file name, so the button prefabs keep their PC look (GamepadUI's PC layout list).
    Tile* tile = kPort.empty() ? 0 : mgr->GetMenusRoot()->ReadXMLText(kacPath, kPort.c_str());
    bGameFeelButton = tile != 0;
    if (!tile)
        tile = mgr->GetMenusRoot()->ReadFile(kacPath);
    if (!tile)
        return false;
#else
    Tile* tile = mgr->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\options_menu.xml");
#endif
    Menu* base = tile->GetMenu();
    if (!base)
        return false;
    if (base->GetClass() == 0x3F7)
    {
        base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
        OptionsMenu* menu = dynamic_cast<OptionsMenu*>(base);
        if (!menu->IsWellFormedMenu())
        {
            Warning("Options Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (tile->GetFloat(Tile::eStackingType) == 6006.0f || tile->GetFloat(Tile::eStackingType) == 102.0f)
            tile->Set(Tile::eDepth, depth);
        bool bFound = false;
        SInt32 i = 0;
        while (!bFound)
        {
            if (i >= 10 || mgr->GetEnterStack(i) == 0x3F7)
                break;
            if (mgr->GetEnterStack(i) == 0x3F5)
                bFound = true;
            ++i;
        }
        tile->Set(Tile::eUser0, (float)((bFound != 0) + 1));
        base->PrepForVisibility(0);
        return true;
    }
    if (base->GetMenuTile())
        delete base;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD830 XB1.2.1 0x82335FB0 PC1.2 0x005BD700 PC1.1 - PC1.0 - XB1.0 ?.
void OptionsMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
        {
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BD5B0 XB1.2.1 0x82335E48 PC1.2 0x005BD480 PC1.1 0x005AEA40 PC1.0 0x005AED50 XB1.0 ?.
void OptionsMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 2)
        pReturnButton = apTile;
    else if (aiID == 5)
        pGamePlayButton = apTile;
    else if (aiID == 6)
        pVideoButton = apTile;
    else if (aiID == 7)
        pAudioButton = apTile;
    else if (aiID == 8)
        pControlsButton = apTile;
    else if (aiID == 9)
        pDownloadsButton = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BD880 XB1.2.1 0x82335EA8 PC1.2 0x005BD750 PC1.1 0x005AECA0 PC1.0 0x005AEFB0 XB1.0 ?.
void OptionsMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 2)
    {
        Close();
        PauseMenu::Show();
#ifdef XENON
        XGamerProfile::Instance()->SaveSettings();
#endif
    }
    else if (aiID == 5)
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
        GameplayMenu::Create();
    }
    else if (aiID == 6)
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
        VideoMenu::Create();
    }
    else if (aiID == 7)
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
        AudioMenu::Create();
    }
    else if (aiID == 8)
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
        ControlsMenu::Create();
    }
#ifdef VIBLIVION
    else if (aiID == 10)   // Game Feel (WithGameFeelButton)
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
        VideoMenu::CreateGameFeel();
    }
#endif
#ifdef XENON // Xbox Live content downloads
    else if (aiID == 9)
    {
        Hide();
        DownloadsMenu::Create();
    }
#endif
}

// Saved volumes.
// Refreshes the HUD after a settings change.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD610 XB1.2.1 0x82336000 PC1.2 0x005BD4E0 PC1.1 0x005AEAA0 PC1.0 0x005AEDB0 XB1.0 ?.
void OptionsMenu::Show()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
            menu->StartFadeIn();
    }
}

