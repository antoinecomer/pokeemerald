.set LOCALID_WALLY, 6
.set LOCALID_WALLYS_UNCLE, 7
.set LOCALID_SCOTT, 11

MauvilleCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_OnTransition
	.byte 0

MauvilleCity_OnTransition:
	setflag FLAG_VISITED_MAUVILLE_CITY
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION
	setflag FLAG_SYS_TV_START
	clearflag FLAG_MAUVILLE_GYM_BARRIERS_STATE
	setvar VAR_MAUVILLE_GYM_STATE, 0
	call_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_MoveWattsonBackToGym
	end

MauvilleCity_EventScript_MoveWattsonBackToGym::
	clearflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	setflag FLAG_WATTSON_REMATCH_AVAILABLE
	return

MauvilleCity_EventScript_MagnezoneEvo::
	msgbox MauvilleCity_EventScript_MagnezoneEvo_Text, MSGBOX_NPC
	end

MauvilleCity_EventScript_MagnezoneEvo_Text:
	.string "Did you know that Magneton can\n"
	.string "evolve? Do you know how?\p"
	.string "I am really curious about this.\p"
	.string "I heard it involves a ThunderStone,\n"
	.string "but if you use it, nothing happens!\p"
	.string "What do you mean I should check the\n"
	.string "Evolution tab in the Pokédex?\p"
	.string "I… I don't even have one yet…$"

MauvilleCity_EventScript_MagnezoneEvo_Magneton::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MAGNETON, CRY_MODE_NORMAL
	msgbox MauvilleCity_EventScript_MagnezoneEvo_Magneton_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MauvilleCity_EventScript_MagnezoneEvo_Magneton_Text:
	.string "Magneton: Magne! Ton!$"

MauvilleCity_EventScript_Boy::
	msgbox MauvilleCity_Text_NurseHurtMonBackToHealth, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac::
	msgbox MauvilleCity_Text_AllSortsOfPeopleComeThrough, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman::
	msgbox MauvilleCity_Text_RydelVeryGenerous, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy::
	msgbox MauvilleCity_Text_PokemonCanJumpYouOnBike, MSGBOX_NPC
	end

MauvilleCity_EventScript_CitySign::
	msgbox MauvilleCity_Text_CitySign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GymSign::
	msgbox MauvilleCity_Text_GymSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_BikeShopSign::
	msgbox MauvilleCity_Text_BikeShopSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GameCornerSign::
	msgbox MauvilleCity_Text_GameCornerSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_SchoolKidM::
	lock
	faceplayer
	goto_if_set FLAG_TV_EXPLAINED, MauvilleCity_EventScript_TVExplained
	msgbox MauvilleCity_Text_ExplainTV, MSGBOX_DEFAULT
	setflag FLAG_TV_EXPLAINED
	release
	end

MauvilleCity_EventScript_TVExplained::
	msgbox MauvilleCity_Text_BeenCheckingOutTV, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_UncleAskPlayerToBattleWally
	msgbox MauvilleCity_Text_UncleHesTooPeppy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_UncleAskPlayerToBattleWally::
	msgbox MauvilleCity_Text_UncleCanYouBattleWally, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_Wally::
	lockall
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_WallyRequestBattleAgain
	applymovement LOCALID_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWantToChallengeGym, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_UncleYourePushingIt, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_WallyWeCanBeatAnyone, MSGBOX_DEFAULT
	applymovement LOCALID_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_WALLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WALLY, Common_Movement_Delay48
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWillYouBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_EventScript_BattleWallyPrompt::
	call_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_BattleWally
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DeclineWallyBattle
	closemessage
	switch VAR_FACING
	case DIR_NORTH, MauvilleCity_EventScript_WallyAndUncleExitNorth
	case DIR_EAST, MauvilleCity_EventScript_WallyAndUncleExitEast
	end

MauvilleCity_EventScript_WallyAndUncleExitNorth::
	applymovement OBJ_EVENT_ID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth1
	applymovement LOCALID_WALLY, MauvilleCity_Movement_WallyExitNorth1
	applymovement LOCALID_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth1
	waitmovement 0
	applymovement LOCALID_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement OBJ_EVENT_ID_PLAYER, MauvilleCity_Movement_PlayerFaceUncleNorth
	applymovement LOCALID_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerNorth
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth2
	applymovement LOCALID_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth2
	applymovement LOCALID_WALLY, MauvilleCity_Movement_WallyExitNorth2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_WallyAndUncleExitEast::
	applymovement OBJ_EVENT_ID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast1
	applymovement LOCALID_WALLY, MauvilleCity_Movement_WallyExitEast1
	applymovement LOCALID_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast1
	waitmovement 0
	applymovement LOCALID_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerEast
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast2
	applymovement LOCALID_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast2
	applymovement LOCALID_WALLY, MauvilleCity_Movement_WallyExitEast2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_DefeatedWally::
	removeobject LOCALID_WALLY
	removeobject LOCALID_WALLYS_UNCLE
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE
	setflag FLAG_DEFEATED_WALLY_MAUVILLE
	setvar VAR_WALLY_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottApproachPlayerNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottApproachPlayerEast
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MauvilleCity_Text_ScottYouDidntHoldBack, MSGBOX_DEFAULT
	closemessage
	addvar VAR_SCOTT_STATE, 1
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottExitEast
	removeobject LOCALID_SCOTT
	releaseall
	end

MauvilleCity_EventScript_ScottApproachPlayerNorth::
	addobject LOCALID_SCOTT
	applymovement LOCALID_SCOTT, MauvilleCity_Movement_ScottApproachPlayerNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottApproachPlayerEast::
	setobjectxyperm LOCALID_SCOTT, 12, 13
	addobject LOCALID_SCOTT
	applymovement LOCALID_SCOTT, MauvilleCity_Movement_ScottApproachPlayerEast
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitNorth::
	applymovement OBJ_EVENT_ID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitNorth
	applymovement LOCALID_SCOTT, MauvilleCity_Movement_ScottExitNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitEast::
	applymovement OBJ_EVENT_ID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitEast
	applymovement LOCALID_SCOTT, MauvilleCity_Movement_ScottExitEast
	waitmovement 0
	return

MauvilleCity_EventScript_BattleWally::
	msgbox MauvilleCity_Text_WallyHereICome, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_MAUVILLE, MauvilleCity_Text_WallyDefeat
	applymovement LOCALID_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyIllGoBackToVerdanturf, MSGBOX_DEFAULT
	applymovement LOCALID_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_ThankYouNotEnoughToBattle, MSGBOX_DEFAULT
	applymovement LOCALID_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_UncleNoNeedToBeDown, MSGBOX_DEFAULT
	return

MauvilleCity_EventScript_DeclineWallyBattle::
	setflag FLAG_DECLINED_WALLY_BATTLE_MAUVILLE
	msgbox MauvilleCity_Text_WallyMyUncleWontKnowImStrong, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallyRequestBattleAgain::
	applymovement LOCALID_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_WallyPleaseBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_Movement_WallyExitNorth1:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	step_end

MauvilleCity_Movement_WallyExitEast1:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallyExitNorth2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_WallyExitEast2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast2:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitNorth:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitEast:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast1:
	delay_16
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth1:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_WallysUncleExitNorth1:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

MauvilleCity_Movement_WallysUncleExitEast1:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_PlayerFaceUncleNorth:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerNorth:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerEast:
	walk_right
	walk_up
	step_end

MauvilleCity_Movement_WallysUncleExitNorth2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallysUncleExitEast2:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_ScottApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

MauvilleCity_Movement_ScottExitNorth:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottExitEast:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_EventScript_Wattson::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_ReceivedThunderbolt
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, MauvilleCity_EventScript_CompletedNewMauville
	goto_if_set FLAG_GOT_BASEMENT_KEY_FROM_WATTSON, MauvilleCity_EventScript_BegunNewMauville
	msgbox MauvilleCity_Text_WattsonNeedFavorTakeKey, MSGBOX_DEFAULT
	giveitem ITEM_BASEMENT_KEY
	setflag FLAG_GOT_BASEMENT_KEY_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_BegunNewMauville::
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CompletedNewMauville::
	msgbox MauvilleCity_Text_WattsonThanksTakeTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_THUNDERBOLT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ReceivedThunderbolt::
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_RegisterWallyCall::
	lockall
	pokenavcall MauvilleCity_Text_WallyPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MauvilleCity_Text_RegisteredWally, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WALLY_MATCH_CALL
	clearflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	releaseall
	end

MauvilleCity_Text_UncleHesTooPeppy:
	.string "Nonkel: 't Es sins al die Pokémons é!\n"
	.string "Dien klapt van nie anders mé…\l"
	.string "Datie een 'obby zoekt é…\p"
	.string "lik ne moestun onder'odn…$"

MauvilleCity_Text_WallyWantToChallengeGym:
	.string "Wally: YEET OLLEMOALE!\p"
	.string "'k Goa ke twôn'n oedaje ne 'Hiem' Leidr\n"
	.string "goe ip ze mulle moe geevn.\p"
	.string "Check et ut! En peace ollemolle!\n"
	.string "En fuck al de hoaters!$"

MauvilleCity_Text_UncleYourePushingIt:
	.string "Nonkel: Wally, Wally, Wally.\p"
	.string "Peisdje gij nu echt,\n"
	.string "ge n'èt nog ma juste je jiste Pokémon.\p"
	.string "Allez, daje gie, me je klitoren,\n"
	.string "n'en gym leidr moe utdoagn?\l"
	.string "En dabie, gie èt nog e werkske daje\l"
	.string "moe afwerkn in minne moestun.$"

MauvilleCity_Text_WallyWeCanBeatAnyone:
	.string "Wally: Fuck you! Hoater.\p"
	.string "Me Ralts in m'n team,\n"
	.string "da goa wel lukk'n whé!$"

MauvilleCity_Text_WallyWillYouBattleMe:
	.string "Wally: Oh! Yeeps, {PLAYER}!\p"
	.string "'k Wou 'k ik geweune twônn\n"
	.string "da'k ik hjil aljinne kun temm'n.\p"
	.string "{PLAYER}, loat mie bewijzn da min\n"
	.string "nonkel ne hoatr es.$"

MauvilleCity_Text_WallyMyUncleWontKnowImStrong:
	.string "Wally: FAHHHHHHHHHHHH!$"

MauvilleCity_Text_UncleCanYouBattleWally:
	.string "Nonkel: 't Wa {PLAYER}{KUN} zeker é?\n"
	.string "Kundje gie wa intellihense\l"
	.string "biebrengn oan Wally me zin klitoren?\p"
	.string "'t I da gin doen an.$"

MauvilleCity_Text_WallyPleaseBattleMe:
	.string "Wally: {PLAYER}, check et ut!\n"
	.string "Allee, ge moet da toch ke hezien èn?$"

MauvilleCity_Text_WallyHereICome:
	.string "Wally: {PLAYER}, merci.\n"
	.string "Kiek hastn, zo doe je da,\l"
	.string "iemand ip ze mulle heevn!$"

MauvilleCity_Text_WallyDefeat:
	.string "Wally: … … … … … … …\p"
	.string "… … … … … … … …\p"
	.string "FAHHHHHHHHHHHH!$"

MauvilleCity_Text_WallyIllGoBackToVerdanturf:
	.string "Wally: Nonkel… kiekt,'k Ga 'k ik\n"
	.string "junne moestun ke goan inspcteren…$"

MauvilleCity_Text_ThankYouNotEnoughToBattle:
	.string "{PLAYER}, ge zit welbedankt.\n"
	.string "Pokémons temmn, content creator,\p"
	.string "wannjir goat ie em nu ne ke\n"
	.string "helik elkne mensch me zin diplom'\l"
	.string "ljirn zinn'n tid verschijtn aan\l"
	.string "ne miserabelen bureau?$"

MauvilleCity_Text_UncleNoNeedToBeDown:
	.string "Nonkel: Wally, ge zie de zeune\n"
	.string "van u moedre, en gèt min klitoren.\p"
	.string "Woar é den tidde daje oant\n"
	.string "joagn woart ip en oaze, allez,\l"
	.string "tis te zehhen, e Lopunny é.\p"
	.string "Gèt gie ton 't jin en 't andr ontdekt é.\p"
	.string "............ hwoêd.\p"
	.string "Allee, komt gie ma mee,\l"
	.string "kheb WAP vo je hemoakt.$"

MauvilleCity_Text_UncleVisitUsSometime:
	.string "Nonkel: {PLAYER}{KUN}, ting mie\n"
	.string "dat ie stiefvjille nor u ipkiekt.\l"
	.string "Wit daje gie altid welgekom'n zit\l"
	.string "bie oes.\p"
	.string "Aje ier geweune de boane volgt,\n"
	.string "no links, en ton vulle pulle\l"
	.string "rechtn deure, komdje ip oes ut.$"


MauvilleCity_Text_WallyPokenavCall:
	.string "… … … … … …\n"
	.string "… … … … … Biep!\p"
	.string "Wally: Jeet, {PLAYER}!\p"
	.string "Check et ut!\n"
	.string "'k Èn ne nieuwe Pokénav!\p"
	.string "En 'k ben 'k ik e fielmptje oant\n"
	.string "moakn oe da da marcheert!\p"
	.string "Tshow é!… … … …\n"
	.string "En fuck al de hoatrs!\p"
	.string "… … … … … Click!$"

MauvilleCity_Text_RegisteredWally:
	.string "Wally me zin klitoren\n"
	.string "is in den Pokénav,\p"
	.string "Check et ut!$"

MauvilleCity_Text_ScottYouDidntHoldBack:
	.string "Scott: Hehe…\n"
	.string "'k Woarn na de match ant kiekn!\l"
	.string "Vanut minne kukstoel!\p"
	.string "Ahum, ik bedoel...\p"
	.string "als journalist moet ik A.N. spreken.\n"
	.string "A BEE N zelfs. Beschaafd!\p"
	.string "Loopt je beginnersgeluk\n"
	.string "niet stilaan uit?\p"
	.string "Maar goed, toegegeven!\p"
	.string "Jij en Wally met zijn oorlellen\n"
	.string "die kleven aan zijn hoofd,\l"
	.string "tonen wel degelijk talent!\p"
	.string "Ik weet op wie ik mijn geld\n"
	.string "moet inzetten.\p"
	.string "Natuurlijk,\n"
	.string "wat zal je doen als je een\l"
	.string "capabele Temmer tegenkomt?$"

MauvilleCity_Text_WattsonNeedFavorTakeKey:
	.string "Wattson: Oh, {PLAYER}{KUN}!\n"
	.string "Gie èt poer! E moteurke!\l"
	.string "'k Zie da geirn, wahahahaha!\p"
	.string "Hwoêd! 'k Èt beslootn!\n"
	.string "{PLAYER}{KUN}! Kundje gie ntwadde\n"
	.string "vo mie doene?\p"
	.string "Lang heleeden...lang, lang heleden,\n"
	.string "in e halaxie ver vandoan...\l"
	.string "Wahahaha! Mo serieus efkes.\p"
	.string "Knokke zat me e hrwrôt probljim.\p"
	.string "Marhinoaln en dikke nekkn.\p"
	.string "Kiekt na Knokke Off, ze lachn oes ut!\p" 
	.string "Peisdje da we doar nog nwoois nie\n"
	.string "an gepeist adn? Toet!\p"
	.string "Wudr adn zelve, e mahhtige oplossing.\n"
	.string "Ze ollemoale dumpn, in MJINDE!\p"
	.string "'t Es ton e accidentje gebeurd, en eh,\n"
	.string "jah. Hmm!\p"
	.string "Lang ver'oal kort,\n"
	.string "kundje gie dien ultrafragielen\l"
	.string "stroomgenerator gon utzettn?$"

MauvilleCity_Text_WattsonWontBeChallenge:
	.string "Wattson: Ge moe nie treur nie.\n"
	.string "'t Es eihelik stifhemaklik.\p"
	.string "Om na Mjinde te goan moej ier\n"
	.string "'t padje na benjidn volgn en surfn.\p"
	.string "Gie kunt da!\n"
	.string "Wahahahaha!$"

MauvilleCity_Text_WattsonThanksTakeTM:
	.string "Wattson: Wahahahaha!\p"
	.string "'k Wist et, {PLAYER}{KUN}! Gie ziej gie\n"
	.string "nogal e pateeken é!\p"
	.string "Als bedankingsje, ierrrrrrsé!\n"
	.string "Thunderbolt!\p"
	.string "Vang!!$"

MauvilleCity_Text_WattsonYoungTakeCharge:
	.string "Wattson: Wahahahaha!\p"
	.string "Jong en nimt initiatief!\n"
	.string "Da ziekik geirn whé!$"

MauvilleCity_Text_NurseHurtMonBackToHealth:
	.string "De meschn, allez, die Temmers,\n"
	.string "ze loatn under mons battrn vo geld…\p"
	.string "Ma ze roakn ton gewond, é.\n"
	.string "Zie mo daje ze ton gauwe noar\l"
	.string "een Pokécenter bringt, of anders\l"
	.string "zieje een dik stukske krapul.$"

MauvilleCity_Text_AllSortsOfPeopleComeThrough:
	.string "Ze klappn nu van dien tunnel\n"
	.string "ier bitje verdr open te doen, mo...\p"
	.string "Welk volk ga da me zich meebringn?\n"
	.string "Die margis van Kortrik zeker!\l"
	.string "En die doen ollemoal DRUGS! DRUUUGS!!$"

MauvilleCity_Text_RydelVeryGenerous:
	.string "Eje nog ginne vélo?\p"
	.string "Ge kun ier jin kwôpn. Mo past ip.\n"
	.string "'t Zin recessieprijzn, da wel.$"

MauvilleCity_Text_PokemonCanJumpYouOnBike:
	.string "Zelf aje me de vélo goa,\n"
	.string "kunn' Pokémons jen aanvalln.\l"
	.string "'t Es damée dakkik juste in minne zetel\l"
	.string "bluf zittn.\p"
	.string "Mo 'k n'eb 'k ik wok gin avontuur..\n"
	.string "En 'k zeg olle doagn etzelfste.$"

MauvilleCity_Text_CitySign:
	.string "Knokke\n"
	.string "“Mmmmm...Sint-Jacobsschelpn!”$"

MauvilleCity_Text_GymSign:
	.string "Knokke Pokémon Gym\n"
	.string "Leidr: Wattson\l"
	.string "“Sloat de vonk ovr bij u?”$"

MauvilleCity_Text_BikeShopSign:
	.string "“Ik moak vélos alsof ze\n"
	.string "voor mezelf zijn!”\l"
	.string "Dovie vélo's$"

MauvilleCity_Text_GameCornerSign:
	.string "“Rien ne va plus!”\n"
	.string "Casino Knokke$"

MauvilleCity_Text_ExplainTV:
	.string "Ze zin bie oes den TV kom'n installeren.\p"
	.string "Nen nieuwen 'die-hie-korder'.\n"
	.string "En ton nog twji bakskes.\p"
	.string "Dus gebt jin bakske vo den TV,\n"
	.string "en ton nog jin vo den digicordr.\p"
	.string "En ton moeje nog deur ol die\n"
	.string "vurte menu's tsjolln.\p"
	.string "Woar e den tid,.\p"
	.string "jin bakske, aan en ut, TV marcheer direc'!\n"
	.string "'k Peize dak wok ne koablknippr word...$"

MauvilleCity_Text_BeenCheckingOutTV:
	.string "Kiektje gie sommigste kjern na TVs?\p"
	.string "Als min kind e vtm-kiekr wordt,\p"
	.string "Ik onterf ze. BUTN!$"
