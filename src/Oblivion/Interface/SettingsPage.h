// SettingsPage: a settings menu generated from a table of rows (openspec: video-settings-menu).
//
// The port's building block for settings screens. A host Menu fills a SettingsPage with rows, reads the page's XML as
// its menu file, attaches the page to the menu tile and forwards its input; the page does the rest:
//   - tabs (click, Q/E, LB/RB), section headings, child rows indented under their parent;
//   - the same control area on every row (left arrow, value, right arrow; a slider row adds a bar under its value, set
//     by clicking or dragging between the arrows), value texts ("Custom" for a stored value off the row's steps), rows
//     greyed by a rule with the reason in a description panel that always describes a row (the focus, else the tab's
//     first);
//   - an optional preset row whose level is derived from the rows (Custom when they match none);
//   - Revert to the values at opening, Defaults for the shown tab;
//   - pending rows that wait for Apply, then a confirmation that reverts on its own when nobody answers;
//   - one focused, highlighted row (the mouse takes it by moving onto a row, pad and keys move it), scrolling;
//   - the layout from the canvas (openspec: settings-page). ComputeLayout, a pure function of the canvas size (window
//     aspect and UI Scale), picks the first of three forms that fits with at least nine rows: wide (list and panel
//     side by side), compact (the same with the measured label column) and stacked (the panel under the list); when
//     none fits, the same scaled by a fit of at least 0.8, which InterfaceManager::QMenuFit reads from sp_fit. Every
//     size and gap is in one Metrics table (kM in the .cpp), which also fills the XML template's size keys;
//   - footer slots: Defaults and Revert left, Apply (Keep in its place) and Return right;
//   - harness commands and a self-check of the table and of the layout for 20 canvases at the first open.
// The art is the game's own (parchment, shared arrows, selection bars, button_long), so a page looks like the rest of
// the interface. The page owns the ids from SettingsPage::kFirstID up; the host keeps the ones below for its own tiles.
//
// A row holds one integer value: an ini setting read and written as it is (Int, Bool), or Get and Set functions. Set
// applies the value live with whatever side effects the setting needs; side effects outside the settings are skipped
// while SettingsPage::Quiet() (the self-check writes and reads every row).
#ifndef OBLIVION_SETTINGSPAGE_H
#define OBLIVION_SETTINGSPAGE_H

#ifdef VIBLIVION
#include <functional>
#include <string>
#include <vector>
#include "Types.h"
#include "Oblivion/Interface/Interface.h"

class INISettingCollection;
class Menu;
class Tile;
template <class T> class SettingT;
class SettingsPage;
struct SettingRow;

typedef SInt32 (*SettingGetFn)(const SettingRow&);
typedef void (*SettingSetFn)(const SettingRow&, SInt32);
// Why the row cannot be changed now (shown in the panel), or 0. Rules read other rows through the page.
typedef const char* (*SettingRuleFn)(const SettingsPage&);
typedef SInt32 (*SettingCountFn)();
typedef void (*SettingTextFn)(const SettingRow&, SInt32, char*, size_t);
// Whether going from the applied value to a new one waits for Apply (a pending row without one always waits).
typedef bool (*SettingPendingFn)(SInt32 aiFrom, SInt32 aiTo);

enum SettingRowKind { SRK_CHOICE, SRK_SLIDER };
enum SettingRowFlag
{
    SRF_PENDING = 1,       // written by Apply, then kept only when confirmed (display modes); see Pending
    SRF_DESKTOP = 2,       // absent where the output is fixed to the screen (the Switch)
    SRF_NEEDS_PARENT = 4,  // disabled while its parent is off (0 or less) or disabled itself
    SRF_INVERT = 8,        // the right arrow steps to the smaller value (e.g. "High" stored as 0)
    SRF_PINNED = 16,       // shown on every tab, above the preset row (Original Oblivion); its eTab is ignored
};
enum SettingFormat
{
    SVF_NUMBER,       // 85
    SVF_PERCENT,      // 50%
    SVF_PERCENT_OFF,  // Off at 0 or less, else 50%
    SVF_NUMBER_OFF,   // Off at 0 or less, else 60
    SVF_TIMES_OFF,    // Off at 1 or less, else 16x
    SVF_NAMES,        // the name at the value's place in the steps
    SVF_ONOFF,        // Off, On
};

struct SettingRow
{
    enum { kMaxPresets = 4 };
    static const SInt32 kNone = -0x7FFFFFFF;   // no preset value, nothing pending
    static const SInt32 kaiOnOff[2];

    UInt8 eTab;
    const char* pSection;   // the heading this row starts, or 0
    const char* pLabel;     // also its name in harness commands
    const char* pHelp;
    UInt8 eKind;
    SInt32 iParent;         // the row it is indented under, -1 for none (SettingsPage::Child sets it)
    SettingT<INISettingCollection>* pSetting;
    bool bBool;             // pSetting holds a bool
    SettingGetFn Get;
    SettingSetFn Set;
    void (*After)();        // side effect after an Int or Bool row changed (skipped while Quiet)
    SettingRuleFn Disabled;
    SettingPendingFn NeedsApply;
    // Choice: the allowed values, sorted, or a dynamic count (the value is then an index). Slider: min, max, step.
    const SInt32* piSteps;
    SInt32 iSteps;
    SettingCountFn Count;
    const char* const* ppNames;
    UInt8 eFormat;
    SettingTextFn Text;
    SInt32 aiPreset[kMaxPresets];
    SInt32 iDefault;
    UInt8 uiFlags;
    SInt32 aiSlider[3];

    SettingRow(UInt8 aeTab, const char* apLabel, const char* apHelp);
    SettingRow& Section(const char* apName) { pSection = apName; return *this; }
    SettingRow& Int(SettingT<INISettingCollection>* apSetting) { pSetting = apSetting; bBool = false; return *this; }
    SettingRow& Bool(SettingT<INISettingCollection>* apSetting);
    SettingRow& Fn(SettingGetFn aGet, SettingSetFn aSet) { Get = aGet; Set = aSet; return *this; }
    SettingRow& Then(void (*aAfter)()) { After = aAfter; return *this; }
    SettingRow& Steps(const SInt32* apSteps, SInt32 aiCount) { piSteps = apSteps; iSteps = aiCount; return *this; }
    SettingRow& OnOff() { eFormat = SVF_ONOFF; return Steps(kaiOnOff, 2); }
    SettingRow& Dynamic(SettingCountFn aCount, SettingTextFn aText) { Count = aCount; Text = aText; return *this; }
    SettingRow& Names(const char* const* apNames) { ppNames = apNames; eFormat = SVF_NAMES; return *this; }
    SettingRow& Format(UInt8 aeFormat) { eFormat = aeFormat; return *this; }
    SettingRow& Slider(SInt32 aiMin, SInt32 aiMax, SInt32 aiStep);
    SettingRow& Preset(SInt32 aiLow, SInt32 aiMedium, SInt32 aiHigh, SInt32 aiUltra);
    SettingRow& Default(SInt32 aiValue) { iDefault = aiValue; return *this; }
    SettingRow& Rule(SettingRuleFn aRule) { Disabled = aRule; return *this; }
    SettingRow& Pending(SettingPendingFn aNeedsApply = 0) { uiFlags |= SRF_PENDING; NeedsApply = aNeedsApply; return *this; }
    SettingRow& Flags(UInt8 auiFlags) { uiFlags |= auiFlags; return *this; }
    bool Covered() const { return aiPreset[0] != kNone; }
};

class SettingsPage
{
public:
    enum { kFirstID = 900 };   // the page's tile ids start here

    struct Config
    {
        const char* pMenuName;          // the <menu name>, e.g. "VideoMenu"
        SInt32 iMenuClass;              // the host's GetClass(): the menu's <class> and its Interface menu id
        const char* const* ppTabs;      // tab names (at most 8); one tab hides the tab bar
        SInt32 iTabs;
        const char* const* ppPresets;   // preset level names, at most SettingRow::kMaxPresets; 0 for no preset row
        SInt32 iPresets;
        const char* pPresetLabel;
        const char* pPresetHelp;
        UInt32 uiConfirmMs;             // how long Apply's confirmation waits before it reverts
        UInt32 uiCommitMs;              // live changes reach OnCommit at most this often
        SInt32 (*pfnDefaultPreset)();   // Defaults: a row a preset covers takes this level's value; 0 or -1: iDefault
        // Why a row (or, with aiRow == -1, the preset row) is greyed by a master switch now, or 0; checked before the
        // row's own rule (Original Oblivion: "Original Oblivion is on.").
        const char* (*pfnForced)(const SettingsPage&, SInt32 aiRow);
    };

    // What the page asks of the host; all optional.
    std::function<void()> OnCommit;           // live changes since the last call: hand them to the engine
    std::function<void()> OnApplied;          // pending rows were written (Apply, its revert, Revert)
    std::function<void(SInt32)> OnPreset;     // a preset level was applied: settings outside the rows
    std::function<void()> OnReturn;           // Return (button, B, harness): close the menu. The page's last call.
    std::function<void()> OnSelfCheckBegin;   // keep engine values that rows write besides ini settings ...
    std::function<void()> OnSelfCheckEnd;     // ... and put them back
    std::function<void()> OnSelfCheckDone;    // after the page's own self-check and its log line: the host's checks

    // The layout of a page for one canvas (openspec: settings-page), in canvas units. ComputeLayout is a pure function
    // of its input, so the self-check can lay out a page for many canvases without drawing one.
    enum LayoutForm { LF_WIDE, LF_COMPACT, LF_STACKED };
    struct LayoutIn
    {
        float fCanvasW, fCanvasH;   // InterfaceManager::GetScreenWidth/Height: aspect and UI Scale, not pixels
        SInt32 iFixed;              // rows fixed above the list: pinned rows and the preset row
        float fLabelW;              // the widest label with its indent, measured; 0 for the metrics' default
    };
    struct LayoutOut
    {
        SInt32 eForm;               // LayoutForm
        bool bFits;                 // inside the canvas at a fit of at least the floor, with the rows it needs
        float fFit;                 // the page's scale about the canvas centre, 1 or less
        float fVirtW, fVirtH;       // the canvas the page is laid out in: the canvas divided by the fit
        float fFrameW, fFrameH;
        float fListX, fListY, fListW, fListH, fRowW, fScrollX;
        SInt32 iSlots;              // rows (and headings) the list shows
        float fPanelX, fPanelY, fPanelW, fPanelH;
        float fValueX;              // every row's value centre, from the row's left edge
    };
    static LayoutOut ComputeLayout(const LayoutIn& akIn);

    explicit SettingsPage(const Config& akConfig);

    // The table. Add puts a top-level row, Child one indented under the last top-level row; both return its index.
    SInt32 Add(const SettingRow& akRow);
    SInt32 Child(const SettingRow& akRow);
    SInt32 Find(const char* apLabel) const;
    SInt32 RowCount() const { return (SInt32)kRows.size(); }
    const SettingRow& Row(SInt32 aiRow) const { return kRows[aiRow]; }

    // Values. Value is what the row shows (a pending value before Apply), Applied what the setting holds.
    SInt32 Value(SInt32 aiRow) const;
    SInt32 Applied(SInt32 aiRow) const;
    void SetValue(SInt32 aiRow, SInt32 aiValue);   // live, or pending when the row waits for Apply
    const char* Disabled(SInt32 aiRow) const;      // own rule, then the parent
    bool IsOn(SInt32 aiRow) const { return !Disabled(aiRow) && Value(aiRow) > 0; }
    bool IsPending(SInt32 aiRow) const { return kPending[aiRow] != SettingRow::kNone; }
    void ValueText(SInt32 aiRow, SInt32 aiValue, char* apText, size_t auiSize) const;
    static bool Quiet();                           // the self-check runs: write settings, skip engine side effects

    SInt32 CurrentPreset() const;                  // Config::iPresets for Custom
    void ApplyPreset(SInt32 aiLevel);
    void Revert();                                 // the values at opening (during a confirmation: the Apply only)
    void Defaults();                               // the shown tab
    SInt32 DefaultOf(SInt32 aiRow) const;          // the hardware preset's value for a covered row, else iDefault
    bool AnyPending() const;
    void Apply(bool abConfirm);
    void Keep();
    bool Confirming() const { return bConfirm; }

    // The menu: XML() for the menu file, then Attach with the host and the tile read from it.
    std::string XML() const;
    void Attach(Menu* apHost, Tile* apMenuTile);
    void SelectTab(SInt32 aiTab);
    void ScrollBy(SInt32 aiRows);

    // The host forwards its input; each returns whether the page used it.
    void Idle();
    bool Click(SInt32 aiID);
    bool Key(SInt32 aiKey);
    bool Gamepad(Interface::enumGamepadButtons aeButton);
    bool StillDown(SInt32 aiID, Tile* apTile);
    void Wheel();
    // "Tab n", "Preset n", "Step <label> <n>", "Set <label> <value>", "Focus <label>", "Apply", "Keep", "Revert",
    // "Defaults", "Return", "Log" (the shown tab's rows to the log).
    void Harness(const char* apCommand);

private:
    struct RowTiles
    {
        Tile* pRow;
        Tile* pSlider;          // a slider row's fill bar (its width shows the value)
        Tile* pHeading;         // the heading above this row, when it starts one
        SInt32 iSlot;           // list slot within its tab (a heading takes one)
        SInt32 iHeadingSlot;
        SInt32 iSliderPushed;   // last value the fill bar shows
        SInt32 iSliderRead;     // unused, kept for the layout of the struct
        float fY;
        SInt8 iVisible, iDisabled, iHover, iHeadingVisible;
        char acValue[48];
    };

    Config kConfig;
    std::vector<SettingRow> kRows;
    SInt32 iLastTop;
    std::vector<SInt32> kPending;     // per row, kNone when nothing waits
    std::vector<SInt32> kPrevious;    // what Apply wrote over, while its confirmation runs
    std::vector<SInt32> kSnapshot;    // values at Attach, for Revert
    bool bConfirm;
    UInt32 uiConfirmEnd;
    bool bChanged;
    UInt32 uiLastCommit;
    Menu* pHost;
    Tile* pRoot;
    std::vector<RowTiles> kTiles;     // the rows' tiles, then the preset row's
    SInt32 iTab, iScroll, iScrollRead, iSlots;
    std::vector<SInt32> kTabSlots;
    bool bRefit = false;      // the frame changed size: the menu fits itself again
    SInt32 iRefitFrames = 0;
    float fCanvasW, fCanvasH;
    float fLabelW = 0.0f;             // the measured label column the layout was made for
    LayoutOut kLayout = {};
    SInt32 iFocus = -1;               // the one highlighted row (mouse or pad), -1 for none
    SInt32 iCursorX = -1, iCursorY = -1;
    std::string akShown[3];
    SInt32 iShownLeft;
    SInt32 iDragRow;                  // the slider being dragged, and when it last moved
    UInt32 uiDragTick;
    mutable char acReason[96];

    bool Shown(SInt32 aiRow) const;
    bool WaitsForApply(SInt32 aiRow, SInt32 aiFrom, SInt32 aiTo) const;
    SInt32 StepValue(SInt32 aiRow, SInt32 aiValue, bool abUp) const;
    void WriteRow(SInt32 aiRow, SInt32 aiValue);
    SInt32 PresetIndex() const { return (SInt32)kRows.size(); }
    bool Pinned(SInt32 aiRow) const { return aiRow >= 0 && aiRow < (SInt32)kRows.size() && (kRows[aiRow].uiFlags & SRF_PINNED); }
    bool InList(SInt32 aiRow) const { return kRows[aiRow].eTab == iTab && !Pinned(aiRow) && kTiles[aiRow].pRow; }
    SInt32 FixedRows() const;   // pinned rows plus the preset row
    const char* PresetLocked() const { return kConfig.pfnForced ? kConfig.pfnForced(*this, -1) : 0; }
    SInt32 PresetCount() const { return kConfig.ppPresets ? kConfig.iPresets : 0; }
    void SelfCheck();
    void Layout();
    void Update();
    void FocusRow(SInt32 aiRow);
    void ScrollTo(SInt32 aiScroll);
    SInt32 Hovered() const;
    SInt32 RowOfID(SInt32 aiID, SInt32& riPart) const;
    bool UnderMouse(Tile* apTile) const;
    void StepRow(SInt32 aiRow, bool abUp);
    void PushSlider(RowTiles& akTiles, SInt32 aiValue);
    void SliderFromCursor(SInt32 aiRow);
    float MeasureLabels() const;
    SInt32 FirstRowOfTab() const;
    void SelfCheckLayout();
    void RevertApply();
    void Return();
    void Log() const;
    Tile* Named(const char* apName) const;
};
#endif

#endif
