// SettingsPage: a settings menu generated from a table of rows. See SettingsPage.h.
#include "Oblivion/Interface/SettingsPage.h"

#ifdef VIBLIVION
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include "RHI/RHI.h"
#include <stdio.h>
#include <string.h>

namespace
{
// Tile ids: kFirstID and up belong to the page.
enum
{
    ID_TAB = SettingsPage::kFirstID + 1,   // + tab, at most 8
    ID_DEFAULTS = SettingsPage::kFirstID + 10,
    ID_REVERT,
    ID_APPLY,
    ID_RETURN,
    ID_KEEP,
    ID_LIST = SettingsPage::kFirstID + 20,
    ID_SCROLL,
    ID_SCROLL_MARKER,
    ID_ROW = 1000,         // + 10 * row: 0 rect, 1 left arrow, 2 right arrow, 3 slider, 4 slider marker
    ID_PRESET_ROW = 999,   // the preset row's slot
};
const SInt32 kiMaxTabs = 8;

// Layout, in canvas units.
const float kfRowPitch = 46.0f;
const float kfFooter = 70.0f;
const float kfListTop = 116.0f;        // below the tabs and the preset row
const float kfListTopNoPreset = 70.0f;

bool s_bQuiet;

SInt32 Clamp(SInt32 aiValue, SInt32 aiMin, SInt32 aiMax)
{
    return aiValue < aiMin ? aiMin : aiValue > aiMax ? aiMax : aiValue;
}

float ClampF(float afValue, float afMin, float afMax)
{
    return afValue < afMin ? afMin : afValue > afMax ? afMax : afValue;
}

// The engine's booleans in tile traits: &true; is 2, &false; is 1.
float TileBool(bool abValue)
{
    return abValue ? 2.0f : 1.0f;
}

// The menu: frame, tab bar, list with its scroll bar, description panel, confirmation line and footer. Rows and
// headings are instanced from the templates and placed from code. %NAME%, %CLASS%, %TABS% and %BUTTONS% are filled in.
const char kacXML[] = R"XML(
<menu name="%NAME%">
	<class> %CLASS% </class>
	<stackingtype> &no_click_past; </stackingtype>
	<alpha> 0 </alpha>
	<locus> &true; </locus>
	<explorefade> 0.25 </explorefade>
	<user0> 0 </user0>
	<red> 117 </red> <green> 59 </green> <blue> 33 </blue>
	<xbuttonb> <ref src="sp_return" trait="clicked"/> </xbuttonb>
	<xbuttony> <ref src="sp_defaults" trait="clicked"/> </xbuttony>
	<xbuttonx> <ref src="sp_revert" trait="clicked"/> </xbuttonx>
	<rect name="sp_frame">
		<include src="generic_background.xml"/>
		<user0> 1100 </user0>
		<user1> 760 </user1>
		<user2> 640 </user2>
		<user3> 500 </user3>
		<x> <copy src="screen()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
		<y> <copy src="screen()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
		<depth> 1 </depth>
		<rect name="sp_tabs">
			<locus> &true; </locus>
			<x> 10 </x> <y> 0 </y> <depth> 2 </depth>
			<width> <copy src="parent()" trait="width"/> <sub> 20 </sub> </width>
			<height> 52 </height>
			%TABS%
		</rect>
		<image name="sp_tab_line">
			<filename> \Menus\Shared\horizontal_scrollbar_line.dds </filename>
			<repeathorizontal> &true; </repeathorizontal>
			<alpha> 96 </alpha>
			<x> 20 </x> <y> 54 </y> <depth> 2 </depth>
			<width> <copy src="parent()" trait="width"/> <sub> 40 </sub> </width>
			<height> 4 </height>
		</image>
		<rect name="sp_list">
			<id> %LIST% </id>
			<target> &true; </target>
			<locus> &true; </locus>
			<x> 20 </x> <y> 116 </y> <depth> 2 </depth>
			<width> <copy src="parent()" trait="user2"/> </width>
			<height> <copy src="parent()" trait="user3"/> </height>
			<image name="sp_scroll">
				<include src="vert_floating_scroll.xml"/>
				<id> %SCROLL% </id>
				<depth> 4 </depth>
				<x> <copy src="parent()" trait="width"/> <sub> 4 </sub> </x>
				<y> <copy src="child(vertical_scroll_top)" trait="height"/> </y>
				<height>
					<copy src="parent()" trait="height"/>
					<sub src="child(vertical_scroll_top)" trait="height"/>
					<sub src="child(vertical_scroll_bottom)" trait="height"/>
				</height>
				<user1> 0 </user1>
				<user2> 0 </user2>
				<user4> 1 </user4>
				<user5> 0 </user5>
				<user6> %MARKER% </user6>
				<user8> 8 </user8>
			</image>
		</rect>
		<rect name="sp_panel">
			<locus> &true; </locus>
			<x> <copy src="parent()" trait="user2"/> <add> 70 </add> </x>
			<y> 70 </y> <depth> 2 </depth>
			<width> <copy src="parent()" trait="width"/> <sub src="parent()" trait="user2"/> <sub> 100 </sub> </width>
			<height> <copy src="parent()" trait="height"/> <sub> 150 </sub> </height>
			<text name="sp_help_title">
				<font> 1 </font>
				<string> </string>
				<red> 117 </red> <green> 59 </green> <blue> 33 </blue> <alpha> 255 </alpha>
				<x> 0 </x> <y> 0 </y> <depth> 3 </depth>
				<wrapwidth> 300 </wrapwidth>
			</text>
			<text name="sp_help_text">
				<font> 1 </font>
				<string> </string>
				<red> 117 </red> <green> 59 </green> <blue> 33 </blue> <alpha> 255 </alpha>
				<x> 0 </x> <y> <copy src="sibling(sp_help_title)" trait="height"/> <add> 16 </add> </y> <depth> 3 </depth>
				<wrapwidth> 300 </wrapwidth>
			</text>
			<text name="sp_help_reason">
				<font> 1 </font>
				<string> </string>
				<red> 150 </red> <green> 30 </green> <blue> 20 </blue> <alpha> 255 </alpha>
				<x> 0 </x>
				<y> <copy src="sibling(sp_help_text)" trait="y"/> <add src="sibling(sp_help_text)" trait="height"/> <add> 24 </add> </y>
				<depth> 3 </depth>
				<wrapwidth> 300 </wrapwidth>
			</text>
		</rect>
		<text name="sp_confirm">
			<font> 1 </font>
			<visible> &false; </visible>
			<string> </string>
			<red> 150 </red> <green> 30 </green> <blue> 20 </blue> <alpha> 255 </alpha>
			<x> 30 </x>
			<y> <copy src="parent()" trait="height"/> <sub> 46 </sub> </y>
			<depth> 3 </depth>
		</text>
		%BUTTONS%
	</rect>
	<!-- A section heading: user0 its name, in the menu's font and colour, with a rule under it. -->
	<template name="sp_heading">
		<rect name="sp_heading">
			<locus> &true; </locus>
			<depth> 2 </depth>
			<x> 0 </x> <y> 0 </y>
			<width> <copy src="parent()" trait="width"/> <sub> 60 </sub> </width>
			<height> 46 </height>
			<user0> </user0>
			<text name="sp_heading_text">
				<font> 1 </font>
				<string> <copy src="parent()" trait="user0"/> </string>
				<red> 117 </red> <green> 59 </green> <blue> 33 </blue> <alpha> 255 </alpha>
				<x> 0 </x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <sub> 6 </sub> </y>
				<depth> 3 </depth>
			</text>
			<image name="sp_heading_line">
				<filename> \Menus\Shared\horizontal_scrollbar_line.dds </filename>
				<repeathorizontal> &true; </repeathorizontal>
				<alpha> 128 </alpha>
				<x> 0 </x>
				<y> <copy src="parent()" trait="height"/> <sub> 6 </sub> </y>
				<width> <copy src="parent()" trait="width"/> </width>
				<height> 4 </height>
				<depth> 3 </depth>
			</image>
		</rect>
	</template>
	<!-- A row. user0 greyed (0/1), user1 indent, user2 label, user3 value text, user4 slider row (0/1), user5 hovered. -->
	<template name="sp_row">
		<rect name="sp_row">
			<target> &true; </target>
			<locus> &true; </locus>
			<depth> 2 </depth>
			<width> 600 </width>
			<height> 46 </height>
			<clicksound> 3 </clicksound>
			<user0> 0 </user0>
			<user1> 0 </user1>
			<user2> </user2>
			<user3> </user3>
			<user4> 0 </user4>
			<user5> 0 </user5>
			<image name="sp_row_sel">
				<filename> Menus\Dialog\dialog_selection_full.dds </filename>
				<repeathorizontal> &true; </repeathorizontal>
				<visible> <copy src="parent()" trait="user5"/> <add> 1 </add> </visible>
				<!-- Around the whole row, arrows included: the cut end overlaps the bar by 100, as in the retail menus. -->
				<width> <copy src="parent()" trait="width"/> <add> 12 </add> </width>
				<height> 64 </height>
				<x> -8 </x> <y> -9 </y> <depth> 1 </depth>
				<image name="sp_row_sel_end">
					<filename> Menus\Dialog\dialog_selection_cut.dds </filename>
					<width> 104 </width> <height> 64 </height>
					<x> <copy src="parent()" trait="width"/> <sub> 100 </sub> </x>
					<y> 0 </y> <depth> 1 </depth>
				</image>
			</image>
			<text name="sp_row_label">
				<font> 1 </font>
				<string> <copy src="parent()" trait="user2"/> </string>
				<red> <copy> 117 </copy> <add> <copy src="parent()" trait="user0"/> <mul> 11 </mul> </add> </red>
				<green> <copy> 59 </copy> <add> <copy src="parent()" trait="user0"/> <mul> 69 </mul> </add> </green>
				<blue> <copy> 33 </copy> <add> <copy src="parent()" trait="user0"/> <mul> 95 </mul> </add> </blue>
				<alpha> <copy> 255 </copy> <sub> <copy src="parent()" trait="user0"/> <mul> 59 </mul> </sub> </alpha>
				<x> <copy src="parent()" trait="user1"/> <add> 8 </add> </x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				<depth> 3 </depth>
			</text>
			<image name="sp_row_left">
				<filename> \Menus\Shared\shared_arrow_left.dds </filename>
				<target> <copy> 2 </copy> <sub src="parent()" trait="user0"/> <sub src="parent()" trait="user4"/> <max> 1 </max> </target>
				<visible> <copy> 2 </copy> <sub src="parent()" trait="user4"/> </visible>
				<alpha> <copy> 255 </copy> <sub> <copy src="parent()" trait="user0"/> <mul> 155 </mul> </sub> </alpha>
				<width> 121 </width> <height> 36 </height>
				<x> <copy src="parent()" trait="width"/> <sub> 400 </sub> </x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				<depth> 4 </depth>
				<clicksound> 3 </clicksound>
			</image>
			<text name="sp_row_value">
				<font> 1 </font>
				<justify> &center; </justify>
				<string> <copy src="parent()" trait="user3"/> </string>
				<red> <copy> 117 </copy> <add> <copy src="parent()" trait="user0"/> <mul> 11 </mul> </add> </red>
				<green> <copy> 59 </copy> <add> <copy src="parent()" trait="user0"/> <mul> 69 </mul> </add> </green>
				<blue> <copy> 33 </copy> <add> <copy src="parent()" trait="user0"/> <mul> 95 </mul> </add> </blue>
				<alpha> <copy> 255 </copy> <sub> <copy src="parent()" trait="user0"/> <mul> 59 </mul> </sub> </alpha>
				<x>
					<copy src="parent()" trait="width"/> <sub> 205 </sub>
					<add> <copy src="parent()" trait="user4"/> <mul> 150 </mul> </add>
				</x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				<depth> 3 </depth>
			</text>
			<image name="sp_row_right">
				<filename> \Menus\Shared\shared_arrow_right.dds </filename>
				<target> <copy> 2 </copy> <sub src="parent()" trait="user0"/> <sub src="parent()" trait="user4"/> <max> 1 </max> </target>
				<visible> <copy> 2 </copy> <sub src="parent()" trait="user4"/> </visible>
				<alpha> <copy> 255 </copy> <sub> <copy src="parent()" trait="user0"/> <mul> 155 </mul> </sub> </alpha>
				<width> 121 </width> <height> 36 </height>
				<x> <copy src="parent()" trait="width"/> <sub> 130 </sub> </x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				<depth> 4 </depth>
				<clicksound> 3 </clicksound>
			</image>
			<image name="sp_row_slider">
				<include src="horiz_floating_scroll.xml"/>
				<visible> <copy src="parent()" trait="user4"/> <add> 1 </add> </visible>
				<x> <copy src="parent()" trait="width"/> <sub> 350 </sub> </x>
				<y> <copy src="parent()" trait="height"/> <sub> 16 </sub> <div> 2 </div> </y>
				<width> 180 </width>
				<depth> 3 </depth>
				<user3> 1 </user3>
				<user4> 10 </user4>
				<user8> &false; </user8>
			</image>
		</rect>
	</template>
</menu>
)XML";

void Replace(std::string& akText, const char* apKey, const std::string& akValue)
{
    size_t uiAt = akText.find(apKey);
    if (uiAt != std::string::npos)
        akText.replace(uiAt, strlen(apKey), akValue);
}
} // namespace

// ---- rows ----------------------------------------------------------------------------------------------------------

const SInt32 SettingRow::kNone;   // odr-used (vector::assign takes it by reference)
const SInt32 SettingRow::kaiOnOff[2] = {0, 1};

SettingRow::SettingRow(UInt8 aeTab, const char* apLabel, const char* apHelp)
    : eTab(aeTab), pSection(0), pLabel(apLabel), pHelp(apHelp), eKind(SRK_CHOICE), iParent(-1), pSetting(0),
      bBool(false), Get(0), Set(0), After(0), Disabled(0), NeedsApply(0), piSteps(0), iSteps(0), Count(0), ppNames(0),
      eFormat(SVF_NUMBER), Text(0), iDefault(0), uiFlags(0)
{
    for (SInt32 i = 0; i < kMaxPresets; i++)
        aiPreset[i] = kNone;
    aiSlider[0] = aiSlider[1] = aiSlider[2] = 0;
}

SettingRow& SettingRow::Bool(SettingT<INISettingCollection>* apSetting)
{
    pSetting = apSetting;
    bBool = true;
    return OnOff();
}

SettingRow& SettingRow::Slider(SInt32 aiMin, SInt32 aiMax, SInt32 aiStep)
{
    eKind = SRK_SLIDER;
    aiSlider[0] = aiMin;
    aiSlider[1] = aiMax;
    aiSlider[2] = aiStep;
    piSteps = 0;   // the slider's range lives in aiSlider (a copied row keeps it)
    iSteps = 3;
    eFormat = SVF_PERCENT;
    return *this;
}

SettingRow& SettingRow::Preset(SInt32 aiLow, SInt32 aiMedium, SInt32 aiHigh, SInt32 aiUltra)
{
    aiPreset[0] = aiLow;
    aiPreset[1] = aiMedium;
    aiPreset[2] = aiHigh;
    aiPreset[3] = aiUltra;
    return *this;
}

// ---- table and values ----------------------------------------------------------------------------------------------

SettingsPage::SettingsPage(const Config& akConfig)
    : kConfig(akConfig), iLastTop(-1), bConfirm(false), uiConfirmEnd(0), bChanged(false), uiLastCommit(0), pHost(0),
      pRoot(0), iTab(0), iScroll(0), iScrollRead(0), iSlots(3), fCanvasW(0.0f), fCanvasH(0.0f), iShownLeft(-1),
      iDragRow(-1), uiDragTick(0)
{
    if (kConfig.iTabs > kiMaxTabs)
        kConfig.iTabs = kiMaxTabs;
    if (kConfig.iTabs < 1)
        kConfig.iTabs = 1;
    if (kConfig.iPresets > SettingRow::kMaxPresets)
        kConfig.iPresets = SettingRow::kMaxPresets;
    acReason[0] = 0;
}

SInt32 SettingsPage::Add(const SettingRow& akRow)
{
    kRows.push_back(akRow);
    kRows.back().iParent = -1;
    iLastTop = (SInt32)kRows.size() - 1;
    return iLastTop;
}

SInt32 SettingsPage::Child(const SettingRow& akRow)
{
    kRows.push_back(akRow);
    kRows.back().iParent = iLastTop;
    return (SInt32)kRows.size() - 1;
}

SInt32 SettingsPage::Find(const char* apLabel) const
{
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
        if (!_stricmp(kRows[i].pLabel, apLabel))
            return i;
    return -1;
}

bool SettingsPage::Quiet()
{
    return s_bQuiet;
}

SInt32 SettingsPage::Applied(SInt32 aiRow) const
{
    const SettingRow& kRow = kRows[aiRow];
    if (kRow.Get)
        return kRow.Get(kRow);
    if (!kRow.pSetting)
        return 0;
    return kRow.bBool ? (kRow.pSetting->uValue.b ? 1 : 0) : kRow.pSetting->uValue.i;
}

SInt32 SettingsPage::Value(SInt32 aiRow) const
{
    return kPending.size() == kRows.size() && kPending[aiRow] != SettingRow::kNone ? kPending[aiRow] : Applied(aiRow);
}

bool SettingsPage::WaitsForApply(SInt32 aiRow, SInt32 aiFrom, SInt32 aiTo) const
{
    const SettingRow& kRow = kRows[aiRow];
    return (kRow.uiFlags & SRF_PENDING) && (!kRow.NeedsApply || kRow.NeedsApply(aiFrom, aiTo));
}

void SettingsPage::SetValue(SInt32 aiRow, SInt32 aiValue)
{
    if (kPending.size() != kRows.size())
        kPending.assign(kRows.size(), SettingRow::kNone);
    SInt32 iApplied = Applied(aiRow);
    if (WaitsForApply(aiRow, iApplied, aiValue))
    {
        kPending[aiRow] = aiValue == iApplied ? SettingRow::kNone : aiValue;
        return;
    }
    kPending[aiRow] = SettingRow::kNone;
    WriteRow(aiRow, aiValue);
}

// Into the setting, live.
void SettingsPage::WriteRow(SInt32 aiRow, SInt32 aiValue)
{
    const SettingRow& kRow = kRows[aiRow];
    if (Applied(aiRow) == aiValue)
        return;
    if (kRow.Set)
        kRow.Set(kRow, aiValue);
    else if (kRow.pSetting)
    {
        if (kRow.bBool)
            kRow.pSetting->uValue.b = aiValue != 0;
        else
            kRow.pSetting->uValue.i = aiValue;
        if (kRow.After && !s_bQuiet)
            kRow.After();
    }
    bChanged = true;
}

bool SettingsPage::Shown(SInt32 aiRow) const
{
#ifdef __SWITCH__
    return !(kRows[aiRow].uiFlags & SRF_DESKTOP);   // the console's output is the whole screen, synced to it
#else
    (void)aiRow;
    return true;
#endif
}

const char* SettingsPage::Disabled(SInt32 aiRow) const
{
    const SettingRow& kRow = kRows[aiRow];
    if (kRow.Disabled)
        if (const char* pReason = kRow.Disabled(*this))
            return pReason;
    if (kRow.iParent >= 0 && (kRow.uiFlags & SRF_NEEDS_PARENT))
    {
        if (const char* pReason = Disabled(kRow.iParent))
            return pReason;
        if (Value(kRow.iParent) <= 0)
        {
            snprintf(acReason, sizeof(acReason), "Requires %s.", kRows[kRow.iParent].pLabel);
            return acReason;
        }
    }
    return 0;
}

// The next value up or down: a choice moves to the next allowed value (an off-grid value from the ini steps to its
// neighbour), a slider by its step; both stop at the ends.
SInt32 SettingsPage::StepValue(SInt32 aiRow, SInt32 aiValue, bool abUp) const
{
    const SettingRow& kRow = kRows[aiRow];
    if (kRow.eKind == SRK_SLIDER)
        return Clamp(aiValue + (abUp ? kRow.aiSlider[2] : -kRow.aiSlider[2]), kRow.aiSlider[0], kRow.aiSlider[1]);
    if (kRow.uiFlags & SRF_INVERT)
        abUp = !abUp;
    if (kRow.Count)
        return Clamp(aiValue + (abUp ? 1 : -1), 0, kRow.Count() - 1);
    const SInt32* p = kRow.piSteps;
    SInt32 n = kRow.iSteps;
    if (!p || n <= 0)
        return aiValue;
    if (abUp)
    {
        for (SInt32 i = 0; i < n; i++)
            if (p[i] > aiValue)
                return p[i];
        return p[n - 1];
    }
    for (SInt32 i = n - 1; i >= 0; i--)
        if (p[i] < aiValue)
            return p[i];
    return p[0];
}

void SettingsPage::ValueText(SInt32 aiRow, SInt32 aiValue, char* apText, size_t auiSize) const
{
    const SettingRow& kRow = kRows[aiRow];
    if (kRow.Text)
    {
        kRow.Text(kRow, aiValue, apText, auiSize);
        return;
    }
    switch (kRow.eFormat)
    {
    case SVF_ONOFF:
        snprintf(apText, auiSize, "%s", aiValue ? "On" : "Off");
        return;
    case SVF_NAMES:
        for (SInt32 i = 0; kRow.piSteps && kRow.ppNames && i < kRow.iSteps; i++)
            if (kRow.piSteps[i] == aiValue)
            {
                snprintf(apText, auiSize, "%s", kRow.ppNames[i]);
                return;
            }
        break;
    case SVF_PERCENT:
        snprintf(apText, auiSize, "%d%%", (int)aiValue);
        return;
    case SVF_PERCENT_OFF:
        if (aiValue > 0)
            snprintf(apText, auiSize, "%d%%", (int)aiValue);
        else
            snprintf(apText, auiSize, "Off");
        return;
    case SVF_NUMBER_OFF:
        if (aiValue > 0)
            break;
        snprintf(apText, auiSize, "Off");
        return;
    case SVF_TIMES_OFF:
        if (aiValue > 1)
            snprintf(apText, auiSize, "%dx", (int)aiValue);
        else
            snprintf(apText, auiSize, "Off");
        return;
    }
    snprintf(apText, auiSize, "%d", (int)aiValue);
}

// ---- presets, revert, apply ----------------------------------------------------------------------------------------

// The level whose values match every shown, enabled, covered row; disabled rows are not compared.
SInt32 SettingsPage::CurrentPreset() const
{
    for (SInt32 iLevel = 0; iLevel < PresetCount(); iLevel++)
    {
        bool bMatch = true;
        for (SInt32 i = 0; i < (SInt32)kRows.size() && bMatch; i++)
            if (kRows[i].Covered() && Shown(i) && !Disabled(i))
                bMatch = Value(i) == kRows[i].aiPreset[iLevel];
        if (bMatch)
            return iLevel;
    }
    return PresetCount();
}

void SettingsPage::ApplyPreset(SInt32 aiLevel)
{
    if (aiLevel < 0 || aiLevel >= PresetCount())
        return;
    // Table order: parents before children, so each rule sees its new parent.
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
        if (kRows[i].Covered() && Shown(i) && Value(i) != kRows[i].aiPreset[aiLevel])
            SetValue(i, kRows[i].aiPreset[aiLevel]);
    if (OnPreset)
        OnPreset(aiLevel);
    bChanged = true;
}

bool SettingsPage::AnyPending() const
{
    for (SInt32 i = 0; i < (SInt32)kPending.size(); i++)
        if (kPending[i] != SettingRow::kNone)
            return true;
    return false;
}

void SettingsPage::Apply(bool abConfirm)
{
    bool bAny = false;
    kPrevious.assign(kRows.size(), SettingRow::kNone);
    for (SInt32 i = 0; i < (SInt32)kPending.size(); i++)
        if (kPending[i] != SettingRow::kNone)
        {
            kPrevious[i] = Applied(i);
            SInt32 iValue = kPending[i];
            kPending[i] = SettingRow::kNone;
            WriteRow(i, iValue);
            bAny = true;
        }
    if (!bAny)
        return;
    if (OnApplied && !s_bQuiet)
        OnApplied();
    bConfirm = abConfirm;
    if (abConfirm)
        uiConfirmEnd = GetTickCount() + kConfig.uiConfirmMs;
}

void SettingsPage::Keep()
{
    bConfirm = false;
    kPrevious.assign(kRows.size(), SettingRow::kNone);
}

// The confirmation's Revert or its timeout: what Apply wrote over.
void SettingsPage::RevertApply()
{
    bConfirm = false;
    for (SInt32 i = 0; i < (SInt32)kPrevious.size(); i++)
        if (kPrevious[i] != SettingRow::kNone)
        {
            WriteRow(i, kPrevious[i]);
            kPrevious[i] = SettingRow::kNone;
        }
    kPending.assign(kRows.size(), SettingRow::kNone);
    if (OnApplied)
        OnApplied();
}

void SettingsPage::Revert()
{
    if (bConfirm)
    {
        RevertApply();
        return;
    }
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
        if (Shown(i) && Value(i) != kSnapshot[i])
            SetValue(i, kSnapshot[i]);
    Apply(false);   // a pending row back at its opening value needs no confirmation
}

void SettingsPage::Defaults()
{
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
        if (kRows[i].eTab == iTab && Shown(i) && Value(i) != kRows[i].iDefault)
            SetValue(i, kRows[i].iDefault);
}

void SettingsPage::Return()
{
    if (bConfirm)
        RevertApply();   // unanswered: counts as Revert
    kPending.assign(kRows.size(), SettingRow::kNone);   // unapplied choices are dropped
    if (bChanged && OnCommit)
        OnCommit();
    bChanged = false;
    if (OnReturn)
        OnReturn();   // closes the menu: nothing after this
}

// Startup check of the table (logged once per page): every row has a value and a parent before it, Set(Get()) keeps
// the value, and each preset reads back as itself. Settings are written and put back; side effects are skipped.
void SettingsPage::SelfCheck()
{
    static std::vector<std::string> s_kChecked;
    for (const std::string& kName : s_kChecked)
        if (kName == kConfig.pMenuName)
            return;
    s_kChecked.push_back(kConfig.pMenuName);
    INISettingCollection& kIni = SettingT<INISettingCollection>::stCollection;
    std::vector<UInt32> kSaved;
    for (BSSimpleList<Setting*>* pNode = &kIni.SettingsA; pNode && pNode->m_item; pNode = pNode->m_pkNext)
        kSaved.push_back(pNode->m_item->uValue.u);
    if (OnSelfCheckBegin)
        OnSelfCheckBegin();
    s_bQuiet = true;
    SInt32 iFailures = 0;
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
    {
        const SettingRow& kRow = kRows[i];
        bool bSteps = kRow.eKind == SRK_SLIDER || kRow.Count || (kRow.piSteps && kRow.iSteps > 0);
        if ((!kRow.Get && !kRow.pSetting) || (kRow.Get && !kRow.Set) || kRow.iParent >= i || !bSteps
            || (kRow.eTab >= kConfig.iTabs))
        {
            rhi::Log("%s self-check: row '%s' has no value, no steps, no tab, or a parent after it", kConfig.pMenuName,
                kRow.pLabel);
            iFailures++;
            continue;
        }
        SInt32 iValue = Applied(i);
        if (kRow.Set)
            kRow.Set(kRow, iValue);
        if (Applied(i) != iValue)
        {
            rhi::Log("%s self-check: row '%s' reads %d after Set(%d)", kConfig.pMenuName, kRow.pLabel, (int)Applied(i),
                (int)iValue);
            iFailures++;
        }
    }
    std::vector<SInt32> kPendingSaved = kPending;
    for (SInt32 iLevel = 0; iLevel < PresetCount(); iLevel++)
    {
        ApplyPreset(iLevel);
        Apply(false);   // pending preset rows count as written
        if (CurrentPreset() != iLevel)
        {
            rhi::Log("%s self-check: preset %s reads back as %s", kConfig.pMenuName, kConfig.ppPresets[iLevel],
                CurrentPreset() < PresetCount() ? kConfig.ppPresets[CurrentPreset()] : "Custom");
            iFailures++;
        }
    }
    s_bQuiet = false;
    SInt32 k = 0;
    for (BSSimpleList<Setting*>* pNode = &kIni.SettingsA; pNode && pNode->m_item; pNode = pNode->m_pkNext, k++)
        if (pNode->m_item->DataType() != 6)   // strings were not touched
            pNode->m_item->uValue.u = kSaved[k];
    if (OnSelfCheckEnd)
        OnSelfCheckEnd();
    kPending = kPendingSaved;
    kPrevious.assign(kRows.size(), SettingRow::kNone);
    bConfirm = false;
    bChanged = false;
    rhi::Log("%s self-check: %d rows, %s", kConfig.pMenuName, (int)kRows.size(), iFailures ? "FAILED" : "ok");
}

// ---- the menu ------------------------------------------------------------------------------------------------------

std::string SettingsPage::XML() const
{
    std::string kText(kacXML);
    char ac[2048];
    std::string kTabs;
    for (SInt32 i = 0; kConfig.iTabs > 1 && i < kConfig.iTabs; i++)
    {
        snprintf(ac, sizeof(ac),
            "<rect name=\"sp_tab%d\"><id> %d </id><target> &true; </target><locus> &true; </locus><depth> 2 </depth>"
            "<clicksound> 3 </clicksound>"
            "<width> <copy src=\"parent()\" trait=\"width\"/> <div> %d </div> </width><height> 52 </height>"
            "<x> <copy src=\"me()\" trait=\"width\"/> <mul> %d </mul> </x><y> 0 </y>"
            "<image name=\"sp_tab%d_sel\"><filename> Menus\\Dialog\\dialog_selection_full.dds </filename>"
            "<alpha> 0 </alpha>"
            "<width> <copy src=\"parent()\" trait=\"width\"/> <sub> 20 </sub> </width><height> 64 </height>"
            "<x> 4 </x><y> -6 </y><depth> 1 </depth></image>"
            "<text name=\"sp_tab%d_text\"><font> 1 </font><string>%s</string><justify> &center; </justify>"
            "<red> 117 </red><green> 59 </green><blue> 33 </blue><alpha> 255 </alpha>"
            "<x> <copy src=\"parent()\" trait=\"width\"/> <div> 2 </div> </x>"
            "<y> <copy src=\"parent()\" trait=\"height\"/> <sub src=\"me()\" trait=\"height\"/> <div> 2 </div> </y>"
            "<depth> 3 </depth></text></rect>",
            (int)i, (int)(ID_TAB + i), (int)kConfig.iTabs, (int)i, (int)i, (int)i, kConfig.ppTabs[i]);
        kTabs += ac;
    }
    // Footer, from the right: Return (B), Apply or Keep, Revert (X), Defaults (Y).
    struct Button { const char* pName; SInt32 iID; const char* pText; SInt32 iSlot; };
    static const Button kaButtons[] = {
        {"sp_return", ID_RETURN, "Return", 0},
        {"sp_apply", ID_APPLY, "Apply", 1},
        {"sp_keep", ID_KEEP, "Keep", 1},
        {"sp_revert", ID_REVERT, "Revert", 2},
        {"sp_defaults", ID_DEFAULTS, "Defaults", 3},
    };
    std::string kButtons;
    for (const Button& kButton : kaButtons)
    {
        snprintf(ac, sizeof(ac),
            "<image name=\"%s\"><include src=\"button_long.xml\"/><id> %d </id><depth> 3 </depth>"
            "<x> <copy src=\"parent()\" trait=\"width\"/> <sub> 30 </sub>"
            " <sub> <copy src=\"me()\" trait=\"width\"/> <add> 12 </add> <mul> %d </mul> </sub>"
            " <sub src=\"me()\" trait=\"width\"/> </x>"
            "<y> <copy src=\"parent()\" trait=\"height\"/> <sub src=\"me()\" trait=\"height\"/> <sub> 16 </sub> </y>"
            "<clicksound> 2 </clicksound><user0>%s</user0><user3> &true; </user3></image>",
            kButton.pName, (int)kButton.iID, (int)kButton.iSlot, kButton.pText);
        kButtons += ac;
    }
    snprintf(ac, sizeof(ac), "%d", (int)kConfig.iMenuClass);
    Replace(kText, "%CLASS%", ac);
    Replace(kText, "%NAME%", kConfig.pMenuName);
    snprintf(ac, sizeof(ac), "%d", (int)ID_LIST);
    Replace(kText, "%LIST%", ac);
    snprintf(ac, sizeof(ac), "%d", (int)ID_SCROLL);
    Replace(kText, "%SCROLL%", ac);
    snprintf(ac, sizeof(ac), "%d", (int)ID_SCROLL_MARKER);
    Replace(kText, "%MARKER%", ac);
    Replace(kText, "%TABS%", kTabs);
    Replace(kText, "%BUTTONS%", kButtons);
    return kText;
}

Tile* SettingsPage::Named(const char* apName) const
{
    return pRoot ? pRoot->GetChildByName(apName) : 0;
}

// Rows from the templates (and the preset row), the snapshot for Revert, the self-check at the first open.
void SettingsPage::Attach(Menu* apHost, Tile* apMenuTile)
{
    pHost = apHost;
    pRoot = apMenuTile;
    kPending.assign(kRows.size(), SettingRow::kNone);
    kPrevious.assign(kRows.size(), SettingRow::kNone);
    bConfirm = false;
    SelfCheck();
    kSnapshot.resize(kRows.size());
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
        kSnapshot[i] = Applied(i);
    Tile* pList = Named("sp_list");
    Tile* pFrame = Named("sp_frame");
    kTiles.assign(kRows.size() + 1, RowTiles());
    kTabSlots.assign(kConfig.iTabs, 0);
    for (SInt32 i = 0; i <= (SInt32)kRows.size(); i++)
    {
        RowTiles& kTile = kTiles[i];
        memset(&kTile, 0, sizeof(kTile));
        kTile.iVisible = kTile.iDisabled = kTile.iHover = kTile.iHeadingVisible = -1;
        kTile.iSliderPushed = kTile.iSliderRead = SettingRow::kNone;
        kTile.fY = -1.0f;
        bool bPreset = i == PresetIndex();
        if ((bPreset && !PresetCount()) || (!bPreset && !Shown(i)) || !pList || !pFrame)
            continue;
        const SettingRow* pRow = bPreset ? 0 : &kRows[i];
        Tile* pTile = pHost->RenderTemplate(bPreset ? pFrame : pList, "sp_row", 0);
        if (!pTile)
            continue;
        kTile.pRow = pTile;
        SInt32 iBase = ID_ROW + 10 * (bPreset ? ID_PRESET_ROW : i);
        pTile->Set(Tile::eID, (float)iBase);
        if (Tile* pLeft = pTile->GetChildByName("sp_row_left"))
            pLeft->Set(Tile::eID, (float)(iBase + 1));
        if (Tile* pRight = pTile->GetChildByName("sp_row_right"))
            pRight->Set(Tile::eID, (float)(iBase + 2));
        pTile->Set(Tile::eUser2, bPreset ? kConfig.pPresetLabel : pRow->pLabel);
        pTile->Set(Tile::eUser1, pRow && pRow->iParent >= 0 ? 34.0f : 0.0f);
        if (pRow && pRow->eKind == SRK_SLIDER)
        {
            pTile->Set(Tile::eUser4, 1.0f);
            if ((kTile.pSlider = pTile->GetChildByName("sp_row_slider")) != 0)
            {
                kTile.pSlider->Set(Tile::eID, (float)(iBase + 3));
                kTile.pSlider->Set(Tile::eUser1, (float)pRow->aiSlider[0]);
                kTile.pSlider->Set(Tile::eUser2, (float)pRow->aiSlider[1]);
                kTile.pSlider->Set(Tile::eUser3, (float)pRow->aiSlider[2]);
                kTile.pSlider->Set(Tile::eUser6, (float)(iBase + 4));   // the marker's id: dragging
            }
        }
        if (bPreset)
            continue;
        if (pRow->pSection)
        {
            if ((kTile.pHeading = pHost->RenderTemplate(pList, "sp_heading", 0)) != 0)
                kTile.pHeading->Set(Tile::eUser0, pRow->pSection);
            kTile.iHeadingSlot = kTabSlots[pRow->eTab]++;
        }
        kTile.iSlot = kTabSlots[pRow->eTab]++;
    }
    if (kConfig.iTabs <= 1)
        if (Tile* pLine = Named("sp_tab_line"))
            pLine->Set(Tile::eVisible, TileBool(false));
    iTab = 0;
    iScroll = iScrollRead = 0;
    fCanvasW = fCanvasH = 0.0f;
    bChanged = false;
    uiLastCommit = GetTickCount();
    iDragRow = -1;
    for (std::string& kShown : akShown)
        kShown.clear();
    iShownLeft = -1;
    Layout();
    SelectTab(0);
    Update();
}

// Sizes the frame to the canvas (it follows the window and UI Scale) and places the fixed parts.
void SettingsPage::Layout()
{
    float fW = InterfaceManager::GetScreenWidth(), fH = InterfaceManager::GetScreenHeight();
    if (fW == fCanvasW && fH == fCanvasH)
        return;
    fCanvasW = fW;
    fCanvasH = fH;
    // The row's controls hang from its right edge (the left arrow 400 in), so the frame keeps room for the longest label
    // ("Screen-Space Reflections", about 420 at font 1, indented 34): a smaller canvas (a large UI scale, 4:3) gets the
    // same frame and InterfaceManager::QMenuFit shrinks the whole menu to fit, text and controls alike.
    float fFrameW = ClampF(fW - 160.0f, 1480.0f, 1500.0f);
    float fFrameH = ClampF(fH - 140.0f, 480.0f, 820.0f);
    float fListW = (float)(SInt32)(fFrameW * 0.6f);
    float fTop = PresetCount() ? kfListTop : kfListTopNoPreset;
    float fListH = fFrameH - fTop - kfFooter;
    iSlots = (SInt32)(fListH / kfRowPitch);
    if (iSlots < 3)
        iSlots = 3;
    if (Tile* pFrame = Named("sp_frame"))
    {
        pFrame->Set(Tile::eUser0, fFrameW);
        pFrame->Set(Tile::eUser1, fFrameH);
        pFrame->Set(Tile::eUser2, fListW);
        pFrame->Set(Tile::eUser3, (float)iSlots * kfRowPitch);
    }
    if (Tile* pList = Named("sp_list"))
        pList->Set(Tile::eY, fTop);
    float fPanelW = fFrameW - fListW - 100.0f;
    static const char* const kapPanel[] = {"sp_help_title", "sp_help_text", "sp_help_reason"};
    for (const char* pName : kapPanel)
        if (Tile* pText = Named(pName))
            pText->Set(Tile::eWrapWidth, fPanelW);
    if (Tile* pScroll = Named("sp_scroll"))
        pScroll->Set(Tile::eUser8, (float)iSlots);
    RowTiles& kPreset = kTiles[PresetIndex()];
    if (kPreset.pRow)
    {
        kPreset.pRow->Set(Tile::eX, 20.0f);
        kPreset.pRow->Set(Tile::eY, 62.0f);
        kPreset.pRow->Set(Tile::eWidth, fListW - 30.0f);
    }
    for (RowTiles& kTile : kTiles)
    {
        if (kTile.pRow && &kTile != &kPreset)
            kTile.pRow->Set(Tile::eWidth, fListW - 30.0f);
        kTile.iVisible = kTile.iHeadingVisible = -1;   // placed again
        kTile.fY = -1.0f;
        kTile.iSliderPushed = SettingRow::kNone;      // the slider's track changed: show the value again
    }
    ScrollTo(iScroll);   // the bar's range follows the rows that fit
    // The menu fits itself to the canvas when its root updates (InterfaceManager::QMenuFit): the frame's new size has
    // to reach it.
    bRefit = true;
}

void SettingsPage::SelectTab(SInt32 aiTab)
{
    iTab = (aiTab % kConfig.iTabs + kConfig.iTabs) % kConfig.iTabs;
    iScroll = 0;
    if (pRoot)
        pRoot->Set(Tile::eUser0, (float)iTab);
    ScrollTo(0);
    for (RowTiles& kTile : kTiles)
        kTile.iVisible = kTile.iHeadingVisible = -1;
    // The pad focuses the tab's first row; the mouse keeps its own.
    if (Controls::PadUI())
        for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
            if (kRows[i].eTab == iTab && kTiles[i].pRow)
            {
                FocusRow(i);
                break;
            }
}

void SettingsPage::FocusRow(SInt32 aiRow)
{
    RowTiles& kTile = kTiles[aiRow];
    if (!kTile.pRow)
        return;
    if (aiRow != PresetIndex())
    {
        // Into the scroll window, with its heading when it has one.
        SInt32 iTop = kTile.pHeading ? kTile.iHeadingSlot : kTile.iSlot;
        SInt32 iNext = iScroll;
        if (iTop < iNext)
            iNext = iTop;
        else if (kTile.iSlot >= iNext + iSlots)
            iNext = kTile.iSlot - iSlots + 1;
        ScrollTo(iNext);
        Update();   // visible before it takes the focus
    }
    InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(kTile.pRow, 0xFDD, 0);
}

void SettingsPage::ScrollTo(SInt32 aiScroll)
{
    SInt32 iTabSlots = iTab < (SInt32)kTabSlots.size() ? kTabSlots[iTab] : 0;
    SInt32 iMax = iTabSlots > iSlots ? iTabSlots - iSlots : 0;
    aiScroll = Clamp(aiScroll, 0, iMax);
    if (Tile* pScroll = Named("sp_scroll"))
    {
        pScroll->Set(Tile::eUser2, (float)iMax);
        pScroll->Set(Tile::eUser5, -99999.0f);   // to the start, by the value, then rest: the bar adds each write
        pScroll->Set(Tile::eUser5, (float)aiScroll);
        pScroll->Set(Tile::eUser5, 0.0f);
    }
    iScroll = aiScroll;
}

void SettingsPage::ScrollBy(SInt32 aiRows)
{
    ScrollTo(iScroll + aiRows);
}

void SettingsPage::PushSlider(RowTiles& akTile, SInt32 aiValue)
{
    akTile.pSlider->Set(Tile::eUser5, -99999.0f);
    akTile.pSlider->Set(Tile::eUser5, (float)aiValue);
    akTile.pSlider->Set(Tile::eUser5, 0.0f);
    akTile.iSliderPushed = aiValue;
}

// The tile under the pad's focus, or under the mouse: while the mouse moves the game clears the mouse-over target every
// frame and keeps the tile under the cursor in pOverTileTarget instead.
static Tile* HoverTile()
{
    InterfaceManager* pIM = InterfaceManager::Instance(false, true);
    return pIM->GetMouseOverTarget() ? pIM->GetMouseOverTarget() : pIM->pOverTileTarget;
}

bool SettingsPage::UnderMouse(Tile* apTile) const
{
    Tile* pTile = HoverTile();
    for (SInt32 iDepth = 0; pTile && iDepth < 6; iDepth++, pTile = pTile->GetParent())
        if (pTile == apTile)
            return true;
    return false;
}

// The row under the pad focus or the mouse (the row or one of its parts), -1 for none.
SInt32 SettingsPage::Hovered() const
{
    Tile* pTile = HoverTile();
    for (SInt32 iDepth = 0; pTile && iDepth < 6; iDepth++, pTile = pTile->GetParent())
        for (SInt32 i = 0; i < (SInt32)kTiles.size(); i++)
            if (kTiles[i].pRow == pTile)
                return kTiles[i].iVisible == 0 ? -1 : i;   // a row of another tab keeps no focus
    return -1;
}

SInt32 SettingsPage::RowOfID(SInt32 aiID, SInt32& riPart) const
{
    if (aiID < ID_ROW)
        return -1;
    SInt32 iRow = (aiID - ID_ROW) / 10;
    riPart = (aiID - ID_ROW) % 10;
    if (iRow == ID_PRESET_ROW)
        return PresetCount() ? PresetIndex() : -1;
    return iRow < (SInt32)kRows.size() ? iRow : -1;
}

void SettingsPage::StepRow(SInt32 aiRow, bool abUp)
{
    if (aiRow == PresetIndex())
    {
        SInt32 iLevel = CurrentPreset();
        if (iLevel == PresetCount())
            iLevel = abUp ? 0 : PresetCount() - 1;   // from Custom: the nearest end
        else
            iLevel = Clamp(iLevel + (abUp ? 1 : -1), 0, PresetCount() - 1);
        ApplyPreset(iLevel);
        return;
    }
    if (Disabled(aiRow))
        return;   // greyed rows ignore changes
    SInt32 iValue = Value(aiRow);
    SInt32 iNext = StepValue(aiRow, iValue, abUp);
    if (iNext != iValue)
        SetValue(aiRow, iNext);
}

// Writes what changed: placement, visibility, greyed state, value texts, sliders, tabs, the panel and the footer.
void SettingsPage::Update()
{
    if (!pRoot)
        return;
    Layout();
    if (bRefit && iRefitFrames++ > 0)   // a frame after the layout, once the frame's width trait holds the new size
    {
        bRefit = false;
        iRefitFrames = 0;
        pRoot->SetNeedsUpdate(pRoot->GetNeedsUpdate() | 1);
        pRoot->UpdateClipwindows();
    }
    SInt32 iHover = Hovered();
    char acText[64];
    for (SInt32 i = 0; i < (SInt32)kTiles.size(); i++)
    {
        RowTiles& kTile = kTiles[i];
        if (!kTile.pRow)
            continue;
        bool bPreset = i == PresetIndex();
        bool bVisible = bPreset;
        if (!bPreset)
        {
            // The shown tab's rows in the scroll window.
            const SettingRow& kRow = kRows[i];
            bool bTab = kRow.eTab == iTab;
            SInt32 iSlot = kTile.iSlot - iScroll;
            bVisible = bTab && iSlot >= 0 && iSlot < iSlots;
            float fY = iSlot * kfRowPitch;
            if (bVisible && kTile.fY != fY)
            {
                kTile.fY = fY;
                kTile.pRow->Set(Tile::eY, fY);
                kTile.pRow->Set(Tile::eX, 0.0f);
            }
            if (kTile.pHeading)
            {
                SInt32 iHeading = kTile.iHeadingSlot - iScroll;
                bool bHeading = bTab && iHeading >= 0 && iHeading < iSlots;
                if (bHeading)
                {
                    kTile.pHeading->Set(Tile::eY, iHeading * kfRowPitch);
                    kTile.pHeading->Set(Tile::eX, 0.0f);
                }
                if (kTile.iHeadingVisible != (SInt8)bHeading)
                {
                    kTile.iHeadingVisible = (SInt8)bHeading;
                    kTile.pHeading->Set(Tile::eVisible, TileBool(bHeading));
                }
            }
        }
        if (kTile.iVisible != (SInt8)bVisible)
        {
            kTile.iVisible = (SInt8)bVisible;
            kTile.pRow->Set(Tile::eVisible, TileBool(bVisible));
            kTile.pRow->Set(Tile::eTarget, TileBool(bVisible));
        }
        if (!bVisible)
            continue;
        bool bDisabled = !bPreset && Disabled(i) != 0;
        if (kTile.iDisabled != (SInt8)bDisabled)
        {
            kTile.iDisabled = (SInt8)bDisabled;
            kTile.pRow->Set(Tile::eUser0, bDisabled ? 1.0f : 0.0f);
            if (kTile.pSlider)
                kTile.pSlider->Set(Tile::eUser13, TileBool(!bDisabled));   // enabled
        }
        if (bPreset)
        {
            SInt32 iLevel = CurrentPreset();
            snprintf(acText, sizeof(acText), "%s", iLevel < PresetCount() ? kConfig.ppPresets[iLevel] : "Custom");
        }
        else
        {
            SInt32 iValue = Value(i);
            ValueText(i, iValue, acText, sizeof(acText));
            if (IsPending(i))
                strncat(acText, " *", sizeof(acText) - strlen(acText) - 1);   // waits for Apply
            if (kTile.pSlider && kTile.iSliderPushed != iValue)
                PushSlider(kTile, iValue);
        }
        if (strcmp(kTile.acValue, acText))
        {
            strncpy(kTile.acValue, acText, sizeof(kTile.acValue) - 1);
            kTile.pRow->Set(Tile::eUser3, acText);
        }
        bool bHover = i == iHover;
        if (kTile.iHover != (SInt8)bHover)
        {
            kTile.iHover = (SInt8)bHover;
            kTile.pRow->Set(Tile::eUser5, bHover ? 1.0f : 0.0f);
        }
    }
    // Tabs: the shown one full, the one under the pointer faint.
    Tile* pOver = HoverTile();
    for (SInt32 i = 0; kConfig.iTabs > 1 && i < kConfig.iTabs; i++)
    {
        char acName[24];
        snprintf(acName, sizeof(acName), "sp_tab%d", (int)i);
        Tile* pTab = Named(acName);
        snprintf(acName, sizeof(acName), "sp_tab%d_sel", (int)i);
        Tile* pSel = pTab ? pTab->GetChildByName(acName) : 0;
        float fAlpha = i == iTab ? 255.0f : (pOver && UnderMouse(pTab)) ? 110.0f : 0.0f;
        if (pSel && pSel->GetFloat(Tile::eAlpha) != fAlpha)
            pSel->Set(Tile::eAlpha, fAlpha);
    }
    // The panel: the hovered row's description, and the reason it is greyed.
    const char* apNow[3] = {"", "", ""};
    if (iHover == PresetIndex())
    {
        apNow[0] = kConfig.pPresetLabel;
        apNow[1] = kConfig.pPresetHelp ? kConfig.pPresetHelp : "";
    }
    else if (iHover >= 0)
    {
        apNow[0] = kRows[iHover].pLabel;
        apNow[1] = kRows[iHover].pHelp ? kRows[iHover].pHelp : "";
        const char* pReason = Disabled(iHover);
        apNow[2] = pReason ? pReason : "";
    }
    static const char* const kapPanel[3] = {"sp_help_title", "sp_help_text", "sp_help_reason"};
    for (SInt32 k = 0; k < 3; k++)
        if (akShown[k] != apNow[k])
        {
            akShown[k] = apNow[k];
            if (Tile* pText = Named(kapPanel[k]))
                pText->Set(Tile::eString, apNow[k]);
        }
    // Footer: Apply while a row waits; the confirmation shows Keep in its place and hides Defaults.
    bool bPending = AnyPending();
    static const struct { const char* pName; SInt32 iMode; } kaFooter[] = {
        {"sp_apply", 1}, {"sp_keep", 2}, {"sp_defaults", 0}};
    for (const auto& kButton : kaFooter)
        if (Tile* pButton = Named(kButton.pName))
        {
            bool bShow = kButton.iMode == 1 ? bPending && !bConfirm : kButton.iMode == 2 ? bConfirm : !bConfirm;
            if ((pButton->GetFloat(Tile::eUser3) == 2.0f) != bShow)
            {
                pButton->Set(Tile::eUser3, TileBool(bShow));   // shown
                pButton->Set(Tile::eUser1, TileBool(bShow));   // and clickable
            }
        }
    if (Tile* pConfirm = Named("sp_confirm"))
    {
        if (bConfirm)
        {
            SInt32 iLeft = (SInt32)((uiConfirmEnd - GetTickCount() + 999) / 1000);
            if (iLeft != iShownLeft || pConfirm->GetFloat(Tile::eVisible) == 1.0f)
            {
                iShownLeft = iLeft;
                snprintf(acText, sizeof(acText), "Keep these settings? Reverting in %d s", (int)iLeft);
                pConfirm->Set(Tile::eString, acText);
            }
        }
        if ((pConfirm->GetFloat(Tile::eVisible) != 1.0f) != bConfirm)
            pConfirm->Set(Tile::eVisible, TileBool(bConfirm));
    }
}

// ---- input ---------------------------------------------------------------------------------------------------------

void SettingsPage::Idle()
{
    if (!pRoot)
        return;
    // The scroll bar moved the list (dragged, clicked, or a ScrollTo arriving).
    if (Tile* pScroll = Named("sp_scroll"))
    {
        SInt32 iRead = (SInt32)pScroll->GetFloat(Tile::eUser7);
        if (iRead != iScrollRead)
        {
            iScrollRead = iRead;
            iScroll = iRead;
        }
    }
    // Sliders: a value the player set (pointer on the slider, or dragging its marker) goes to the row; anything else
    // that moved one (a push arriving late, its track resized) is not a choice, and the row's value is shown again.
    UInt32 uiNow = GetTickCount();
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
    {
        RowTiles& kTile = kTiles[i];
        if (!kTile.pSlider || kTile.iVisible != 1)
            continue;
        SInt32 iRead = (SInt32)kTile.pSlider->GetFloat(Tile::eUser7);
        if (iRead == kTile.iSliderRead)
            continue;
        kTile.iSliderRead = iRead;
        bool bPlayer = (i == iDragRow && uiNow - uiDragTick < 500) || UnderMouse(kTile.pSlider);
        if (bPlayer && !Disabled(i))
        {
            if (Value(i) != iRead)
                SetValue(i, iRead);
            kTile.iSliderPushed = iRead;
        }
        else if (iRead != Value(i))
            kTile.iSliderPushed = SettingRow::kNone;   // Update pushes the value again
    }
    if (bConfirm && (SInt32)(uiNow - uiConfirmEnd) >= 0)
        RevertApply();   // no answer
    Update();
    if (bChanged && uiNow - uiLastCommit >= kConfig.uiCommitMs)
    {
        bChanged = false;
        uiLastCommit = uiNow;
        if (OnCommit)
            OnCommit();
    }
}

bool SettingsPage::Click(SInt32 aiID)
{
    if (aiID >= ID_TAB && aiID < ID_TAB + kConfig.iTabs)
    {
        SelectTab(aiID - ID_TAB);
        return true;
    }
    switch (aiID)
    {
    case ID_DEFAULTS:
        Defaults();
        return true;
    case ID_REVERT:
        Revert();
        return true;
    case ID_APPLY:
        Apply(true);
        return true;
    case ID_KEEP:
        Keep();
        return true;
    case ID_RETURN:
        Return();
        return true;
    }
    SInt32 iPart = 0;
    SInt32 iRow = RowOfID(aiID, iPart);
    if (iRow < 0)
        return aiID >= kFirstID;
    if (iRow < (SInt32)kRows.size() && kRows[iRow].eKind == SRK_SLIDER && iPart != 1 && iPart != 2)
        return true;   // a slider row: the slider takes the clicks
    StepRow(iRow, iPart != 1);   // the right arrow, or the row itself (A on the pad), steps up
    return true;
}

bool SettingsPage::Key(SInt32 aiKey)
{
    if (kConfig.iTabs <= 1)
        return false;
    if (aiKey == 'q' || aiKey == 'Q' || aiKey == 'e' || aiKey == 'E')
    {
        SelectTab(iTab + (aiKey == 'e' || aiKey == 'E' ? 1 : -1));
        InterfaceManager::PlayMenuSound(3);
        return true;
    }
    return false;
}

bool SettingsPage::Gamepad(Interface::enumGamepadButtons aeButton)
{
    if (!pRoot || (SInt32)Interface::GetTopMenuID() != kConfig.iMenuClass)
        return false;
    if (aeButton == Interface::eButtonLB || aeButton == Interface::eButtonRB)
    {
        if (kConfig.iTabs <= 1)
            return false;
        SelectTab(iTab + (aeButton == Interface::eButtonRB ? 1 : -1));
        InterfaceManager::PlayMenuSound(3);
        return true;
    }
    InterfaceManager* pInterface = InterfaceManager::Instance(false, true);
    SInt32 iHover = Hovered();
    SInt32 iRows = (SInt32)kRows.size();
    // The footer buttons shown, left to right, and the one with the focus.
    static const char* const kapFooter[] = {"sp_defaults", "sp_revert", "sp_apply", "sp_keep", "sp_return"};
    Tile* apFooter[5];
    SInt32 iFooter = 0, iFooterFocus = -1;
    for (const char* pName : kapFooter)
        if (Tile* pButton = Named(pName))
            if (pButton->GetFloat(Tile::eUser3) == 2.0f)
            {
                if (pInterface->GetMouseOverTarget() == pButton)
                    iFooterFocus = iFooter;
                apFooter[iFooter++] = pButton;
            }
    if (aeButton == Interface::eButtonDPadLeft || aeButton == Interface::eButtonDPadRight)
    {
        bool bRight = aeButton == Interface::eButtonDPadRight;
        if (iFooterFocus >= 0)
        {
            SInt32 iNext = Clamp(iFooterFocus + (bRight ? 1 : -1), 0, iFooter - 1);
            pInterface->SetCurrentFocusTarget(apFooter[iNext], 0xFDD, 0);
            return true;
        }
        if (iHover < 0)
            return false;
        StepRow(iHover, bRight);
        InterfaceManager::PlayMenuSound(3);
        return true;
    }
    if (aeButton == Interface::eButtonDPadUp || aeButton == Interface::eButtonDPadDown)
    {
        // Up and down walk the tab's rows; above the first is the preset row, below the last the footer.
        bool bDown = aeButton == Interface::eButtonDPadDown;
        SInt32 iTop = PresetCount() ? PresetIndex() : -1;
        SInt32 iFirst = -1, iLast = -1;
        for (SInt32 i = 0; i < iRows; i++)
            if (kRows[i].eTab == iTab && kTiles[i].pRow)
            {
                if (iFirst < 0)
                    iFirst = i;
                iLast = i;
            }
        const SInt32 kStay = -2, kFooter = -1;
        SInt32 iNext = kFooter;
        if (iFooterFocus >= 0)
            iNext = bDown ? kStay : iLast;
        else if (iHover >= 0 && iHover == iTop)
            iNext = bDown ? iFirst : kStay;
        else if (iHover >= 0)
        {
            for (SInt32 i = iHover + (bDown ? 1 : -1); i >= 0 && i < iRows; i += bDown ? 1 : -1)
                if (kRows[i].eTab == iTab && kTiles[i].pRow)
                {
                    iNext = i;
                    break;
                }
            if (iNext == kFooter && !bDown)
                iNext = iTop >= 0 ? iTop : kStay;
        }
        else
            iNext = bDown ? (iTop >= 0 ? iTop : iFirst) : iLast;   // nothing focused yet
        if (iNext >= 0)
            FocusRow(iNext);
        else if (iNext == kFooter && iFooter)
            pInterface->SetCurrentFocusTarget(apFooter[iFooter - 1], 0xFDD, 0);   // Return
        if (iNext != kStay)
            InterfaceManager::PlayMenuSound(3);
        return true;
    }
    return false;
}

// Dragging a slider's marker, or the list's scroll marker, as the retail lists do.
bool SettingsPage::StillDown(SInt32 aiID, Tile* apTile)
{
    SInt32 iPart = 0;
    SInt32 iRow = RowOfID(aiID, iPart);
    bool bSlider = iRow >= 0 && iRow < (SInt32)kRows.size() && iPart == 4;
    if (aiID != ID_SCROLL_MARKER && !bSlider)
        return false;
    Tile* pTrack = apTile ? apTile->GetParent() : 0;
    if (!pTrack || apTile->GetFloat(Tile::eUser8) == 0.0f)
        return true;
    if (bSlider)
    {
        if (Disabled(iRow))
            return true;
        iDragRow = iRow;
        uiDragTick = GetTickCount();
    }
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fPos = aiID == ID_SCROLL_MARKER
        ? ((float)pManager->GetCursorY() - pTrack->GetRealY()) / apTile->GetFloat(Tile::eUser8)
        : ((float)pManager->GetCursorX() - pTrack->GetRealX()) / apTile->GetFloat(Tile::eUser8);
    apTile->Set(Tile::eUser9, -1000000000.0f);
    apTile->Set(Tile::eUser9, (float)(int)fPos);
    apTile->Set(Tile::eUser9, 0.0f);
    return true;
}

void SettingsPage::Wheel()
{
    // A notch scrolls one row.
    ScrollTo(iScroll - (SInt32)InterfaceManager::Instance(false, true)->GetMouseWheel() / 120);
}

// ---- harness -------------------------------------------------------------------------------------------------------

void SettingsPage::Log() const
{
    char acValue[64];
    SInt32 iLevel = CurrentPreset();
    rhi::Log("%s: tab %s, preset %s, pending %d, confirm %d", kConfig.pMenuName,
        kConfig.iTabs > 1 ? kConfig.ppTabs[iTab] : "-",
        !PresetCount() ? "-" : iLevel < PresetCount() ? kConfig.ppPresets[iLevel] : "Custom", (int)AnyPending(),
        (int)bConfirm);
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
        if (kRows[i].eTab == iTab && kTiles[i].pRow)
        {
            ValueText(i, Value(i), acValue, sizeof(acValue));
            const char* pReason = Disabled(i);
            rhi::Log("%s:   %s%s = %s%s%s%s", kConfig.pMenuName, kRows[i].iParent >= 0 ? "  " : "", kRows[i].pLabel,
                acValue, IsPending(i) ? " *" : "", pReason ? "  [greyed: " : "", pReason ? pReason : "");
        }
}

void SettingsPage::Harness(const char* apCommand)
{
    char acWord[32] = {0}, acRest[96] = {0};
    sscanf(apCommand, "%31s %95[^\n]", acWord, acRest);
    if (!_stricmp(acWord, "Tab"))
        SelectTab(atoi(acRest));
    else if (!_stricmp(acWord, "Preset"))
        ApplyPreset(atoi(acRest));
    else if (!_stricmp(acWord, "Apply"))
        Apply(true);
    else if (!_stricmp(acWord, "Keep"))
        Keep();
    else if (!_stricmp(acWord, "Revert"))
        Revert();
    else if (!_stricmp(acWord, "Defaults"))
        Defaults();
    else if (!_stricmp(acWord, "Return"))
    {
        Log();
        Return();
        return;   // the menu closes
    }
    else if (!_stricmp(acWord, "Step") || !_stricmp(acWord, "Set") || !_stricmp(acWord, "Focus"))
    {
        // The label runs up to the last space; Step and Set take a number after it.
        bool bFocus = !_stricmp(acWord, "Focus");
        char* pSpace = strrchr(acRest, ' ');
        SInt32 iNumber = 0;
        if (!bFocus && pSpace)
        {
            iNumber = atoi(pSpace + 1);
            *pSpace = 0;
        }
        SInt32 iRow = Find(acRest);
        if (iRow >= 0 && kTiles[iRow].pRow)
        {
            if (kRows[iRow].eTab != iTab)
                SelectTab(kRows[iRow].eTab);
            FocusRow(iRow);
            if (!_stricmp(acWord, "Set"))
                SetValue(iRow, iNumber);
            for (SInt32 k = 0; !_stricmp(acWord, "Step") && k < (iNumber < 0 ? -iNumber : iNumber); k++)
                StepRow(iRow, iNumber > 0);
        }
        else
            rhi::Log("%s: no row '%s'", kConfig.pMenuName, acRest);
    }
    if (!_stricmp(acWord, "Log") || !_stricmp(acWord, "Step") || !_stricmp(acWord, "Set") || !_stricmp(acWord, "Preset"))
        Log();
}
#endif
