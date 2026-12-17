// The system folder picker (FolderPicker.cpp).
#pragma once
#include <string>

namespace launcher
{
enum PickResult
{
    PICK_OK,          // akOut holds the chosen folder
    PICK_CANCELLED,   // the player closed the dialog
    PICK_NONE         // no system picker here: use the launcher's own folder browser
};
// Blocks until the player picks a folder or closes the dialog.
PickResult PickFolder(const std::string& akStart, std::string& akOut);
}  // namespace launcher
