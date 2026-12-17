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

// Every size and gap of a settings page, in canvas units (openspec: settings-page). The XML template holds none of its
// own: XML() fills its %KEYS% from here, and ComputeLayout places the parts that follow the canvas.
struct Metrics
{
    float fMargin = 32.0f;          // canvas edge to frame (the frame art reaches about 30 past its rect)
    float fPad = 24.0f;             // frame edge to its contents
    float fTabH = 52.0f;
    float fTabGap = 10.0f;          // tab bar to the preset row (or the list)
    float fListGap = 8.0f;          // preset row to the list
    float fLineH = 4.0f;            // the rules under the tabs and the headings
    float fRowPitch = 46.0f;
    float fIndent = 34.0f;          // a child row's label
    float fLabelX = 8.0f;
    float fLabelW = 460.0f;         // the label column when nothing is measured ("Screen-Space Reflections", indented)
    float fLabelGap = 24.0f;        // label column to the left arrow
    float fControlW = 400.0f;       // left arrow, value box, right arrow
    float fArrowW = 121.0f, fArrowH = 36.0f;
    float fRightArrowFromRight = 130.0f;
    float fValueFromRight = 205.0f; // the value column's centre, between the arrows
    float fBarFromRight = 279.0f;   // a slider's bar runs between the arrows ...
    float fBarW = 148.0f;
    float fBarY = 38.0f;            // ... under the value
    float fBarH = 5.0f;
    float fSliderLift = 4.0f;       // a slider row's value sits this much higher, clear of its bar
    float fScrollW = 32.0f;
    float fScrollGap = 24.0f;       // rows to the scroll bar
    float fPanelGap = 40.0f;        // list (scroll bar included) to the description panel
    float fPanelMin = 320.0f, fPanelMax = 600.0f;
    float fStackPanelH = 120.0f;    // the panel under the list when it does not fit beside it
    float fStackGap = 8.0f;
    float fFrameMaxW = 1600.0f, fFrameMaxH = 900.0f;
    float fFooterH = 70.0f;
    float fButtonGap = 12.0f;
    float fButtonBottom = 16.0f;
    float fButtonW = 172.0f;        // button_long until its tile reports its own size
    float fHelpGap = 16.0f, fReasonGap = 24.0f;
    float fHeadingInset = 60.0f;
    float fRuleY = 6.0f;
    float fSelX = -8.0f, fSelY = -9.0f, fSelExtraW = 12.0f, fSelH = 64.0f;   // the selection bar around a row
    float fSelEndW = 104.0f, fSelEndOverlap = 100.0f;                        // its cut end, as in the retail menus
    float fTabSelInset = 20.0f, fTabSelX = 4.0f, fTabSelY = -6.0f;
    float fFitFloor = 0.8f;         // a page never draws below this share of the UI Scale's size
    SInt32 iMinRows = 9;            // rows a layout form must show to be chosen (a pinned row above the preset counts)
};
const Metrics kM;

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
// headings are instanced from the templates. %NAME%, %CLASS%, %TABS%, %BUTTONS% and every size key (from kM) are filled
// in by XML(); the parts that follow the canvas (frame, list, panel, footer) start at 0 and are placed by Layout.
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
	<!-- The page's scale about the canvas centre (InterfaceManager::QMenuFit reads it). -->
	<rect name="sp_fit">
		<visible> &false; </visible>
		<user0> 1 </user0>
	</rect>
	<rect name="sp_frame">
		<include src="generic_background.xml"/>
		<user0> 0 </user0>
		<user1> 0 </user1>
		<user2> 0 </user2>
		<user3> 0 </user3>
		<x> <copy src="screen()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
		<y> <copy src="screen()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
		<depth> 1 </depth>
		<rect name="sp_tabs">
			<locus> &true; </locus>
			<x> %TABS_X% </x> <y> 0 </y> <depth> 2 </depth>
			<width> <copy src="parent()" trait="width"/> <sub> %TABS_INSET% </sub> </width>
			<height> %TAB_H% </height>
			%TABS%
		</rect>
		<image name="sp_tab_line">
			<filename> \Menus\Shared\horizontal_scrollbar_line.dds </filename>
			<repeathorizontal> &true; </repeathorizontal>
			<alpha> 96 </alpha>
			<x> %PAD% </x> <y> %TAB_LINE_Y% </y> <depth> 2 </depth>
			<width> <copy src="parent()" trait="width"/> <sub> %PAD2% </sub> </width>
			<height> %LINE_H% </height>
		</image>
		<rect name="sp_list">
			<id> %LIST% </id>
			<target> &true; </target>
			<locus> &true; </locus>
			<x> 0 </x> <y> 0 </y> <depth> 2 </depth>
			<width> <copy src="parent()" trait="user2"/> </width>
			<height> <copy src="parent()" trait="user3"/> </height>
			<user0> 0 </user0>
			<image name="sp_scroll">
				<include src="vert_floating_scroll.xml"/>
				<id> %SCROLL% </id>
				<depth> 4 </depth>
				<x> <copy src="parent()" trait="user0"/> </x>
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
			<x> 0 </x> <y> 0 </y> <depth> 2 </depth>
			<width> 0 </width>
			<height> 0 </height>
			<text name="sp_help_title">
				<font> 1 </font>
				<string> </string>
				<red> 117 </red> <green> 59 </green> <blue> 33 </blue> <alpha> 255 </alpha>
				<x> 0 </x> <y> 0 </y> <depth> 3 </depth>
				<wrapwidth> %PANEL_MIN% </wrapwidth>
			</text>
			<text name="sp_help_text">
				<font> 1 </font>
				<string> </string>
				<red> 117 </red> <green> 59 </green> <blue> 33 </blue> <alpha> 255 </alpha>
				<x> 0 </x> <y> <copy src="sibling(sp_help_title)" trait="height"/> <add> %HELP_GAP% </add> </y> <depth> 3 </depth>
				<wrapwidth> %PANEL_MIN% </wrapwidth>
			</text>
			<text name="sp_help_reason">
				<font> 1 </font>
				<string> </string>
				<red> 150 </red> <green> 30 </green> <blue> 20 </blue> <alpha> 255 </alpha>
				<x> 0 </x>
				<y> <copy src="sibling(sp_help_text)" trait="y"/> <add src="sibling(sp_help_text)" trait="height"/> <add> %REASON_GAP% </add> </y>
				<depth> 3 </depth>
				<wrapwidth> %PANEL_MIN% </wrapwidth>
			</text>
		</rect>
		<text name="sp_confirm">
			<font> 1 </font>
			<visible> &false; </visible>
			<string> </string>
			<red> 150 </red> <green> 30 </green> <blue> 20 </blue> <alpha> 255 </alpha>
			<x> 0 </x> <y> 0 </y>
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
			<width> <copy src="parent()" trait="width"/> <sub> %HEADING_INSET% </sub> </width>
			<height> %ROW_PITCH% </height>
			<user0> </user0>
			<text name="sp_heading_text">
				<font> 1 </font>
				<string> <copy src="parent()" trait="user0"/> </string>
				<red> 117 </red> <green> 59 </green> <blue> 33 </blue> <alpha> 255 </alpha>
				<x> 0 </x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <sub> %RULE_Y% </sub> </y>
				<depth> 3 </depth>
			</text>
			<image name="sp_heading_line">
				<filename> \Menus\Shared\horizontal_scrollbar_line.dds </filename>
				<repeathorizontal> &true; </repeathorizontal>
				<alpha> 128 </alpha>
				<x> 0 </x>
				<y> <copy src="parent()" trait="height"/> <sub> %RULE_Y% </sub> </y>
				<width> <copy src="parent()" trait="width"/> </width>
				<height> %LINE_H% </height>
				<depth> 3 </depth>
			</image>
		</rect>
	</template>
	<!-- A row. user0 greyed (0/1), user1 indent, user2 label, user3 value text, user4 slider row (0/1), user5 highlighted.
	     Every row has the same control area: left arrow, value, right arrow. A slider row adds a bar under its value. -->
	<template name="sp_row">
		<rect name="sp_row">
			<target> &true; </target>
			<locus> &true; </locus>
			<depth> 2 </depth>
			<width> %ROW_W% </width>
			<height> %ROW_PITCH% </height>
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
				<width> <copy src="parent()" trait="width"/> <add> %SEL_EXTRA_W% </add> </width>
				<height> %SEL_H% </height>
				<x> %SEL_X% </x> <y> %SEL_Y% </y> <depth> 1 </depth>
				<image name="sp_row_sel_end">
					<filename> Menus\Dialog\dialog_selection_cut.dds </filename>
					<width> %SEL_END_W% </width> <height> %SEL_H% </height>
					<x> <copy src="parent()" trait="width"/> <sub> %SEL_END_OVERLAP% </sub> </x>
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
				<x> <copy src="parent()" trait="user1"/> <add> %LABEL_X% </add> </x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				<depth> 3 </depth>
			</text>
			<image name="sp_row_left">
				<filename> \Menus\Shared\shared_arrow_left.dds </filename>
				<target> <copy> 2 </copy> <sub src="parent()" trait="user0"/> <max> 1 </max> </target>
				<alpha> <copy> 255 </copy> <sub> <copy src="parent()" trait="user0"/> <mul> 155 </mul> </sub> </alpha>
				<width> %ARROW_W% </width> <height> %ARROW_H% </height>
				<x> <copy src="parent()" trait="width"/> <sub> %CONTROL_W% </sub> </x>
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
				<x> <copy src="parent()" trait="width"/> <sub> %VALUE_FROM_RIGHT% </sub> </x>
				<y>
					<copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div>
					<sub> <copy src="parent()" trait="user4"/> <mul> %SLIDER_LIFT% </mul> </sub>
				</y>
				<depth> 3 </depth>
			</text>
			<image name="sp_row_right">
				<filename> \Menus\Shared\shared_arrow_right.dds </filename>
				<target> <copy> 2 </copy> <sub src="parent()" trait="user0"/> <max> 1 </max> </target>
				<alpha> <copy> 255 </copy> <sub> <copy src="parent()" trait="user0"/> <mul> 155 </mul> </sub> </alpha>
				<width> %ARROW_W% </width> <height> %ARROW_H% </height>
				<x> <copy src="parent()" trait="width"/> <sub> %RIGHT_ARROW_FROM_RIGHT% </sub> </x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				<depth> 4 </depth>
				<clicksound> 3 </clicksound>
			</image>
			<image name="sp_row_bar">
				<filename> \Menus\Shared\horizontal_scrollbar_line.dds </filename>
				<repeathorizontal> &true; </repeathorizontal>
				<visible> <copy src="parent()" trait="user4"/> <add> 1 </add> </visible>
				<alpha> <copy> 110 </copy> <sub> <copy src="parent()" trait="user0"/> <mul> 60 </mul> </sub> </alpha>
				<x> <copy src="parent()" trait="width"/> <sub> %BAR_FROM_RIGHT% </sub> </x>
				<y> %BAR_Y% </y>
				<width> %BAR_W% </width> <height> %BAR_H% </height>
				<depth> 3 </depth>
			</image>
			<image name="sp_row_fill">
				<filename> \Menus\Shared\horizontal_scrollbar_line.dds </filename>
				<repeathorizontal> &true; </repeathorizontal>
				<visible> <copy src="parent()" trait="user4"/> <add> 1 </add> </visible>
				<alpha> <copy> 255 </copy> <sub> <copy src="parent()" trait="user0"/> <mul> 155 </mul> </sub> </alpha>
				<x> <copy src="parent()" trait="width"/> <sub> %BAR_FROM_RIGHT% </sub> </x>
				<y> %BAR_Y% </y>
				<width> 0 </width> <height> %BAR_H% </height>
				<depth> 4 </depth>
			</image>
			<!-- Clicking or dragging a slider row between its arrows sets the value from the pointer. -->
			<rect name="sp_row_drag">
				<target> <copy src="parent()" trait="user4"/> <add> 1 </add> </target>
				<x> <copy src="parent()" trait="width"/> <sub> %BAR_FROM_RIGHT% </sub> </x>
				<y> 0 </y>
				<width> %BAR_W% </width> <height> %ROW_PITCH% </height>
				<depth> 5 </depth>
			</rect>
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

SInt32 SettingsPage::FixedRows() const
{
    SInt32 n = PresetCount() > 0 ? 1 : 0;
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
        n += Pinned(i);
    return n;
}

const char* SettingsPage::Disabled(SInt32 aiRow) const
{
    const SettingRow& kRow = kRows[aiRow];
    if (kConfig.pfnForced)
        if (const char* pReason = kConfig.pfnForced(*this, aiRow))
            return pReason;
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
    // A choice whose stored value is none of its steps (set in the ini or F10): Custom, the value left as it is.
    if (kRow.eKind == SRK_CHOICE && !kRow.Count && kRow.piSteps && kRow.iSteps > 0)
    {
        bool bStep = false;
        for (SInt32 i = 0; i < kRow.iSteps && !bStep; i++)
            bStep = kRow.piSteps[i] == aiValue;
        if (!bStep)
        {
            snprintf(apText, auiSize, "Custom");
            return;
        }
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

SInt32 SettingsPage::DefaultOf(SInt32 aiRow) const
{
    SInt32 iLevel = kConfig.pfnDefaultPreset ? kConfig.pfnDefaultPreset() : -1;
    const SettingRow& kRow = kRows[aiRow];
    if (iLevel >= 0 && iLevel < SettingRow::kMaxPresets && kRow.Covered() && kRow.aiPreset[iLevel] != SettingRow::kNone)
        return kRow.aiPreset[iLevel];
    return kRow.iDefault;
}

void SettingsPage::Defaults()
{
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
        if (kRows[i].eTab == iTab && !Pinned(i) && Shown(i) && Value(i) != DefaultOf(i))
            SetValue(i, DefaultOf(i));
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
    SelfCheckLayout();
    if (OnSelfCheckDone)
        OnSelfCheckDone();
}

// The layout for every aspect from 4:3 to 32:9 at every UI Scale from 75% to 150%, as numbers (openspec:
// settings-page): inside the canvas, no overlaps, the fit floor, full size on 16:9 at 100%, nine rows on 16:9 at 150%,
// no fewer rows at a smaller UI Scale, one value column.
void SettingsPage::SelfCheckLayout()
{
    static const struct { const char* pName; float fAspect; } kaAspects[] = {
        {"4:3", 4.0f / 3.0f}, {"16:10", 1.6f}, {"16:9", 16.0f / 9.0f}, {"21:9", 21.0f / 9.0f}, {"32:9", 32.0f / 9.0f}};
    static const SInt32 kaiScales[] = {75, 100, 125, 150};
    SInt32 iCanvases = 0, iFailures = 0;
    char acFirst[200] = {0};
    auto Fail = [&](const char* apWhat, const char* apAspect, SInt32 aiScale, const LayoutOut& akL) {
        if (!iFailures++)
            snprintf(acFirst, sizeof(acFirst), "%s at %s %d%% (form %d, fit %.3f, frame %.0fx%.0f in %.0fx%.0f, %d rows)",
                apWhat, apAspect, (int)aiScale, (int)akL.eForm, akL.fFit, akL.fFrameW, akL.fFrameH, akL.fVirtW,
                akL.fVirtH, (int)akL.iSlots);
    };
    if (kM.fBarFromRight - kM.fBarW * 0.5f != kM.fValueFromRight)
        Fail("slider bar not centred on the value column", "-", 0, kLayout);
    for (const auto& kAspect : kaAspects)
    {
        SInt32 iRowsBefore = 0x7FFF;   // a smaller UI Scale shows at least as many rows (scales run 75 to 150)
        for (SInt32 iScale : kaiScales)
        {
            iCanvases++;
            float fH = 960.0f * 100.0f / (float)iScale;
            LayoutIn kIn = {fH * kAspect.fAspect, fH, FixedRows(), fLabelW > 0.0f ? fLabelW : 0.0f};
            LayoutOut L = ComputeLayout(kIn);
            bool b169 = !strcmp(kAspect.pName, "16:9");
            if (!L.bFits || L.fFit < kM.fFitFloor - 0.0005f)
                Fail("does not fit", kAspect.pName, iScale, L);
            else if (L.fFrameW > L.fVirtW - 2.0f * kM.fMargin + 0.5f || L.fFrameH > L.fVirtH - 2.0f * kM.fMargin + 0.5f)
                Fail("frame outside the canvas", kAspect.pName, iScale, L);
            else if (L.eForm != LF_STACKED && L.fListX + L.fListW + kM.fPanelGap > L.fPanelX + 0.5f)
                Fail("list overlaps the panel", kAspect.pName, iScale, L);
            else if (L.eForm == LF_STACKED && L.fListY + L.fListH > L.fPanelY + 0.5f)
                Fail("list overlaps the panel", kAspect.pName, iScale, L);
            else if (L.fPanelY + L.fPanelH > L.fFrameH - kM.fFooterH + 0.5f || L.fPanelW < kM.fPanelMin - 0.5f)
                Fail("panel overlaps the footer or is too narrow", kAspect.pName, iScale, L);
            else if (L.fScrollX + kM.fScrollW > L.fListW + 0.5f || L.fScrollX - L.fRowW != kM.fScrollGap)
                Fail("scroll bar gap", kAspect.pName, iScale, L);
            else if (L.fValueX != L.fRowW - kM.fValueFromRight)
                Fail("value column", kAspect.pName, iScale, L);
            else if (b169 && iScale == 100 && L.fFit != 1.0f)
                Fail("16:9 at 100% is shrunk", kAspect.pName, iScale, L);
            else if (b169 && iScale == 150 && L.iSlots < kM.iMinRows)
                Fail("fewer than nine rows", kAspect.pName, iScale, L);
            else if (L.iSlots > iRowsBefore)
                Fail("more rows than at a smaller UI Scale", kAspect.pName, iScale, L);
            iRowsBefore = L.iSlots;
        }
    }
    if (iFailures)
        rhi::Log("settings layout: %d of %d canvases FAILED, first: %s", (int)iFailures, (int)iCanvases, acFirst);
    else
        rhi::Log("settings layout: %d canvases ok", (int)iCanvases);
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
            "<width> <copy src=\"parent()\" trait=\"width\"/> <div> %d </div> </width><height> %g </height>"
            "<x> <copy src=\"me()\" trait=\"width\"/> <mul> %d </mul> </x><y> 0 </y>"
            "<image name=\"sp_tab%d_sel\"><filename> Menus\\Dialog\\dialog_selection_full.dds </filename>"
            "<alpha> 0 </alpha>"
            "<width> <copy src=\"parent()\" trait=\"width\"/> <sub> %g </sub> </width><height> %g </height>"
            "<x> %g </x><y> %g </y><depth> 1 </depth></image>"
            "<text name=\"sp_tab%d_text\"><font> 1 </font><string>%s</string><justify> &center; </justify>"
            "<red> 117 </red><green> 59 </green><blue> 33 </blue><alpha> 255 </alpha>"
            "<x> <copy src=\"parent()\" trait=\"width\"/> <div> 2 </div> </x>"
            "<y> <copy src=\"parent()\" trait=\"height\"/> <sub src=\"me()\" trait=\"height\"/> <div> 2 </div> </y>"
            "<depth> 3 </depth></text></rect>",
            (int)i, (int)(ID_TAB + i), (int)kConfig.iTabs, kM.fTabH, (int)i, (int)i, kM.fTabSelInset, kM.fSelH,
            kM.fTabSelX, kM.fTabSelY, (int)i, kConfig.ppTabs[i]);
        kTabs += ac;
    }
    // Footer buttons; Layout puts each in its slot (Defaults and Revert left, Apply or Keep and Return right).
    struct Button { const char* pName; SInt32 iID; const char* pText; };
    static const Button kaButtons[] = {
        {"sp_defaults", ID_DEFAULTS, "Defaults"},
        {"sp_revert", ID_REVERT, "Revert"},
        {"sp_apply", ID_APPLY, "Apply"},
        {"sp_keep", ID_KEEP, "Keep"},
        {"sp_return", ID_RETURN, "Return"},
    };
    std::string kButtons;
    for (const Button& kButton : kaButtons)
    {
        snprintf(ac, sizeof(ac),
            "<image name=\"%s\"><include src=\"button_long.xml\"/><id> %d </id><depth> 3 </depth>"
            "<x> 0 </x><y> 0 </y>"
            "<clicksound> 2 </clicksound><user0>%s</user0><user3> &true; </user3></image>",
            kButton.pName, (int)kButton.iID, kButton.pText);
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
    // The sizes, every occurrence.
    const struct { const char* pKey; float fValue; } kaSizes[] = {
        {"%TABS_X%", kM.fPad * 0.5f}, {"%TABS_INSET%", kM.fPad}, {"%TAB_H%", kM.fTabH},
        {"%TAB_LINE_Y%", kM.fTabH + 2.0f}, {"%PAD%", kM.fPad}, {"%PAD2%", kM.fPad * 2.0f}, {"%LINE_H%", kM.fLineH},
        {"%PANEL_MIN%", kM.fPanelMin}, {"%HELP_GAP%", kM.fHelpGap}, {"%REASON_GAP%", kM.fReasonGap},
        {"%HEADING_INSET%", kM.fHeadingInset}, {"%ROW_PITCH%", kM.fRowPitch}, {"%RULE_Y%", kM.fRuleY},
        {"%ROW_W%", kM.fLabelW + kM.fLabelGap + kM.fControlW}, {"%SEL_EXTRA_W%", kM.fSelExtraW},
        {"%SEL_H%", kM.fSelH}, {"%SEL_X%", kM.fSelX}, {"%SEL_Y%", kM.fSelY}, {"%SEL_END_W%", kM.fSelEndW},
        {"%SEL_END_OVERLAP%", kM.fSelEndOverlap}, {"%LABEL_X%", kM.fLabelX}, {"%ARROW_W%", kM.fArrowW},
        {"%ARROW_H%", kM.fArrowH}, {"%CONTROL_W%", kM.fControlW}, {"%VALUE_FROM_RIGHT%", kM.fValueFromRight},
        {"%SLIDER_LIFT%", kM.fSliderLift}, {"%RIGHT_ARROW_FROM_RIGHT%", kM.fRightArrowFromRight},
        {"%BAR_FROM_RIGHT%", kM.fBarFromRight}, {"%BAR_Y%", kM.fBarY}, {"%BAR_W%", kM.fBarW}, {"%BAR_H%", kM.fBarH},
    };
    for (const auto& kSize : kaSizes)
    {
        snprintf(ac, sizeof(ac), "%g", kSize.fValue);
        for (size_t uiAt; (uiAt = kText.find(kSize.pKey)) != std::string::npos;)
            kText.replace(uiAt, strlen(kSize.pKey), ac);
    }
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
        bool bFixed = bPreset || Pinned(i);   // drawn in the frame above the list, on every tab
        Tile* pTile = pHost->RenderTemplate(bFixed ? pFrame : pList, "sp_row", 0);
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
        pTile->Set(Tile::eUser1, pRow && pRow->iParent >= 0 ? kM.fIndent : 0.0f);
        if (pRow && pRow->eKind == SRK_SLIDER)
        {
            pTile->Set(Tile::eUser4, 1.0f);
            kTile.pSlider = pTile->GetChildByName("sp_row_fill");
            if (Tile* pDrag = pTile->GetChildByName("sp_row_drag"))
                pDrag->Set(Tile::eID, (float)(iBase + 3));   // clicks and drags between the arrows
        }
        if (bFixed)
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
    fLabelW = -1.0f;
    iFocus = -1;
    iCursorX = iCursorY = -1;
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

// The list rows a form needs: kM.iMinRows, less the pinned rows above the preset row (they are rows in view too).
static SInt32 NeededRows(SInt32 aiFixed) { return kM.iMinRows - (aiFixed > 1 ? aiFixed - 1 : 0); }

// One form in a canvas: false when it does not fit there with the rows it needs.
static bool TryForm(SInt32 aeForm, float afW, float afH, float afLabelW, SInt32 aiFixed,
    SettingsPage::LayoutOut& rkOut)
{
    float fRowW = afLabelW + kM.fLabelGap + kM.fControlW;
    float fListW = fRowW + kM.fScrollGap + kM.fScrollW;
    float fTop = kM.fTabH + kM.fTabGap + aiFixed * kM.fRowPitch + kM.fListGap;
    float fAvailW = afW - 2.0f * kM.fMargin, fAvailH = afH - 2.0f * kM.fMargin;
    float fFrameH = fAvailH < kM.fFrameMaxH ? fAvailH : kM.fFrameMaxH;
    float fFrameW, fPanelW, fListH;
    if (aeForm == SettingsPage::LF_STACKED)
    {
        fFrameW = fListW + 2.0f * kM.fPad;
        fPanelW = fListW;
        fListH = fFrameH - fTop - kM.fFooterH - kM.fStackPanelH - kM.fStackGap;
    }
    else
    {
        float fInner = (fAvailW < kM.fFrameMaxW ? fAvailW : kM.fFrameMaxW) - 2.0f * kM.fPad;
        fPanelW = fInner - fListW - kM.fPanelGap;
        if (fPanelW < kM.fPanelMin)
            return false;
        if (fPanelW > kM.fPanelMax)
            fPanelW = kM.fPanelMax;
        fFrameW = 2.0f * kM.fPad + fListW + kM.fPanelGap + fPanelW;
        fListH = fFrameH - fTop - kM.fFooterH;
    }
    SInt32 iSlots = fListH > 0.0f ? (SInt32)(fListH / kM.fRowPitch) : 0;
    rkOut.eForm = aeForm;
    rkOut.fVirtW = afW;
    rkOut.fVirtH = afH;
    rkOut.fFrameW = fFrameW;
    rkOut.fFrameH = fFrameH;
    rkOut.fListX = kM.fPad;
    rkOut.fListY = fTop;
    rkOut.fListW = fListW;
    rkOut.iSlots = iSlots < 3 ? 3 : iSlots;
    rkOut.fListH = rkOut.iSlots * kM.fRowPitch;
    rkOut.fRowW = fRowW;
    rkOut.fScrollX = fRowW + kM.fScrollGap;
    rkOut.fValueX = fRowW - kM.fValueFromRight;
    if (aeForm == SettingsPage::LF_STACKED)
    {
        rkOut.fPanelX = kM.fPad;
        rkOut.fPanelY = fTop + rkOut.fListH + kM.fStackGap;
        rkOut.fPanelW = fPanelW;
        rkOut.fPanelH = kM.fStackPanelH;
    }
    else
    {
        rkOut.fPanelX = kM.fPad + fListW + kM.fPanelGap;
        rkOut.fPanelY = kM.fTabH + kM.fTabGap + kM.fListGap;
        rkOut.fPanelW = fPanelW;
        rkOut.fPanelH = fFrameH - rkOut.fPanelY - kM.fFooterH;
    }
    return fFrameW <= fAvailW + 0.5f && iSlots >= NeededRows(aiFixed);
}

// The forms in order: side by side (wide, or compact with a measured label column), the panel under the list, then the
// same shrunk by a fit of at least kM.fFitFloor. Layout changes come before shrinking.
SettingsPage::LayoutOut SettingsPage::ComputeLayout(const LayoutIn& akIn)
{
    LayoutOut kOut = {};
    float fDefault = kM.fLabelW;
    float fMeasured = akIn.fLabelW > 0.0f ? akIn.fLabelW : fDefault;
    float fW = akIn.fCanvasW, fH = akIn.fCanvasH;
    kOut.fFit = 1.0f;
    kOut.bFits = true;
    if (TryForm(LF_WIDE, fW, fH, fDefault > fMeasured ? fDefault : fMeasured, akIn.iFixed, kOut))
        return kOut;
    if (fMeasured < fDefault && TryForm(LF_WIDE, fW, fH, fMeasured, akIn.iFixed, kOut))
    {
        kOut.eForm = LF_COMPACT;
        return kOut;
    }
    if (TryForm(LF_STACKED, fW, fH, fMeasured, akIn.iFixed, kOut))
        return kOut;
    float fTop = kM.fTabH + kM.fTabGap + akIn.iFixed * kM.fRowPitch + kM.fListGap;
    float fListW = fMeasured + kM.fLabelGap + kM.fControlW + kM.fScrollGap + kM.fScrollW;
    for (SInt32 eForm : {(SInt32)LF_COMPACT, (SInt32)LF_STACKED})
    {
        bool bStacked = eForm == LF_STACKED;
        float fNeedW = 2.0f * (kM.fMargin + kM.fPad) + fListW + (bStacked ? 0.0f : kM.fPanelGap + kM.fPanelMin);
        float fNeedH = 2.0f * kM.fMargin + fTop + kM.fFooterH + NeededRows(akIn.iFixed) * kM.fRowPitch
            + (bStacked ? kM.fStackPanelH + kM.fStackGap : 0.0f);
        float fFit = fW / fNeedW < fH / fNeedH ? fW / fNeedW : fH / fNeedH;
        if (fFit > 1.0f)
            fFit = 1.0f;
        fFit *= 0.999f;   // the shrunk canvas holds the form with room for rounding
        if (fFit < kM.fFitFloor)
            continue;
        if (TryForm(bStacked ? LF_STACKED : LF_WIDE, fW / fFit, fH / fFit, fMeasured, akIn.iFixed, kOut))
        {
            kOut.eForm = eForm;
            kOut.fFit = fFit;
            return kOut;
        }
    }
    // Nothing fits at the floor: the stacked form at the floor, reported as not fitting.
    TryForm(LF_STACKED, fW / kM.fFitFloor, fH / kM.fFitFloor, fMeasured, akIn.iFixed, kOut);
    kOut.fFit = kM.fFitFloor;
    kOut.bFits = false;
    return kOut;
}

// The widest label of the page with its indent, as drawn; 0 until the label tiles report a width.
float SettingsPage::MeasureLabels() const
{
    float fMax = 0.0f;
    for (SInt32 i = 0; i < (SInt32)kRows.size() && i < (SInt32)kTiles.size(); i++)
        if (Tile* pRow = kTiles[i].pRow)
            if (Tile* pLabel = pRow->GetChildByName("sp_row_label"))
            {
                float fW = pLabel->GetFloat(Tile::eWidth);
                if (fW <= 0.0f)
                    return 0.0f;
                fW += kM.fLabelX + (kRows[i].iParent >= 0 ? kM.fIndent : 0.0f);
                fMax = fW > fMax ? fW : fMax;
            }
    return fMax > 0.0f ? (float)(SInt32)(fMax + 1.0f) : 0.0f;
}

// Lays the page out for the canvas (it follows the window and UI Scale): frame, list, panel, footer and the fit.
void SettingsPage::Layout()
{
    float fW = InterfaceManager::GetScreenWidth(), fH = InterfaceManager::GetScreenHeight();
    float fLabel = MeasureLabels();
    if (fW == fCanvasW && fH == fCanvasH && fLabel == fLabelW)
        return;
    fCanvasW = fW;
    fCanvasH = fH;
    fLabelW = fLabel;
    LayoutIn kIn = {fW, fH, FixedRows(), fLabel};
    kLayout = ComputeLayout(kIn);
    const LayoutOut& L = kLayout;
    iSlots = L.iSlots;
    if (Tile* pFit = Named("sp_fit"))
        pFit->Set(Tile::eUser0, L.fFit);
    if (Tile* pFrame = Named("sp_frame"))
    {
        pFrame->Set(Tile::eUser0, L.fFrameW);
        pFrame->Set(Tile::eUser1, L.fFrameH);
        pFrame->Set(Tile::eUser2, L.fListW);
        pFrame->Set(Tile::eUser3, L.fListH);
    }
    if (Tile* pList = Named("sp_list"))
    {
        pList->Set(Tile::eX, L.fListX);
        pList->Set(Tile::eY, L.fListY);
        pList->Set(Tile::eUser0, L.fScrollX);
    }
    if (Tile* pPanel = Named("sp_panel"))
    {
        pPanel->Set(Tile::eX, L.fPanelX);
        pPanel->Set(Tile::eY, L.fPanelY);
        pPanel->Set(Tile::eWidth, L.fPanelW);
        pPanel->Set(Tile::eHeight, L.fPanelH);
    }
    static const char* const kapPanel[] = {"sp_help_title", "sp_help_text", "sp_help_reason"};
    for (const char* pName : kapPanel)
        if (Tile* pText = Named(pName))
            pText->Set(Tile::eWrapWidth, L.fPanelW);
    if (Tile* pScroll = Named("sp_scroll"))
        pScroll->Set(Tile::eUser8, (float)iSlots);
    // Footer slots: Defaults and Revert from the left, Return and Apply (Keep in its place) from the right.
    Tile* pReturn = Named("sp_return");
    float fButtonW = pReturn && pReturn->GetFloat(Tile::eWidth) > 0.0f ? pReturn->GetFloat(Tile::eWidth) : kM.fButtonW;
    float fButtonH = pReturn ? pReturn->GetFloat(Tile::eHeight) : 0.0f;
    float fButtonY = L.fFrameH - fButtonH - kM.fButtonBottom;
    const struct { const char* pName; float fX; } kaSlots[] = {
        {"sp_defaults", kM.fPad},
        {"sp_revert", kM.fPad + fButtonW + kM.fButtonGap},
        {"sp_apply", L.fFrameW - kM.fPad - 2.0f * fButtonW - kM.fButtonGap},
        {"sp_keep", L.fFrameW - kM.fPad - 2.0f * fButtonW - kM.fButtonGap},
        {"sp_return", L.fFrameW - kM.fPad - fButtonW},
    };
    for (const auto& kSlot : kaSlots)
        if (Tile* pButton = Named(kSlot.pName))
        {
            pButton->Set(Tile::eX, kSlot.fX);
            pButton->Set(Tile::eY, fButtonY);
        }
    if (Tile* pConfirm = Named("sp_confirm"))
    {
        // During the confirmation Defaults is hidden: the line takes the left of the footer.
        pConfirm->Set(Tile::eX, kM.fPad);
        pConfirm->Set(Tile::eY, fButtonY - kM.fRowPitch);
    }
    float fFixedY = kM.fTabH + kM.fTabGap;   // pinned rows, then the preset row, above the list
    for (SInt32 i = 0; i <= (SInt32)kRows.size(); i++)
        if (kTiles[i].pRow && (i == PresetIndex() ? false : Pinned(i)))
        {
            kTiles[i].pRow->Set(Tile::eX, L.fListX);
            kTiles[i].pRow->Set(Tile::eY, fFixedY);
            fFixedY += kM.fRowPitch;
        }
    RowTiles& kPreset = kTiles[PresetIndex()];
    if (kPreset.pRow)
    {
        kPreset.pRow->Set(Tile::eX, L.fListX);
        kPreset.pRow->Set(Tile::eY, fFixedY);
        kPreset.pRow->Set(Tile::eWidth, L.fRowW);
    }
    for (SInt32 i = 0; i < (SInt32)kTiles.size(); i++)
    {
        RowTiles& kTile = kTiles[i];
        if (kTile.pRow && &kTile != &kPreset)
            kTile.pRow->Set(Tile::eWidth, L.fRowW);
        kTile.iVisible = kTile.iHeadingVisible = -1;   // placed again
        kTile.fY = -1.0f;
        kTile.iSliderPushed = SettingRow::kNone;      // the fill follows the new width
    }
    ScrollTo(iScroll);   // the bar's range follows the rows that fit
    // The menu takes its new size and fit when its root updates (InterfaceManager::QMenuFit reads sp_fit).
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
    // The pad focuses the tab's first row; for the mouse no row has the focus until it moves over one.
    iFocus = -1;
    if (Controls::PadUI())
        for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
            if (InList(i))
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
    iFocus = aiRow;
    if (aiRow != PresetIndex() && !Pinned(aiRow))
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

// A slider row's fill bar: its share of the bar is the value's share of the range.
void SettingsPage::PushSlider(RowTiles& akTile, SInt32 aiValue)
{
    SInt32 iRow = (SInt32)(&akTile - &kTiles[0]);
    const SettingRow& kRow = kRows[iRow];
    float fRange = (float)(kRow.aiSlider[1] - kRow.aiSlider[0]);
    float fShare = fRange > 0.0f ? ClampF((float)(aiValue - kRow.aiSlider[0]) / fRange, 0.0f, 1.0f) : 0.0f;
    akTile.pSlider->Set(Tile::eWidth, (float)(SInt32)(fShare * kM.fBarW + 0.5f));
    akTile.iSliderPushed = aiValue;
}

// The pointer between a slider row's arrows sets its value, snapped to the row's step.
void SettingsPage::SliderFromCursor(SInt32 aiRow)
{
    const SettingRow& kRow = kRows[aiRow];
    Tile* pDrag = kTiles[aiRow].pRow ? kTiles[aiRow].pRow->GetChildByName("sp_row_drag") : 0;
    if (!pDrag || kRow.eKind != SRK_SLIDER || Disabled(aiRow))
        return;
    // Where the bar is drawn, in canvas units: its node's world place (menu space, x from the canvas centre, in base
    // canvas units, the fit and UI Scale included), as vibctl's ui list measures tiles.
    NiNode* pModel = pDrag->GetModel();
    if (!pModel)
        return;
    float fUI = InterfaceManager::QUIScale();
    float fScale = pModel->GetWorldTransform().m_fScale;
    float fLeft = pModel->GetWorldTranslate().x;
    if (pDrag->GetFloat(Tile::eLocus) != 2.0f)
        fLeft += pDrag->GetFloat(Tile::eX) * fScale;   // without locus the node stays at the parent's place
    fLeft = InterfaceManager::GetScreenWidth() * 0.5f + fLeft / fUI;
    float fWidth = kM.fBarW * fScale / fUI;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fShare = fWidth > 0.0f ? ClampF(((float)pManager->GetCursorX() - fLeft) / fWidth, 0.0f, 1.0f) : 0.0f;
    SInt32 iStep = kRow.aiSlider[2] > 0 ? kRow.aiSlider[2] : 1;
    SInt32 iValue = kRow.aiSlider[0]
        + (SInt32)(fShare * (float)(kRow.aiSlider[1] - kRow.aiSlider[0]) / (float)iStep + 0.5f) * iStep;
    iValue = Clamp(iValue, kRow.aiSlider[0], kRow.aiSlider[1]);
    if (Value(aiRow) != iValue)
        SetValue(aiRow, iValue);
}

SInt32 SettingsPage::FirstRowOfTab() const
{
    for (SInt32 i = 0; i < (SInt32)kRows.size(); i++)
        if (InList(i))
            return i;
    return -1;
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

// The row under the mouse (the row or one of its parts), -1 for none.
static SInt32 RowUnder(const std::vector<Tile*>& akRows)
{
    Tile* pTile = HoverTile();
    for (SInt32 iDepth = 0; pTile && iDepth < 6; iDepth++, pTile = pTile->GetParent())
        for (SInt32 i = 0; i < (SInt32)akRows.size(); i++)
            if (akRows[i] && akRows[i] == pTile)
                return i;
    return -1;
}

// The row with the focus: the one highlighted row, -1 for none. A row of another tab keeps no focus.
SInt32 SettingsPage::Hovered() const
{
    if (iFocus < 0 || iFocus >= (SInt32)kTiles.size() || !kTiles[iFocus].pRow || kTiles[iFocus].iVisible == 0)
        return -1;
    if (iFocus != PresetIndex() && !Pinned(iFocus) && kRows[iFocus].eTab != iTab)
        return -1;
    return iFocus;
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
        if (PresetLocked())
            return;   // greyed by a master switch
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
    // The mouse takes the focus when it moves onto a row; pad and keys move it through FocusRow. One row is highlighted.
    InterfaceManager* pIM = InterfaceManager::Instance(false, true);
    SInt32 iCX = pIM->GetCursorX(), iCY = pIM->GetCursorY();
    if (iCX != iCursorX || iCY != iCursorY)
    {
        bool bFirst = iCursorX < 0;
        iCursorX = iCX;
        iCursorY = iCY;
        std::vector<Tile*> kRowTiles(kTiles.size());
        for (SInt32 i = 0; i < (SInt32)kTiles.size(); i++)
            kRowTiles[i] = kTiles[i].iVisible == 0 ? 0 : kTiles[i].pRow;
        SInt32 iUnder = bFirst ? -1 : RowUnder(kRowTiles);   // the cursor where the menu opened is no choice
        if (iUnder >= 0 && iUnder != iFocus)
        {
            iFocus = iUnder;
            pIM->SetCurrentFocusTarget(kTiles[iUnder].pRow, 0xFDD, 0);
        }
    }
    SInt32 iHover = Hovered();
    char acText[64];
    for (SInt32 i = 0; i < (SInt32)kTiles.size(); i++)
    {
        RowTiles& kTile = kTiles[i];
        if (!kTile.pRow)
            continue;
        bool bPreset = i == PresetIndex();
        bool bVisible = bPreset || Pinned(i);
        if (!bVisible)
        {
            // The shown tab's rows in the scroll window.
            const SettingRow& kRow = kRows[i];
            bool bTab = kRow.eTab == iTab;
            SInt32 iSlot = kTile.iSlot - iScroll;
            bVisible = bTab && iSlot >= 0 && iSlot < iSlots;
            float fY = iSlot * kM.fRowPitch;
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
                    kTile.pHeading->Set(Tile::eY, iHeading * kM.fRowPitch);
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
        bool bDisabled = bPreset ? PresetLocked() != 0 : Disabled(i) != 0;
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
    // The panel: the focused row's description and the reason it is greyed; with no focus, the tab's first row's.
    const char* apNow[3] = {"", "", ""};
    SInt32 iDescribe = iHover >= 0 ? iHover : FirstRowOfTab();
    if (iDescribe == PresetIndex())
    {
        apNow[0] = kConfig.pPresetLabel;
        apNow[1] = kConfig.pPresetHelp ? kConfig.pPresetHelp : "";
        apNow[2] = PresetLocked() ? PresetLocked() : "";
    }
    else if (iDescribe >= 0)
    {
        apNow[0] = kRows[iDescribe].pLabel;
        apNow[1] = kRows[iDescribe].pHelp ? kRows[iDescribe].pHelp : "";
        const char* pReason = Disabled(iDescribe);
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
    // Sliders take their value from clicks and drags (Click, StillDown); Update shows it on the fill bar.
    UInt32 uiNow = GetTickCount();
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
    if (iRow < (SInt32)kRows.size() && kRows[iRow].eKind == SRK_SLIDER && iPart == 3)
    {
        SliderFromCursor(iRow);   // between the arrows: the value under the pointer
        return true;
    }
    if (iRow < (SInt32)kRows.size() && kRows[iRow].eKind == SRK_SLIDER && iPart != 1 && iPart != 2)
        return true;   // the row itself (A on the pad) on a slider: the arrows step it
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
            iFocus = -1;   // a footer button, not a row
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
        // Above the list: the pinned rows, then the preset row, top to bottom.
        std::vector<SInt32> kFixed;
        for (SInt32 i = 0; i < iRows; i++)
            if (Pinned(i) && kTiles[i].pRow)
                kFixed.push_back(i);
        if (PresetCount())
            kFixed.push_back(PresetIndex());
        SInt32 iTop = kFixed.empty() ? -1 : kFixed.back();
        SInt32 iFirst = -1, iLast = -1;
        for (SInt32 i = 0; i < iRows; i++)
            if (InList(i))
            {
                if (iFirst < 0)
                    iFirst = i;
                iLast = i;
            }
        const SInt32 kStay = -2, kFooter = -1;
        SInt32 iNext = kFooter;
        SInt32 iFixedAt = -1;
        for (SInt32 k = 0; k < (SInt32)kFixed.size(); k++)
            if (kFixed[k] == iHover)
                iFixedAt = k;
        if (iFooterFocus >= 0)
            iNext = bDown ? kStay : iLast;
        else if (iHover >= 0 && iFixedAt >= 0)
        {
            if (bDown)
                iNext = iFixedAt + 1 < (SInt32)kFixed.size() ? kFixed[iFixedAt + 1] : iFirst;
            else
                iNext = iFixedAt > 0 ? kFixed[iFixedAt - 1] : kStay;
        }
        else if (iHover >= 0)
        {
            for (SInt32 i = iHover + (bDown ? 1 : -1); i >= 0 && i < iRows; i += bDown ? 1 : -1)
                if (InList(i))
                {
                    iNext = i;
                    break;
                }
            if (iNext == kFooter && !bDown)
                iNext = iTop >= 0 ? iTop : kStay;
        }
        else
            iNext = bDown ? (kFixed.empty() ? iFirst : kFixed[0]) : iLast;   // nothing focused yet
        if (iNext >= 0)
            FocusRow(iNext);
        else if (iNext == kFooter && iFooter)
        {
            pInterface->SetCurrentFocusTarget(apFooter[iFooter - 1], 0xFDD, 0);   // Return
            iFocus = -1;
        }
        if (iNext != kStay)
            InterfaceManager::PlayMenuSound(3);
        return true;
    }
    return false;
}

// Dragging a slider row between its arrows, or the list's scroll marker as the retail lists do.
bool SettingsPage::StillDown(SInt32 aiID, Tile* apTile)
{
    SInt32 iPart = 0;
    SInt32 iRow = RowOfID(aiID, iPart);
    if (iRow >= 0 && iRow < (SInt32)kRows.size() && iPart == 3)
    {
        SliderFromCursor(iRow);
        return true;
    }
    if (aiID != ID_SCROLL_MARKER)
        return false;
    Tile* pTrack = apTile ? apTile->GetParent() : 0;
    if (!pTrack || apTile->GetFloat(Tile::eUser8) == 0.0f)
        return true;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fPos = ((float)pManager->GetCursorY() - pTrack->GetRealY()) / apTile->GetFloat(Tile::eUser8);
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
        if ((kRows[i].eTab == iTab || Pinned(i)) && kTiles[i].pRow)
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
            if (kRows[iRow].eTab != iTab && !Pinned(iRow))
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
