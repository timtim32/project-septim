## Why

Self-tests of menus (the modernized Video menu first) need clicks that land. `vibctl click X Y` needs a pixel found in
a shot, and a press while a menu fades in lands on the tile that had the focus (a click on Options opened Load). The
agent lost time on this; the user asked for menu control that does not depend on pixels before the menu work goes on.

## What Changes

- `vibctl ui open MENU` opens a menu by the player's route (pause, Options, Video ...), waiting for each fade.
- `vibctl ui list` names the clickable tiles of the top menu with id, name, text and screen centre.
- `vibctl ui find|click #ID|NAME|TEXT` finds and activates a tile the way the pad's A does; `--mouse` clicks its
  centre with the mouse instead. Clicks wait until the menu has faded in.
- `vibctl ui close` leaves every menu by its Return button.
- `vibctl click` puts the menu cursor at the point and flags it as moving at the press, so the tile under it is picked.
- A check, `toolchain/tools/checks/ui-control.chk`.

## Capabilities

### Modified Capabilities

- `live-control`: menus by tile next to the raw input commands.

## Impact

`src/DevTools/Commands.cpp` (dev builds only), `toolchain/tools/vibctl/vibctl.py`, README "Input".
