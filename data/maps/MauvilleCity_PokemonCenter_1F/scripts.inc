.set LOCALID_NURSE, 1

MauvilleCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

MauvilleCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_MAUVILLE_CITY
	call Common_EventScript_UpdateBrineyLocation
	goto MauvilleCity_PokemonCenter_1F_EventScript_SetMauvilleOldManGfx
	end

MauvilleCity_PokemonCenter_1F_EventScript_SetMauvilleOldManGfx::
	special SetMauvilleOldManObjEventGfx
	end

MauvilleCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

MauvilleCity_PokemonCenter_1F_EventScript_Woman1::
	msgbox MauvilleCity_PokemonCenter_1F_Text_ManOverThereSaysWeirdThings, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_EventScript_Woman2::
	msgbox MauvilleCity_PokemonCenter_1F_Text_MyDataUpdatedFromRecordCorner, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox MauvilleCity_PokemonCenter_1F_Text_RecordCornerSoundsFun, MSGBOX_NPC
	end

MauvilleCity_PokemonCenter_1F_Text_ManOverThereSaysWeirdThings:
	.string "Ejem doar gezien?\n"
	.string "Diene roarn!\p"
	.string "Da komt na Knokke, en wudder\n"
	.string "moetn da mo normoal vindn!\p"
	.string "Sowieso van Mjinde!$"

MauvilleCity_PokemonCenter_1F_Text_MyDataUpdatedFromRecordCorner:
	.string "Boven eje den DataHoek,\n"
	.string "zoda jen data vo wa da hip es in\l"
	.string "De Panne overal heliek stoat.\p"
	.string "Nu is die data etzelfste gelik bie\n"
	.string "minne moat!\p"
	.string "Waveurn da da dient?\n"
	.string "Zeg witi, nog zo van die\l"
	.string "onnoezele utsproakn daje wilt doen\l"
	.string "in een Pokémon romhack?$"

MauvilleCity_PokemonCenter_1F_Text_RecordCornerSoundsFun:
	.string "Den DataHoek is ip 't eerste!\n"
	.string "Check et!$"

