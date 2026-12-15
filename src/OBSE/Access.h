#pragma once
// Members the decomp keeps private that OBSE read by offset. Classes that need it declare
// `friend struct OBSEAccess;` under VIBLIVION_OBSE.

// Templates, so users need only the classes they touch to be complete.
#define OBSE_FIELD(Name, Class, Member) template <class C> static auto& Name(C* o) { return o->Member; }

struct OBSEAccess
{
	// interface
	OBSE_FIELD(Tile_xTraits, Tile, xTraits)
	OBSE_FIELD(TileValue_bIsNumber, Tile::Value, bIsNumber)
	OBSE_FIELD(MessageMenu_pText, MessageMenu, pText)
	OBSE_FIELD(MessageMenu_fpResult, MessageMenu, fpResult)
	OBSE_FIELD(AlchemyMenu_pNewPotion, AlchemyMenu, pNewPotion)
	OBSE_FIELD(AlchemyMenu_pMortor, AlchemyMenu, pMortor)
	OBSE_FIELD(AlchemyMenu_pAlembic, AlchemyMenu, pAlembic)
	OBSE_FIELD(AlchemyMenu_pCalcinator, AlchemyMenu, pCalcinator)
	OBSE_FIELD(AlchemyMenu_pRetort, AlchemyMenu, pRetort)
	OBSE_FIELD(ContainerMenu_pLastFocus, ContainerMenu, pLastFocus)
	OBSE_FIELD(ContainerMenu_iFilterFor, ContainerMenu, iFilterFor)
	OBSE_FIELD(MagicMenu_iFilterFor, MagicMenu, iFilterFor)
	OBSE_FIELD(MagicMenu_xSpellList, MagicMenu, xSpellList)
	OBSE_FIELD(SpellPurchaseMenu_pActor, SpellPurchaseMenu, pActor)
	OBSE_FIELD(SpellPurchaseMenu_spellList, SpellPurchaseMenu, spellList)
	OBSE_FIELD(BookMenu_pScroll, BookMenu, pScroll)
	OBSE_FIELD(InventoryMenu_iFilterFor, InventoryMenu, iFilterFor)
	OBSE_FIELD(QuantityMenu_inumber, QuantityMenu, inumber)
	OBSE_FIELD(QuantityMenu_iId, QuantityMenu, iId)
	OBSE_FIELD(QuantityMenu_pScrollBar, QuantityMenu, pScrollBar)
	OBSE_FIELD(QuantityMenu_pTarget, QuantityMenu, pTarget)
	OBSE_FIELD(ClassMenu_pClass, ClassMenu, pClass)
	OBSE_FIELD(MapMenu_pWorldFocus, MapMenu, pWorldFocus)
	OBSE_FIELD(MapMenu_iWorldMapWidth, MapMenu, iWorldMapWidth)
	OBSE_FIELD(MapMenu_iWorldMapXMin, MapMenu, iWorldMapXMin)
	OBSE_FIELD(MapMenu_iWorldMapXMax, MapMenu, iWorldMapXMax)
	OBSE_FIELD(MapMenu_pMapMarkerList, MapMenu, pMapMarkerList)
	static UInt32& Script_m_iButtonOwner() { return Script::m_iButtonOwner; }

	OBSE_FIELD(Main_bQuitGame, Main, bQuitGame)

	// inventory
	OBSE_FIELD(TESContainer_objectList, TESContainer, objectList)
	template <class C> static SInt32 ItemChange_GetAmountNonDefaultExtra(C* o) { return o->GetAmountNonDefaultExtra(); }

	// magic, active effects
	OBSE_FIELD(EffectItem_data, EffectItem, data)
	OBSE_FIELD(EffectItem_pScriptEffectData, EffectItem, pScriptEffectData)
	OBSE_FIELD(EffectItem_fRawCost, EffectItem, fRawCost)
	OBSE_FIELD(EffectItemList_iHostileCount, EffectItemList, iHostileCount)
	OBSE_FIELD(SpellItem_data, SpellItem, data)
	OBSE_FIELD(EnchantmentItem_data, EnchantmentItem, data)
	OBSE_FIELD(ScriptEffect_pScript, ScriptEffect, pScript)
	OBSE_FIELD(ScriptEffect_pEffectLocals, ScriptEffect, pEffectLocals)
	OBSE_FIELD(ValueModifierEffect_eWhichActorValue, ValueModifierEffect, eWhichActorValue)
	OBSE_FIELD(TelekinesisEffect_pRef, TelekinesisEffect, pRef)

	// actors, actor values, player
	OBSE_FIELD(TESSkill_data, TESSkill, data)
	OBSE_FIELD(LowProcess_pGameModifiers, LowProcess, pGameModifiers)
	OBSE_FIELD(TESActorBaseData_actorData, TESActorBaseData, actorData)
	OBSE_FIELD(TESNPC_pHair, TESNPC, pHair)
	OBSE_FIELD(Actor_CastPowers, Actor, CastPowers)
	template <class C, class S> static auto Actor_GetCastPowerItem(C* o, S* power) { return o->GetCastPowerItem(power); }
	template <class C, class S> static void Actor_AddCastPower(C* o, S* power) { o->AddCastPower(power); }
	OBSE_FIELD(CombatController_pTargetList, CombatController, pTargetList)
	OBSE_FIELD(CombatController_CurrentAllies, CombatController, CurrentAllies)
	OBSE_FIELD(CombatController_pRangeMagicItems, CombatController, pRangeMagicItems)
	OBSE_FIELD(CombatController_pMeleeMagic, CombatController, pMeleeMagic)
	OBSE_FIELD(CombatController_pRangedMagic, CombatController, pRangedMagic)
	OBSE_FIELD(CombatController_pRestoreMagic, CombatController, pRestoreMagic)
	OBSE_FIELD(CombatController_pChosenBuffMagic, CombatController, pChosenBuffMagic)
	OBSE_FIELD(CombatController_pChosenBoundArmorMagic, CombatController, pChosenBoundArmorMagic)
	OBSE_FIELD(CombatController_pChosenBoundWeaponMagic, CombatController, pChosenBoundWeaponMagic)
	OBSE_FIELD(CombatController_pChosenSummoningMagic, CombatController, pChosenSummoningMagic)
	OBSE_FIELD(ProcessLists_MiddleHighReferenceProcessList, ProcessLists, MiddleHighReferenceProcessList)
	OBSE_FIELD(ProcessLists_LowReferenceProcessList, ProcessLists, LowReferenceProcessList)
	OBSE_FIELD(PlayerCharacter_cMurder, PlayerCharacter, cMurder)
	OBSE_FIELD(PlayerCharacter_iNumberTraining, PlayerCharacter, iNumberTraining)
	OBSE_FIELD(PlayerCharacter_pOccupiedRegion, PlayerCharacter, pOccupiedRegion)
	OBSE_FIELD(PlayerCharacter_pAttributeSkillCounts, PlayerCharacter, pAttributeSkillCounts)
	OBSE_FIELD(PlayerCharacter_fSkillAdvancementUses, PlayerCharacter, fSkillAdvancementUses)
	template <class C, class... A> static float MagicCaster_GetMagicEffectivenessModifier(C* o, A... a) { return o->GetMagicEffectivenessModifier(a...); }
	template <class C> static void RaceSexMenu_UpdatePlayerBody() { C::UpdatePlayerBody(); }

	// magic effects
	OBSE_FIELD(EffectSetting_data, EffectSetting, data)
	OBSE_FIELD(EffectSetting_pCounterEffects, EffectSetting, pCounterEffects)
	OBSE_FIELD(EffectSetting_iEffectLoadedCount, EffectSetting, iEffectLoadedCount)
	OBSE_FIELD(EffectSetting_iAssociatedItemLoadedCount, EffectSetting, iAssociatedItemLoadedCount)

	// quests
	OBSE_FIELD(PlayerCharacter_pActiveQuest, PlayerCharacter, pActiveQuest)
	OBSE_FIELD(Date_sDate, Date, sDate)
	OBSE_FIELD(Date_sYear, Date, sYear)
	template <class C> static UInt16* Date_DaysBeforeMonth(C*) { return C::DaysBeforeMonth; }

	// misc forms
	template <class C = TESDescription> static auto& TESDescription_pCurrentDescription() { return C::pCurrentDescription; }
	template <class C = TESDescription> static auto& TESDescription_cDescription() { return C::cDescription; }
	OBSE_FIELD(TESSkill_SkillLevelText, TESSkill, SkillLevelText)
	OBSE_FIELD(TESObjectLIGH_data, TESObjectLIGH, data)
	OBSE_FIELD(TESObjectDOOR_cFlags, TESObjectDOOR, cFlags)

	// leveled lists
	OBSE_FIELD(TESLeveledList_leveledList, TESLeveledList, leveledList)
	OBSE_FIELD(TESLevCreature_pTemplate, TESLevCreature, pTemplate)

	// combat styles
	OBSE_FIELD(TESCombatStyle_pAdvancedData, TESCombatStyle, pAdvancedData)

	// creatures, races, classes, factions
	OBSE_FIELD(TESFaction_m_rankDataList, TESFaction, m_rankDataList)
	OBSE_FIELD(TESRace_EyeList, TESRace, EyeList)
	OBSE_FIELD(TESRace_pTailModels, TESRace, pTailModels)
	OBSE_FIELD(TESCreature_Data, TESCreature, Data)
	OBSE_FIELD(TESCreature_cHandReach, TESCreature, cHandReach)
	OBSE_FIELD(TESCreature_fBaseScale, TESCreature, fBaseScale)
	OBSE_FIELD(TESCreature_pSoundCreature, TESCreature, pSoundCreature)
	OBSE_FIELD(CreatureSounds_pSoundListArray, CreatureSounds, pSoundListArray)

	// text input
	OBSE_FIELD(TESObjectBOOK_Data, TESObjectBOOK, Data)

	// cells, worldspaces, path grids, weather
	template <class C> static auto TESObjectCELL_GetInteriorData(C* o) { return o->GetInteriorData(); }
	template <class C> static auto TESObjectCELL_GetExteriorData(C* o) { return o->GetExteriorData(); }
	OBSE_FIELD(TESWorldSpace_cFlags, TESWorldSpace, cFlags)
	OBSE_FIELD(TESWorldSpace_pClimate, TESWorldSpace, pClimate)
	OBSE_FIELD(TESPathGrid_InterGridConnections, TESPathGrid, InterGridConnections)
	OBSE_FIELD(TESPathGrid_LinkedPoints, TESPathGrid, LinkedPoints)
	OBSE_FIELD(TESClimate_ucData, TESClimate, ucData)
	OBSE_FIELD(TESWeather_ucWeatherData, TESWeather, ucWeatherData)
	OBSE_FIELD(TESWeather_fFogData, TESWeather, fFogData)
	OBSE_FIELD(TESWeather_uiColorData, TESWeather, uiColorData)
	OBSE_FIELD(TESWeather_fHDRData, TESWeather, fHDRData)
	OBSE_FIELD(Sky_pOverrideWeather, Sky, pOverrideWeather)

	// misc references, projectiles
	OBSE_FIELD(TESObjectREFR_fRefScale, TESObjectREFR, fRefScale)
	OBSE_FIELD(MapMarkerData_sType, MapMarkerData, sType)
	OBSE_FIELD(ArrowProjectile_fAge, ArrowProjectile, fAge)
	OBSE_FIELD(ArrowProjectile_fSpeed, ArrowProjectile, fSpeed)
	OBSE_FIELD(ArrowProjectile_pShooter, ArrowProjectile, pShooter)
	OBSE_FIELD(ArrowProjectile_pEnchantment, ArrowProjectile, pEnchantment)
	OBSE_FIELD(ArrowProjectile_pBowEnchantment, ArrowProjectile, pBowEnchantment)
	OBSE_FIELD(ArrowProjectile_pPoison, ArrowProjectile, pPoison)
	OBSE_FIELD(MagicProjectile_fSpeed, MagicProjectile, fSpeed)
	OBSE_FIELD(MagicProjectile_fDistanceMoved, MagicProjectile, fDistanceMoved)
	OBSE_FIELD(MagicProjectile_pSpell, MagicProjectile, pSpell)
	OBSE_FIELD(NonActorMagicCaster_pCasterObject, NonActorMagicCaster, pCasterObject)
	OBSE_FIELD(TESObjectACTI_pSoundLoop, TESObjectACTI, pSoundLoop)
	OBSE_FIELD(TESObjectLIGH_m_pSound, TESObjectLIGH, m_pSound)
	OBSE_FIELD(ProcessLists_MagicEffectList, ProcessLists, MagicEffectList)
	// 0 open, 1 close, 2 loop
	template <class C> static auto& TESObjectDOOR_Sound(C* o, UInt32 i) { return i == 0 ? o->pOpenSound : i == 1 ? o->pCloseSound : o->pLoopSound; }
	template <class C> static auto& TESObjectCONT_Sound(C* o, UInt32 i) { return i == 0 ? o->pOpenSound : o->pCloseSound; }

	// game, string, sound commands; statics take the class as the template argument
	OBSE_FIELD(TESSound_data, TESSound, data)
	OBSE_FIELD(HUDInfoMenu_pLastObject, HUDInfoMenu, pLastObject)
	OBSE_FIELD(InterfaceManager_pPickRef, InterfaceManager, pPickRef)
	OBSE_FIELD(AudioManager_pSoundList, AudioManager, pSoundList)
	OBSE_FIELD(AudioManager_pMovingRefrList, AudioManager, pMovingRefrList)
	OBSE_FIELD(TESGameSound_pName, TESGameSound, pName)
	OBSE_FIELD(TESGameSound_vCurrentPosition, TESGameSound, vCurrentPosition)
	OBSE_FIELD(TESGameSound_uiSoundType, TESGameSound, uiSoundType)
	OBSE_FIELD(TESBipedModelForm_bipedModel, TESBipedModelForm, bipedModel)
	OBSE_FIELD(TESBipedModelForm_worldModel, TESBipedModelForm, worldModel)
	OBSE_FIELD(TESBipedModelForm_inventoryIcon, TESBipedModelForm, inventoryIcon)
	template <class C> static auto TESFaction_GetRankData(C* o, SInt32 i) { return o->GetRankData(i); }
	template <class C> static auto& TES_bCollisionDisable() { return C::bCollisionDisable; }
	template <class C> static auto& Main_spWorldRoot() { return C::spWorldRoot; }
	template <class C> static auto& Script_m_cButtonValue() { return C::m_cButtonValue; }

	// inventory commands (item base values)
	OBSE_FIELD(TESValueForm_iValue, TESValueForm, iValue)
	OBSE_FIELD(TESHealthForm_iHealth, TESHealthForm, iHealth)
	OBSE_FIELD(TESEnchantableForm_iAmountofEnchantment, TESEnchantableForm, iAmountofEnchantment)
	OBSE_FIELD(TESQualityForm_cQuality, TESQualityForm, cQuality)
	OBSE_FIELD(TESAttackDamageForm_sAttackDamage, TESAttackDamageForm, sAttackDamage)
	OBSE_FIELD(TESAmmo_data, TESAmmo, data)
	OBSE_FIELD(TESObjectARMO_data, TESObjectARMO, data)
	OBSE_FIELD(TESBipedModelForm_bipedModelData, TESBipedModelForm, bipedModelData)
	OBSE_FIELD(TESModel_cModel, TESModel, cModel)
	OBSE_FIELD(TESTexture_TextureName, TESTexture, TextureName)
	OBSE_FIELD(TESFullName_cFullName, TESFullName, cFullName)
	OBSE_FIELD(TESObjectCONT_cContFlags, TESObjectCONT, cContFlags)
	OBSE_FIELD(IngredientItem_data, IngredientItem, data)
	OBSE_FIELD(AlchemyItem_data, AlchemyItem, data)

	// AI, packages
	OBSE_FIELD(TESAIForm_AIData, TESAIForm, AIData)
	OBSE_FIELD(TESAIForm_AIPackList, TESAIForm, AIPackList)
	OBSE_FIELD(PackageList_listPackages, PackageList, listPackages)
	OBSE_FIELD(TESPackage_PackData, TESPackage, PackData)
	OBSE_FIELD(TESPackage_pPackLoc, TESPackage, pPackLoc)
	OBSE_FIELD(TESPackage_pPackTarg, TESPackage, pPackTarg)
	OBSE_FIELD(PackageSchedule_PSData, PackageSchedule, PSData)
	OBSE_FIELD(PackageLocation_eLocType, PackageLocation, eLocType)
	OBSE_FIELD(PackageLocation_iRad, PackageLocation, iRad)
	OBSE_FIELD(PackageLocation_pObject, PackageLocation, pObject)
	OBSE_FIELD(PackageLocation_eObjType, PackageLocation, eObjType)
	OBSE_FIELD(PackageTarget_eTargType, PackageTarget, eTargType)
	OBSE_FIELD(PackageTarget_pObject, PackageTarget, pObject)
	OBSE_FIELD(PackageTarget_eObjType, PackageTarget, eObjType)
	OBSE_FIELD(PackageTarget_iValue, PackageTarget, iValue)
	OBSE_FIELD(Animation_pCurrentSequence, Animation, pCurrentSequence)
	OBSE_FIELD(PlayerCharacter_p1stPersonAnimation, PlayerCharacter, p1stPersonAnimation)
	OBSE_FIELD(bhkCharacterListener_eSupportMaterial, bhkCharacterListener, eSupportMaterial)
	// Repro.cpp (toggle snapshot)
	OBSE_FIELD(PlayerCharacter_bUFOMode, PlayerCharacter, bUFOMode)
	template <class C> static auto& CombatController_bProcessCombat() { return C::bProcessCombat; }
};

#define PRIV(obj, Name) OBSEAccess::Name(obj)
