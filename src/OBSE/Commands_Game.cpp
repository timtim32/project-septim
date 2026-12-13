#include "OBSE/obse_prefix.h"
#include "OBSE/Commands_Game.h"
#include "OBSE/CommandTable.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/Script.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"
#include "OBSE/GameData.h"
#include "OBSE/ModTable.h"
#include "OBSE/Hooks_Gameplay.h"
#include "OBSE/Hooks_Input.h"
#include "OBSE/StringVar.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/Serialization.h"
#include "OBSE/Utilities.h"
#include "OBSE/Access.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/BSTimer.h"
#include "TESShared/TES.h"
#include "TESShared/GridArray.h"
#include "TESShared/GridCell.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESDataHandler.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Audio/AudioManager.h"
#include "Oblivion/Audio/TESGameSound.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/MapShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include <mbstring.h>

// first character in name mapped to type ID
//	b	0
//	c	1
//	h	2
//	i	3
//	u	4
//	f	5
//	S	6
//	s	6
//	r	7
//	a	8
//	anything else is 9

static Setting* GetGameSetting(const char* settingName)
{
	Setting* setting = NULL;
	if (!SettingT<GameSettingCollection>::stCollection.Get(settingName, setting))
		return NULL;
	return setting;
}

static bool Cmd_SetNumericGameSetting_Execute(COMMAND_ARGS)
{
	result = 0;

	char	settingName[256] = { 0 };
	float	settingData = 0;

	if(!ExtractArgs(PASS_EXTRACT_ARGS, &settingName, &settingData))
		return true;

	Setting* setting = GetGameSetting(settingName);
	if(setting && setting->pKey)
	{
		result = 1;

		switch(setting->pKey[0])
		{
			case 'i':
				setting->uValue.i = (SInt32)settingData;
				break;

			case 'f':
				setting->uValue.f = settingData;
				break;

			case 'u':
				setting->uValue.u = (UInt32)settingData;
				break;

			default:
				result = 0;
				break;
		}
	}

	return true;
}

static Setting* GetIniSetting(const char* settingName)
{
	Setting* setting = NULL;
	// the game's Get would pass a key-less setting to _stricmp
	for (BSSimpleList<Setting*>* node = &SettingT<INISettingCollection>::stCollection.SettingsA; node; node = node->m_pkNext)
		if ((setting = node->m_item) != NULL && setting->pKey && !_stricmp(setting->pKey, settingName))
			return setting;
	return NULL;
}

static bool Cmd_SetNumericINISetting_Execute(COMMAND_ARGS)
{
	result = 0;

	char	settingName[256] = { 0 };
	float	settingData = 0;

	if(!ExtractArgs(PASS_EXTRACT_ARGS, &settingName, &settingData))
		return true;

	Setting* data = GetIniSetting(settingName);
	if (data)
	{
		result = 1;

		switch(data->pKey[0])
		{
			case 'i':	// int
				data->uValue.i = (SInt32)settingData;
				break;

			case 'f':	// float
				data->uValue.f = settingData;
				break;

			case 'u':	// unsigned
				data->uValue.u = (UInt32)settingData;
				break;

			case 'b':	// bool
				data->uValue.b = (settingData != 0);
				break;

			default:
				result = 0;
				break;
		}
	}

	return true;
}

static bool Cmd_GetNumericINISetting_Execute(COMMAND_ARGS)
{
	result = 0;

	char	settingName[256] = { 0 };

	if(!ExtractArgs(PASS_EXTRACT_ARGS, &settingName))
		return true;

	Setting* data = GetIniSetting(settingName);
	if (data)
	{
		switch(data->pKey[0])
		{
			case 'i':	// int
				result = data->uValue.i;
				break;

			case 'f':	// float
				result = data->uValue.f;
				break;

			case 'u':	// unsigned
				result = data->uValue.u;
				break;

			case 'b':	// bool
				result = data->uValue.b ? 1 : 0;
				break;

			default:
				result = 0;
				break;
		}
	}

	return true;
}

static bool Cmd_GetStringIniSetting_Execute(COMMAND_ARGS)
{
	char settingName[kMaxMessageLength] = { 0 };
	const char* settingString = "";

	if (ExtractFormatStringArgs(0, settingName, paramInfo, arg1, opcodeOffset, scriptObj, eventList, SIZEOF_FMT_STRING_PARAMS))
	{
		Setting* data = GetIniSetting(settingName);
		if (data && (data->pKey[0] == 'S' || data->pKey[0] == 's'))
			settingString = data->uValue.str;
	}

	AssignToStringVar(PASS_COMMAND_ARGS, settingString);
	return true;
}

static bool Cmd_SetStringIniSetting_Execute(COMMAND_ARGS)
{
	char stringArg[kMaxMessageLength] = { 0 };

	if (ExtractFormatStringArgs(0, stringArg, paramInfo, arg1, opcodeOffset, scriptObj, eventList, SIZEOF_FMT_STRING_PARAMS))
	{
		char* strtokContext = NULL;
		char* settingName = strtok_s(stringArg, GetSeparatorChars(scriptObj), &strtokContext);
		char* settingVal = strtok_s(NULL, GetSeparatorChars(scriptObj), &strtokContext);
		if (settingName && settingVal)
		{
			Setting* data = GetIniSetting(settingName);
			if (data && (data->pKey[0] == 'S' || data->pKey[0] == 's'))
			{
				// never freed, as in OBSE: the old value may be static
				UInt32 valLen = strlen(settingVal) + 1;
				char* newVal = new char[valLen];
				strcpy_s(newVal, valLen, settingVal);
				data->uValue.str = newVal;
			}
		}
	}

	return true;
}

typedef std::set <UInt32> ScriptSetType;

static ScriptSetType s_loadInformedScripts;		// scripts told about the current load
static ScriptSetType s_restartRegScripts;
static ScriptSetType s_cellChangeInformedScripts;

static bool Cmd_GetGameLoaded_Execute(COMMAND_ARGS)
{
	result = 0;

	// was a game loaded? clear the list of scripts we've informed and reset the 'game loaded' flag
	if (g_gameLoaded)
	{
		s_loadInformedScripts.clear();
		g_gameLoaded = false;
	}

	// return true once to each script
	if (scriptObj && s_loadInformedScripts.insert(scriptObj->GetFormID()).second)
		result = 1;

	return true;
}

// OBSE hooked PlayerCharacter::ChangeCell; polling the player's cell gives the same answer to callers
static TESObjectCELL* s_lastPlayerCell = NULL;

static bool GetCellChanged()
{
	TESObjectCELL* cell = pPlayer ? pPlayer->GetParentCell() : NULL;
	if (!cell || cell == s_lastPlayerCell)
		return false;

	// null: the game just started, not a cell change
	bool changed = s_lastPlayerCell != NULL;
	s_lastPlayerCell = cell;
	return changed;
}

static bool Cmd_GetCellChanged_Execute(COMMAND_ARGS)
{
	result = 0;

	if (GetCellChanged())
		s_cellChangeInformedScripts.clear();

	if (scriptObj && s_cellChangeInformedScripts.insert(scriptObj->GetFormID()).second)
		result = 1;

	return true;
}

static bool Cmd_GetGameRestarted_Execute(COMMAND_ARGS)
{
	result = 0;
	if (scriptObj && s_restartRegScripts.insert(scriptObj->GetFormID()).second)
		result = 1;

	return true;
}

static bool Cmd_GetFPS_Execute(COMMAND_ARGS)
{
	float frameTime = appTimer.GetSeconds();

	// clamp to prevent weird behavior
	const float	kFPSCap = 10000.0f;	// 10K FPS ought to be enough for anybody
	const float kMinFrameTime = 1.0f / kFPSCap;

	if(frameTime < kMinFrameTime) frameTime = kMinFrameTime;

	result = 1.0f / frameTime;

	return true;
}

//Undocumented and deprecated?
static bool Cmd_GetCurrentFrameIndex_Execute(COMMAND_ARGS)
{
	result = g_inputGlobal ? g_inputGlobal->FrameIndex : 0;
	return true;
}

static bool IsGlobalCollisionDisabled(void)
{
	return OBSEAccess::TES_bCollisionDisable<TES>() != 0;
}

static bool Cmd_IsGlobalCollisionDisabled_Execute(COMMAND_ARGS)
{
	result = IsGlobalCollisionDisabled() ? 1 : 0;

	return true;
}

static bool Cmd_SetDisableGlobalCollision_Execute(COMMAND_ARGS)
{
	UInt32	disable = 0;
	UInt32	currentState = IsGlobalCollisionDisabled();

	result = currentState;

	if(!ExtractArgs(PASS_EXTRACT_ARGS, &disable))
		return true;

	if(disable != currentState && tes)
		tes->ToggleCollision();

	return true;
}

static bool Cmd_GetDebugSelection_Execute(COMMAND_ARGS)
{
	result = 0;

	InterfaceManager* interfaceManager = InterfaceManager::Instance(false, true);
	if(interfaceManager)
	{
		TESObjectREFR* selection = PRIV(interfaceManager, InterfaceManager_pPickRef);
		if (selection)
		{
			UInt32* refResult = (UInt32*)&result;
			*refResult = selection->GetFormID();
		}
	}

	return true;
}

static char MessageIconPath[512] = { 0 };
static char MessageSoundID[256] = { 0 };

static bool Cmd_MessageEX_Execute(COMMAND_ARGS)
{
	result = 0;
	char buffer[kMaxMessageLength];
	// updated 0021: kyoma's MenuQue plugin causes UI messages to take duration into account
	// so we accept a duration now
	float duration = 2.0;
	if (ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, kCommandInfo_MessageEX.numParams, &duration))
	{
		result = 1;
		if (*MessageIconPath || *MessageSoundID)
		{
			Interface::ShowNotify(buffer, duration, MessageIconPath, MessageSoundID);
			*MessageIconPath = 0;
			*MessageSoundID = 0;
		}
		else
			QueueUIMessage(buffer, 0, 1, duration);
	}

	return true;
}

static bool Cmd_SetMessageIcon_Execute(COMMAND_ARGS)
{
	ExtractArgs(PASS_EXTRACT_ARGS, &MessageIconPath);
	return true;
}

static bool Cmd_SetMessageSound_Execute(COMMAND_ARGS)
{
	ExtractArgs(PASS_EXTRACT_ARGS, &MessageSoundID);
	return true;
}

static bool Cmd_MessageBoxEX_Execute(COMMAND_ARGS)
{
	result = 0;
	char buffer[kMaxMessageLength];

	if (!ExtractFormatStringArgs(0, buffer, paramInfo, arg1, opcodeOffset, scriptObj, eventList, kCommandInfo_MessageBoxEX.numParams))
		return true;

	//extract the buttons
	const char* b[10] = {0};
	UInt32 btnIdx = 0;
	UInt32 mb_length = 0;

	for (char* ch = buffer; *ch && btnIdx < 10; ch++)
	{
		if (mb_length > 0) {
			mb_length--;
			continue;		// bytes in multibyte characters are not considered as SeparatorChar
		} else if (strlen(ch) > 1 && _mbsbtype((const unsigned char*)(ch), 1) == 2) {
			mb_length = _mbclen((const unsigned char*)(ch)) - 1;		// get the length of a multibyte character from its first byte.
			continue;
		}

		if (*ch == GetSeparatorChar(scriptObj))
		{
			*ch = '\0';
			b[btnIdx++] = ch + 1;
		}

	}

	if (!btnIdx)				//supply default OK button
		b[0] = "Ok";

	if (thisObj && !thisObj->GetTemporary())		//if not temporary object and not quest script
		OBSEAccess::Script_m_iButtonOwner() = thisObj->GetFormID();
	else
		OBSEAccess::Script_m_iButtonOwner() = scriptObj->GetFormID();

	OBSEAccess::Script_m_cButtonValue<Script>() = -1;	//overwrite any previously pressed button
	Interface::CreateMessageMenu(buffer, &Script::HandleMessageMenu, 0, b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], b[8], b[9],
		(const char*)NULL);

	return true;
}

static bool Cmd_GetCrosshairRef_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	HUDInfoMenu* hudInfo = HUDInfoMenu::pInstance;
	if (!hudInfo)
		return true;

	TESObjectREFR* xRef = PRIV(hudInfo, HUDInfoMenu_pLastObject);
	if (xRef)
		*refResult = xRef->GetFormID();

	return true;
}

static bool Cmd_IsModLoaded_Execute(COMMAND_ARGS)
{
	char modName[512];
	result = 0;

	if (!ExtractArgs(PASS_EXTRACT_ARGS, &modName))
		return true;

	if (ModTable::Get().IsModLoaded(modName))
		result = 1.0;

	if (IsConsoleMode())
	{
		if (result)
			Console_Print("Mod Loaded");
		else
			Console_Print("Mod not loaded");
	}

	return true;
}

static bool Cmd_GetModIndex_Execute(COMMAND_ARGS)
{
	char modName[512];
	if (!ExtractArgs(PASS_EXTRACT_ARGS, &modName))
		return true;

	UInt32 modIndex = ModTable::Get().GetModIndex (modName);
	result = modIndex;
	if (IsConsoleMode())
		Console_Print("Mod Index: %02X", modIndex);

	return true;
}

static bool Cmd_ResolveModIndex_Execute(COMMAND_ARGS)
{
	UInt32 storedModIndex = -1;
	result = -1.0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &storedModIndex)) {
		if (storedModIndex < 0xFF) {
			UInt32 fixedRefID = 0;
			if (Serialization::ResolveRefID(storedModIndex << 24, &fixedRefID)) {
				fixedRefID >>= 24;
				if (fixedRefID != 0xFF) {
					result = fixedRefID;
				}
			}
		}
	}

	if (IsConsoleMode()) {
		Console_Print("ResolveModIndex %d >> %.0f", storedModIndex, result);
	}

	return true;
}

static bool Cmd_GetNumLoadedMods_Execute(COMMAND_ARGS)
{
	// note this doesn't care about 'aliased' mods in ModTable, and probably shouldn't
	result = GetActiveModCount();
	return true;
}

static bool Cmd_GetSourceModIndex_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	result = -1;

	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form))
		return true;

	if (!form)
		form = thisObj;

	if (form)
	{
		if (form->IsCloned())
			result = 0xFF;
		else
			result = (UInt8)(form->GetFormID() >> 24);
	}

	return true;
}

static bool Cmd_GetGodMode_Execute(COMMAND_ARGS)
{
	result = (PlayerCharacter::IsGodMode()) ? 1 : 0;
	return true;
}

static bool WildcardCompare(const char * String, const char * WildcardComp)
{
	const char *	RollbackString = NULL;
	const char *	RollbackCompare = NULL;

	// exit if either string's pointer is NULL.
	if (!String || !WildcardComp)
		return false;

	do
	{
		if(*WildcardComp == '*')
		{
			// skip multiple *s in comparison string
			while(WildcardComp[1] == '*')
				WildcardComp++;

			// set up the rollback string pointers so they skip any wildcard characters
			RollbackCompare = WildcardComp++;
			RollbackString = String;
		}

		// looking for a single wildcard character but run out of characters in String to compare it to
		if(*WildcardComp == '?'&& !*String)
			return false;

		// the current characters don't match and are not wildcarded
		if(*WildcardComp != '?' && (tolower(*WildcardComp) != tolower(*String)))
		{
			// haven't come across any multiple match wildcards yet so the strings don't match
			if(RollbackCompare == NULL)
				return false;

			// compare string is multiply wildcarded
			// characters don't match, so rollback the two strings and move to the next character in RollbackString
			WildcardComp = RollbackCompare;
			String = RollbackString++;
		}

		// if the Wildcard string hasn't reached the end, move to the next character
		if(*WildcardComp)
			WildcardComp++;

		// move to the next character in String and loop if we aren't at the end
	}
	while(*String++);

	// remove any trailing multiple wildcards
	while(*WildcardComp == '*')
		WildcardComp++;

	// if the comparison string is at the end of it's string then the two strings match
	return !*WildcardComp;
}

static float DistanceSquared(
	float x1, float y1, float z1,
	float x2, float y2, float z2)
{
	float	dx = x1 - x2;
	float	dy = y1 - y2;
	float	dz = z1 - z2;

	return dx * dx + dy * dy + dz * dz;
}

static const char* GameSoundName(TESGameSound* sound)
{
	return PRIV(sound, TESGameSound_pName);
}

static bool IsDeadCastingSound(TESGameSound* sound)
{
	// special-case casting sounds - they tend to persist long after they cease being audible
	// returns true if sound is a dead casting sound, false otherwise
	// OBSE read byte 1 of the sound type
	if (WildcardCompare(GameSoundName(sound), "SPL*Cast")) {
		DEBUG_PRINT("Casting sound");
		return ((PRIV(sound, TESGameSound_uiSoundType) >> 8) & 0xFF) != 2;
	}

	return false;
}

static bool Cmd_GetSoundPlaying_Execute(COMMAND_ARGS)
{
	char	soundName[512] = { 0 };
	float	radiusPickSize = 0;

	result = 0;

	AudioManager* audio = appMain ? appMain->GetAudioManager() : NULL;
	if(!audio) return true;

	NiTPointerMap<int, TESGameSound*>* gameSoundMap = PRIV(audio, AudioManager_pSoundList);
	NiTPointerMap<int, AudioMovingObjPtr>* niObjectMap = PRIV(audio, AudioManager_pMovingRefrList);
	if(!gameSoundMap || !niObjectMap) return true;

	if(!ExtractArgs(PASS_EXTRACT_ARGS, &soundName, &radiusPickSize)) return true;

	UInt32	matchCount = 0;

	if(!soundName[0])
	{
		// dump sound info

		_MESSAGE("TESGameSound:");
		gLog.Indent();

		for (NiTMapIterator pos = gameSoundMap->GetFirstPos(); pos; )
		{
			int key;
			TESGameSound* data = NULL;
			gameSoundMap->GetNext(pos, key, data);
			const NiPoint3& p = PRIV(data, TESGameSound_vCurrentPosition);

			_MESSAGE("%08X: %p (%f %f %f) %s", key, data, p.x, p.y, p.z, GameSoundName(data));
			Console_Print("%08X: %p (%f %f %f) %s", key, data, p.x, p.y, p.z, GameSoundName(data));
		}

		gLog.Outdent();

		_MESSAGE("NiAVObject:");
		gLog.Indent();

		for (NiTMapIterator pos = niObjectMap->GetFirstPos(); pos; )
		{
			int key;
			AudioMovingObjPtr value;
			niObjectMap->GetNext(pos, key, value);
			NiAVObject* data = value;

			_MESSAGE("%08X: %p (%s)", key, data, data ? data->GetName() : "");
			Console_Print("%08X: %p (%s)", key, data, data ? data->GetName() : "");
		}

		gLog.Outdent();
	}
	else
	{
		NiAVObject* targetNiNode = NULL;

		if(thisObj)
		{
			if(thisObj == pPlayer)
				targetNiNode = thisObj->TESObjectREFR::Get3D();	// special-casing the player as it returns a different node in first-person view
			else
				targetNiNode = thisObj->Get3D();
		}

		// searching based on a NiNode?
		if(targetNiNode)
		{
			// iterate through NiNode map, find matches and corresponding hash key (may occur multiple times)
			for (NiTMapIterator pos = niObjectMap->GetFirstPos(); pos; )
			{
				int key;
				AudioMovingObjPtr value;
				niObjectMap->GetNext(pos, key, value);
				if((NiAVObject*)value == targetNiNode)
				{
					TESGameSound* gameSound = NULL;
					if(gameSoundMap->GetAt(key, gameSound) && gameSound)
					{
						if(WildcardCompare(GameSoundName(gameSound), soundName))
						{
							// special-case casting sounds
							if (!IsDeadCastingSound(gameSound)) {
								matchCount++;
							}
						}
					}
				}
			}
		}

		// searching based on proximity?
		if((radiusPickSize > 0) && thisObj)
		{
			float	pickSizeSquared = radiusPickSize * radiusPickSize;
			const NiPoint3& refPos = thisObj->GetLocationOnReference();

			for (NiTMapIterator pos = gameSoundMap->GetFirstPos(); pos; )
			{
				int key;
				TESGameSound* gameSound = NULL;
				gameSoundMap->GetNext(pos, key, gameSound);
				const NiPoint3& p = PRIV(gameSound, TESGameSound_vCurrentPosition);

				// radius matched?
				if(DistanceSquared(refPos.x, refPos.y, refPos.z, p.x, p.y, p.z) < pickSizeSquared)
				{
					if(WildcardCompare(GameSoundName(gameSound), soundName))
					{
						if (!IsDeadCastingSound(gameSound)) {
							matchCount++;
						}
					}
				}
			}
		}

		// searching based on name alone?
		if(!thisObj)
		{
			for (NiTMapIterator pos = gameSoundMap->GetFirstPos(); pos; )
			{
				int key;
				TESGameSound* gameSound = NULL;
				gameSoundMap->GetNext(pos, key, gameSound);

				if(WildcardCompare(GameSoundName(gameSound), soundName))
				{
					if (!IsDeadCastingSound(gameSound)) {
						matchCount++;
					}
				}
			}
		}

#ifdef _DEBUG
		Console_Print("matchCount = %d", matchCount);
#endif
	}

	result = matchCount;

	return true;
}

static bool Cmd_GetLastEnchantedItem_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (g_LastEnchantedItem)
		*refResult = g_LastEnchantedItem->GetFormID();

	return true;
}

static bool Cmd_GetLastCreatedSpell_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (g_LastCreatedSpell)
		*refResult = g_LastCreatedSpell->GetFormID();

	return true;
}

static bool Cmd_GetLastCreatedPotion_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (g_LastCreatedPotion)
		*refResult = g_LastCreatedPotion->GetFormID();

	return true;
}

static bool Cmd_GetLastUniqueCreatedPotion_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;

	if (g_LastUniqueCreatedPotion)
		*refResult = g_LastUniqueCreatedPotion->GetFormID();

	return true;
}

static bool Cmd_IsConsoleOpen_Execute(COMMAND_ARGS)
{
	result = (IsConsoleOpen()) ? 1 : 0;
	return true;
}

static bool Cmd_LoadGameEx_Execute(COMMAND_ARGS)
{
	char filename[kMaxMessageLength] = { 0 };
	result = 0;

	if (ExtractFormatStringArgs(0, filename, paramInfo, arg1, opcodeOffset, scriptObj, eventList, kCommandInfo_LoadGameEx.numParams))
	{
		TESSaveLoadGame* game = pSaveLoadGame;
		if (game)
		{
			if (game->LoadGame(NULL, filename, false))
				result = 1;
			else
				Console_Print("Error: failed to load game %s", filename);
		}
	}

	return true;
}

static bool Cmd_GetGameDifficulty_Execute(COMMAND_ARGS)
{
	result = pPlayer ? pPlayer->GetDifficultyLevel() : 0;
	return true;
}

static bool Cmd_SetGameDifficulty_Execute(COMMAND_ARGS)
{
	float newDiff = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &newDiff) && newDiff >= -1 && newDiff <= 1 && pPlayer)
		pPlayer->SetDifficultyLevel(newDiff);

	return true;
}

// Water shader stuff
struct WaterShaderPropertyData {
	const char*	name;
	float*		value;
	bool		bIsPercentage;	// opacity and blend get multiplied by 100 for return value
};

static const WaterShaderPropertyData s_WaterShaderProperties[] =
{
	{	"direction",			&WaterShaderHeightMap::fWindDirection,		false	},
	{	"velocity",				&WaterShaderHeightMap::fWindVelocity,		false	},

	{	"frequency",			&WaterShaderHeightMap::fFrequency,			false	},
	{	"amplitude",			&WaterShaderHeightMap::fAmplitude,			false	},

	{	"fresnel",				&WaterShader::fFresnelAmount,				false	},

	{	"reflectivity",			&WaterShader::pVarAmounts.g,				false	},
	{	"opacity",				&WaterShader::pVarAmounts.b,				true	},
	{	"blend",				&WaterShader::pVarAmounts.a,				true	},
	{	"scrollx",				&g_afWaterScrollRate[0],					false	},
	{	"scrolly",				&g_afWaterScrollRate[1],					false	},

	{	"rainforce",			&WaterShaderDisplacement::RainVariables.r,	false	},
	{	"rainvelocity",			&WaterShaderDisplacement::RainVariables.g,	false	},
	{	"rainfalloff",			&WaterShaderDisplacement::RainVariables.b,	false	},
	{	"rainsize",				&WaterShaderDisplacement::RainVariables.a,	false	},
	{	"displaceforce",		&WaterShaderDisplacement::WadingVariables.r,	false	},
	{	"displacevelocity",		&WaterShaderDisplacement::WadingVariables.g,	false	},
	{	"displacefalloff",		&WaterShaderDisplacement::WadingVariables.b,	false	},

	{	"displacedampener",		&WaterShaderDisplacement::fDamp,			false	},
};

static bool GetWaterShaderProperty(const char* propName, float& out)
{
	if (propName)
	{
		for (UInt32 i = 0; i < SIZEOF_ARRAY(s_WaterShaderProperties, WaterShaderPropertyData); i++)
		{
			if (!_stricmp(propName, s_WaterShaderProperties[i].name))
			{
				out = *s_WaterShaderProperties[i].value;
				if (s_WaterShaderProperties[i].bIsPercentage)
					out *= 100;
				return true;
			}
		}
	}

	return false;
}

static bool Cmd_GetWaterShader_Execute(COMMAND_ARGS)
{
	result = -1.0;	// all properties must be positive so this indicates failure

	char propName[0x200] = { 0 };
	if (ExtractArgs(PASS_EXTRACT_ARGS, propName))
	{
		float propVal;
		if (GetWaterShaderProperty(propName, propVal))
			result = propVal;
	}

	return true;
}

static UInt32 uGridsToLoad_Override = -1;

// Script::OutputLocalMapPictures' exterior pass over a centered sub-grid of the loaded cells; OBSE got the same by
// patching its GridCellArray lookup while uGridsToLoad held the override.
static void OutputExteriorLocalMapPictures(UInt32 grids)
{
	bool bset = false;
	if (!MapShader::spMapBackgroundTexture)
	{
		MapShader::spMapBackgroundTexture = BSShaderManager::GetTexture("Data\\Textures\\Menus\\Map\\local\\MapPaper01.dds", 1, 0);
		bset = true;
	}

	UInt32 offset = (tes->GetGridCellA()->GetDimension() - grids) >> 1;
	for (UInt32 i = 0; i < grids; i++)
	{
		for (UInt32 j = 0; j < grids; j++)
		{
			GridCell* pgridcell = tes->GetGridCell(i + offset, j + offset);
			if (!pgridcell || !pgridcell->pCell)
				continue;
			NiPointer<BSRenderedTexture> sppic = pgridcell->pCell->TakeExteriorLocalMapPicture();
			bool bdestroy = NiSourceTexture::GetDestroyAppDataFlag();
			NiSourceTexture::SetDestroyAppDataFlag(false);
			pgridcell->pCell->WriteExteriorLocalMapTextureToFile(sppic);
			NiSourceTexture::SetDestroyAppDataFlag(bdestroy);
		}
	}

	if (bset && MapShader::spMapBackgroundTexture)
		MapShader::spMapBackgroundTexture = 0;
}

static bool Cmd_SetOLMPGrids_Execute(COMMAND_ARGS)
{
	SInt32 grids = 0;
	result = 0;

	// uGrids override must be <= original value and odd
	if (ExtractArgs(PASS_EXTRACT_ARGS, &grids) && grids > 0 && (UInt32)grids <= uGridsToLoad.uValue.u && (grids & 1))
	{
		uGridsToLoad_Override = grids;
		result = 1;
	}

	return true;
}

static bool Cmd_OLMPOR_Execute(COMMAND_ARGS)
{
	UInt32 oldGrids = uGridsToLoad.uValue.u;

	bool bDoHook = (uGridsToLoad_Override != -1);
	if (!bDoHook || !tes)
		return Script::OutputLocalMapPictures(PASS_COMMAND_ARGS);

	// temporarily modify uGridToLoad
	uGridsToLoad.uValue.u = uGridsToLoad_Override;

	if (!tes->GetInterior() && tes->GetGridCellA())
		OutputExteriorLocalMapPictures(uGridsToLoad_Override);
	else
		Script::OutputLocalMapPictures(PASS_COMMAND_ARGS);

	// restore original uGridsToLoad
	uGridsToLoad.uValue.u = oldGrids;

	return true;
}

static bool Cmd_GetGridsToLoad_Execute(COMMAND_ARGS)
{
	result = (double)uGridsToLoad.uValue.u;
	return true;
}

static bool Cmd_GlobalVariableExists_Execute(COMMAND_ARGS)
{
	char varName[0x200] = { 0 };
	result = 0;

	if (ExtractArgs(PASS_EXTRACT_ARGS, &varName))
		result = pDataHandler->GetGlobal(varName) ? 1 : 0;

	return true;
}

static bool Cmd_SetModAlias_Execute (COMMAND_ARGS)
{
	char name[0x100] = "", alias[0x100] = "";

	if (ExtractArgs(PASS_EXTRACT_ARGS, name, alias) && *name && *alias)
		result = ModTable::Get().SetAlias (name, ModTable::Get().GetModIndex (alias)) ? 1.0 : 0.0;

	DEBUG_PRINT ("SetModAlias >> %.0f", result);
	return true;
}

static bool Cmd_GetModAlias_Execute (COMMAND_ARGS)
{
	char name[0x100] = "";
	std::string alias;

	if (ExtractArgs(PASS_EXTRACT_ARGS, name) && *name)
		alias = ModTable::Get().GetAlias (name);

	AssignToStringVar (PASS_COMMAND_ARGS, alias.c_str ());

	DEBUG_PRINT ("GetModAlias >> %s", alias.c_str ());
	return true;
}

static bool Cmd_SetCameraFOV2_Execute(COMMAND_ARGS) {
	SInt32 FOV = 0;
	float FOVA = 0.0f;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &FOV)) {
		if (FOV < 0) FOVA = (1.0f / (-FOV));
		else FOVA = FOV;
		SceneGraph* world = OBSEAccess::Main_spWorldRoot<Main>();
		if (world)
			world->SetCameraFOV(FOVA, false);
		BSShaderManager::SetFOV((float)FOV);	// OBSE passes the integer argument here
	}
	return true;
}

static void GetLoadedType(UInt8 formType, int index, ArrayID arr){
	if(formType <= kFormType_TOFT){
		UInt32 idx = 0;
#ifdef VIBLIVION
		TESForm::ScopedAllFormsLock kAllFormsLock;
#endif
		for (NiTMapIterator pos = TESForm::allForms.GetFirstPos(); pos; ) {
			unsigned int formID;
			TESForm* form = NULL;
			TESForm::allForms.GetNext(pos, formID, form);
			if(form && form->GetFormType() == formType && (index == -1 || (UInt8)index == (form->GetFormID() >> 24))){
				g_ArrayMap.SetElementFormID(arr, idx, form->GetFormID());
				idx++;
			}
		}
		if(idx  == 0) _MESSAGE("No form found. It's possible that this type isn't available with the Form map, and must be taken directly from the data handler. Open an issue on github");
	}
	else{
		_MESSAGE("Invalid form type (If this is an error and the form is indeed valid, open an issue on github)");
	}
}

static bool Cmd_GetLoadedTypeArray_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 formType;
	int index = -1;
	if (ExtractArgs(PASS_EXTRACT_ARGS, &formType, &index)){
		ArrayID arr = g_ArrayMap.Create(kDataType_Numeric, true, scriptObj->GetModIndex());
		GetLoadedType(formType, index, arr);
		result = arr;
	}
	return true;
}

static ParamInfo kParams_SetNumericGameSetting[] =
{
	{	"string",	kParamType_String,	0 },
	{	"float",	kParamType_Float,	0 },
};

CommandInfo kCommandInfo_SetNumericGameSetting =
{
	"SetNumericGameSetting",
	"setngs",
	0,
	"Set a game setting from a variable",
	0,
	2,
	kParams_SetNumericGameSetting,
	HANDLER(Cmd_SetNumericGameSetting_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetNumericINISetting =
{
	"SetNumericINISetting",
	"setnis",
	0,
	"Set an INI setting from a variable",
	0,
	2,
	kParams_SetNumericGameSetting,
	HANDLER(Cmd_SetNumericINISetting_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNumericINISetting =
{
	"GetNumericINISetting",
	"getnis",
	0,
	"Get an INI setting",
	0,
	1,
	kParams_OneString,
	HANDLER(Cmd_GetNumericINISetting_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetGameLoaded =
{
	"GetGameLoaded", "", 0,
	"Returns true the first time the command is called (per script) after a game is loaded",
	0, 0, NULL, HANDLER(Cmd_GetGameLoaded_Execute), Cmd_Default_Parse, NULL, 0
};

CommandInfo kCommandInfo_GetGameRestarted =
{
	"GetGameRestarted", "OnRestart", 0, "returns true once each time game is restarted",
	0, 0, NULL, HANDLER(Cmd_GetGameRestarted_Execute), Cmd_Default_Parse, NULL, 0
};

CommandInfo kCommandInfo_GetFPS =
{
	"GetFPS",
	"",
	0,
	"Returns the current rendering FPS",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetFPS_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsGlobalCollisionDisabled =
{
	"IsGlobalCollisionDisabled",
	"",
	0,
	"Returns whether or not global collision is disabled (via the \'tcl\' console command)",
	0,
	0,
	NULL,
	HANDLER(Cmd_IsGlobalCollisionDisabled_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetDisableGlobalCollision =
{
	"SetDisableGlobalCollision",
	"",
	0,
	"Enables or disables global collision, returns the previous state",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetDisableGlobalCollision_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetDebugSelection =
{
	"GetDebugSelection",
	"",
	0,
	"returns the current selected object in the console",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetDebugSelection_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_Message[21] =
{
	{"format string",	kParamType_String, 0},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
};

static ParamInfo kParams_MessageEx[22] =
{
	{"format string",	kParamType_String, 0},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"variable",		kParamType_Float, 1},
	{"duration",		kParamType_Float, 1}
};

CommandInfo kCommandInfo_MessageEX =
{
	"MessageEX", "MsgEX",
	0,
	"Prints a formatted message",
	0, 22, kParams_MessageEx,
	HANDLER(Cmd_MessageEX_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_MessageBoxEX =
{
	"MessageBoxEX", "MBoxEX",
	0,
	"Displays a formatted messagebox",
	0, 21, kParams_Message,
	HANDLER(Cmd_MessageBoxEX_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetCrosshairRef =
{
	"GetCrosshairRef", "GetXRef",
	0,
	"returns the reference currently under the crosshair",
	0, 0, NULL,
	HANDLER(Cmd_GetCrosshairRef_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_IsModLoaded =
{
	"IsModLoaded", "",
	0,
	"returns 1 if the specified mod is currently loaded",
	0,
	1,
	kParams_OneString,
	HANDLER(Cmd_IsModLoaded_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetModIndex =
{
	"GetModIndex", "",
	0,
	"returns the index of the specified mod",
	0,
	1,
	kParams_OneString,
	HANDLER(Cmd_GetModIndex_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetSourceModIndex =
{
	"GetSourceModIndex", "",
	0,
	"returns the mod index of the mod from which the object originates",
	0,
	1,
	kParams_OneOptionalInventoryObject,
	HANDLER(Cmd_GetSourceModIndex_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetNumLoadedMods =
{
	"GetNumLoadedMods",
	"GetNumMods",
	0,
	"",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetNumLoadedMods_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetMessageIcon =
{
	"SetMessageIcon",
	"",
	0,
	"sets the .dds path of the icon to be used by the next MessageEX call",
	0,
	1,
	kParams_OneString,
	HANDLER(Cmd_SetMessageIcon_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_SetMessageSound =
{
	"SetMessageSound",
	"",
	0,
	"sets the sound ID of the sound to be played by the next MessageEX call",
	0,
	1,
	kParams_OneString,
	HANDLER(Cmd_SetMessageSound_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_GetGodMode =
{
	"GetGodMode",
	"",
	0,
	"returns true if god mode is enabled",
	0,
	0,
	NULL,
	HANDLER(Cmd_GetGodMode_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

static ParamInfo kParams_GetSoundPlaying[] =
{
	{	"string",	kParamType_String,	1 },	// sound name (empty to dump sound data to obse.log)
	{	"float",	kParamType_Float,	1 },	// distance pick radius (zero to only receive exact matches)
};

DEFINE_COMMAND(GetSoundPlaying, Returns the number of times the specified sound is playing, 0, 2, kParams_GetSoundPlaying)

DEFINE_COMMAND(GetCurrentFrameIndex,
			   returns current frame index used for calculating FPS,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetLastEnchantedItem,
			   returns the last item enchanted by the player,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetLastCreatedSpell,
			   returns the last spell created by the player,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetLastCreatedPotion,
			   returns the last potion created by the player,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(GetLastUniqueCreatedPotion,
			   returns the last unique potion created by the player,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(IsConsoleOpen,
			   returns 1 if the console window is open,
			   0,
			   0,
			   NULL);

DEFINE_COMMAND(LoadGameEx,
			   loads a saved game,
			   0,
			   SIZEOF_FMT_STRING_PARAMS,
			   kParams_FormatString);

DEFINE_COMMAND(GetStringIniSetting,
			   returns a string ini setting,
			   0,
			   SIZEOF_FMT_STRING_PARAMS,
			   kParams_FormatString);

DEFINE_COMMAND(SetStringIniSetting,
			   sets a string ini setting,
			   0,
			   SIZEOF_FMT_STRING_PARAMS,
			   kParams_FormatString);

DEFINE_COMMAND(GetGameDifficulty, returns the difficulty level of the game, 0, 0, NULL);
DEFINE_COMMAND(SetGameDifficulty, sets the difficulty level of the game from -1 to 1, 0, 1, kParams_OneFloat);

DEFINE_COMMAND(GetWaterShader, returns the value of a water shader property, 0, 1, kParams_OneString);

CommandInfo kCommandInfo_SetOLMPGrids =
{
	"SetOutputLocalMapPicturesGrids",
	"SetOLMPGrids",
	0,
	"sets the value with which to override uGridsToLoad when generating local maps with OLMPOR",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetOLMPGrids_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

CommandInfo kCommandInfo_OLMPOR =
{
	"OutputLocalMapPicturesOverride",
	"OLMPOR",
	0,
	"identical to the OutputLocalMapPictures console command, but overrides the uGridsToLoad ini setting",
	0,
	0,
	NULL,
	HANDLER(Cmd_OLMPOR_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_COMMAND(GetGridsToLoad, returns the effective value of the uGridsToLoad ini setting, 0, 0, NULL);
DEFINE_CMD_ALT(GlobalVariableExists, GlobalExists, returns 1 if a global var exists with the specified editorID, 0, kParams_OneString);
DEFINE_COMMAND(GetCellChanged, returns 1 for one frame per calling script when the player enters a new interior or exterior cell, 0, 0, NULL);

DEFINE_COMMAND(ResolveModIndex,
			   "given a mod index referring to a mod stored in the current savegame, returns that mod's current mod index",
			   0, 1, kParams_OneInt);

DEFINE_COMMAND (SetModAlias, sets the alias for a mod name, 0, 2, kParams_TwoStrings);
DEFINE_COMMAND (GetModAlias, retrieves the alias for a mod name, 0, 1, kParams_OneString);

CommandInfo kCommandInfo_SetCameraFOV2 =
{
	"SetCameraFOV2",
	"SetFOV2",
	0,
	"Set the FOV for the camera. It's similar of con_etCameraFOV but it's unbounded",
	0,
	1,
	kParams_OneInt,
	HANDLER(Cmd_SetCameraFOV2_Execute),
	Cmd_Default_Parse,
	NULL,
	0
};

DEFINE_CMD_ALT(GetLoadedTypeArray, GLTA, "Return an array with all Loaded form of type and optionally with specific mod index" , 0, kParams_OneInt_OneOptionalInt);
