MauvilleCity_BikeShop_MapScripts::
	.byte 0

MauvilleCity_BikeShop_EventScript_Rydel::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_BIKE, MauvilleCity_BikeShop_EventScript_AskSwitchBikes
	goto_if_set FLAG_DECLINED_BIKE, MauvilleCity_BikeShop_EventScript_SkipGreeting
	msgbox MauvilleCity_BikeShop_Text_RydelGreeting, MSGBOX_DEFAULT
	msgbox MauvilleCity_BikeShop_Text_DidYouComeFromFarAway, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_YesFar
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_NotFar
	end

MauvilleCity_BikeShop_EventScript_SkipGreeting::
	msgbox MauvilleCity_BikeShop_Text_DidYouComeFromFarAway, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_YesFar
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_NotFar
	end

MauvilleCity_BikeShop_EventScript_ChooseBike::
	msgbox MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_GetAcroBike
	goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_GetMachBike
	@waitmessage
	@multichoice 21, 8, MULTI_BIKE, TRUE
	@switch VAR_RESULT
	@case 0, MauvilleCity_BikeShop_EventScript_GetMachBike
	@case 1, MauvilleCity_BikeShop_EventScript_GetMachBike
	end

MauvilleCity_BikeShop_EventScript_NotFar::
	setflag FLAG_DECLINED_BIKE
	msgbox MauvilleCity_BikeShop_Text_GuessYouDontNeedBike, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_YesFar::
	goto MauvilleCity_BikeShop_EventScript_ChooseBike
	end

MauvilleCity_BikeShop_EventScript_GetMachBike::
	msgbox MauvilleCity_BikeShop_Text_GuessYouDontNeedBike2, MSGBOX_DEFAULT
	@giveitem ITEM_MACH_BIKE
	@goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	release
	end

MauvilleCity_BikeShop_EventScript_GetAcroBike::
	msgbox MauvilleCity_BikeShop_Text_ChoseAcroBike, MSGBOX_DEFAULT
	giveitem ITEM_MACH_BIKE
	setflag FLAG_RECEIVED_BIKE
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_ComeBackToSwitchBikes, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_AskSwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_WantToSwitchBikes, MSGBOX_NPC
	@goto_if_eq VAR_RESULT, YES, MauvilleCity_BikeShop_EventScript_SwitchBikes
	@goto_if_eq VAR_RESULT, NO, MauvilleCity_BikeShop_EventScript_KeepBike
	end

@ If the player does not have a bike on them Rydel assumes its stored in the PC
MauvilleCity_BikeShop_EventScript_SwitchBikes::
	msgbox MauvilleCity_BikeShop_Text_IllSwitchBikes, MSGBOX_DEFAULT
	checkitem ITEM_ACRO_BIKE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_BikeShop_EventScript_SwitchAcroForMach
	checkitem ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_BikeShop_EventScript_SwitchMachForAcro
	msgbox MauvilleCity_BikeShop_Text_OhYourBikeIsInPC, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_KeepBike::
	msgbox MauvilleCity_BikeShop_Text_HappyYouLikeIt, MSGBOX_DEFAULT
	release
	end

MauvilleCity_BikeShop_EventScript_SwitchAcroForMach::
	incrementgamestat GAME_STAT_TRADED_BIKES
	msgbox MauvilleCity_BikeShop_Text_ExchangedAcroForMach, MSGBOX_DEFAULT
	removeitem ITEM_ACRO_BIKE
	giveitem ITEM_MACH_BIKE
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_SwitchMachForAcro::
	incrementgamestat GAME_STAT_TRADED_BIKES
	msgbox MauvilleCity_BikeShop_Text_ExchangedMachForAcro, MSGBOX_DEFAULT
	removeitem ITEM_MACH_BIKE
	giveitem ITEM_ACRO_BIKE
	goto MauvilleCity_BikeShop_EventScript_ComeBackToSwitchBikes
	end

MauvilleCity_BikeShop_EventScript_Assistant::
	msgbox MauvilleCity_BikeShop_Text_HandbooksAreInBack, MSGBOX_NPC
	end

MauvilleCity_BikeShop_EventScript_MachBikeHandbook::
	message MauvilleCity_BikeShop_Text_MachHandbookWhichPage
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage::
	multichoice 0, 0, MULTI_MACH_BIKE_INFO, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_HowToRide
	case 1, MauvilleCity_BikeShop_EventScript_HowToTurn
	case 2, MauvilleCity_BikeShop_EventScript_SandySlopes
	case 3, MauvilleCity_BikeShop_EventScript_ExitMachHandbook
	case MULTI_B_PRESSED, MauvilleCity_BikeShop_EventScript_ExitMachHandbook
	end

MauvilleCity_BikeShop_EventScript_HowToRide::
	message MauvilleCity_BikeShop_Text_HowToRideMachBike
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_HowToTurn::
	message MauvilleCity_BikeShop_Text_HowToTurnMachBike
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_SandySlopes::
	message MauvilleCity_BikeShop_Text_SandySlopes
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseMachHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ExitMachHandbook::
	release
	end

MauvilleCity_BikeShop_EventScript_AcroBikeHandbook::
	message MauvilleCity_BikeShop_Text_AcroHandbookWhichPage
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage::
	multichoice 0, 0, MULTI_ACRO_BIKE_INFO, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_BikeShop_EventScript_Wheelies
	case 1, MauvilleCity_BikeShop_EventScript_BunnyHops
	case 2, MauvilleCity_BikeShop_EventScript_Jumps
	case 3, MauvilleCity_BikeShop_EventScript_ExitAcroHandbook
	case MULTI_B_PRESSED, MauvilleCity_BikeShop_EventScript_ExitAcroHandbook
	end

MauvilleCity_BikeShop_EventScript_Wheelies::
	message MauvilleCity_BikeShop_Text_Wheelies
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_BunnyHops::
	message MauvilleCity_BikeShop_Text_BunnyHops
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_Jumps::
	message MauvilleCity_BikeShop_Text_Jumps
	waitmessage
	goto MauvilleCity_BikeShop_EventScript_ChooseAcroHandbookPage
	end

MauvilleCity_BikeShop_EventScript_ExitAcroHandbook::
	release
	end

MauvilleCity_BikeShop_Text_RydelGreeting:
	.string "Awel, awel, awel?\n"
	.string "Bent u op zoek naar een vélo op maat?\p"
	.string "Ge moogt mie Dovie noemen.\n"
	.string "Ik ben den eigenoar.$"

MauvilleCity_BikeShop_Text_DidYouComeFromFarAway:
	.string "Dovie: Je lwopschoen'n…\n"
	.string "Godvert, hjil in de moze.\p"
	.string "Komdje van verre mischien?$"

MauvilleCity_BikeShop_Text_GuessYouDontNeedBike:
	.string "Dovie: Moh.\p"
	.string "Ton eje ginne vélo\n"
	.string "nodig algelik.$"

MauvilleCity_BikeShop_Text_GuessYouDontNeedBike2:
	.string "Dovie: Moh, allee dan.\p"
	.string "Gie mot et weten é.$"

MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne:
	.string "Dovie: Hm, hm… … … … …\p"
	.string "WA?\n"
	.string "Hjil ut Oarlbeke??!!\p"
	.string "DJEEEEEEEEEEEEZUS!\n"
	.string "Wukn odyssee eje gie al achtr de rug!\p"
	.string "Moestje ne vélo èn g'had,\n"
	.string "zoudje ier zovjil sneller geroakt zin,\l"
	.string "peisdje nie?\p"
	.string "Allez, kakedee, 't is hwôed!!\n"
	.string "Ge moogt jin 'ebben van de zoak!\p"
	.string "Ah 't is juste!\p"
	.string "Der zin twji swôrtn.\n"
	.string "Nin, gin elektrisch!\p"
	.string "Gebt Mach Vélos en Acro Vélos.\n"
	.string "Jin vo sjette te geevn, 'n andern\l"
	.string "vo bunny hops mee te doen.\p"
	.string "Welkjin wildje?$"

MauvilleCity_BikeShop_Text_ChoseMachBike:
	.string "{PLAYER} koosdehe de Mach Vélo.$"

MauvilleCity_BikeShop_Text_ChoseAcroBike:
	.string "{PLAYER} krigt ne vélo. Juij!$"

MauvilleCity_BikeShop_Text_ComeBackToSwitchBikes:
	.string "Dovie: Allez 't beste ééé!\p"
	.string "Sta mie toe om de vierde muur na de\n"
	.string "klwôtn t'elpn. Drukt ip R!$"

MauvilleCity_BikeShop_Text_WantToSwitchBikes:
	.string "Dovie: En?\n"
	.string "Content van de vélo?$"

MauvilleCity_BikeShop_Text_IllSwitchBikes:
	.string "Dovie: Okie, dokie! Gin problim.\n"
	.string "Moeje n'en andern èn?\l"
	.string "En moej wok e koekske én, dikkn!\p"
	.string "Bitje kom'n zoagn over ne gratisn vélo...$"

MauvilleCity_BikeShop_Text_ExchangedMachForAcro:
	.string "{PLAYER} wisseldehe van type vélo. Juij!$"

MauvilleCity_BikeShop_Text_ExchangedAcroForMach:
	.string "{PLAYER} wisseldehe zin type vélo. Yippee.$"

MauvilleCity_BikeShop_Text_HappyYouLikeIt:
	.string "Dovie: Allez 't beste éé!\n"
	.string "Moak ma e bitje reclam voor me vélos!$"

MauvilleCity_BikeShop_Text_OhYourBikeIsInPC:
	.string "WA?\n"
	.string "Jenne vélo es...gedownload?\p"
	.string "Op uwen PC?\p"
	.string "Moakt een ander u dwoaze bloaskes wijs é!\n"
	.string "Hrapjas!!!$"

MauvilleCity_BikeShop_Text_HandbooksAreInBack:
	.string "Ge moe ne ke goe peizn, oe debiel\n"
	.string "da een handleiding es vo te ljirn fietsn.\p"
	.string "Aje da wil ljirn, dan moejet doen.\n"
	.string "In 't echt.\l"
	.string "'t Es toch woar?$"

MauvilleCity_BikeShop_Text_MachHandbookWhichPage:
	.string "'De ULTIEME Self-Help Gids\n"
	.string "Voor Fietsers met de 'Mach'.\p"
	.string "Welkne pagina moeje èn?$"

MauvilleCity_BikeShop_Text_HowToRideMachBike:
	.string "Tert me je voetn, duh.$"

MauvilleCity_BikeShop_Text_HowToTurnMachBike:
	.string "Vertroagt en pakt uwen bocht.$"

MauvilleCity_BikeShop_Text_SandySlopes:
	.string "Aje ip een duin moe klimmn,\n"
	.string "da ga stiffwel me ne Mach Vélo.$"

MauvilleCity_BikeShop_Text_AcroHandbookWhichPage:
	.string "'De ULTIEME Self-Help Gids\n"
	.string "Voor Fietsers met den 'Acro'.\p"
	.string "Welkne pagina moeje èn?$"

MauvilleCity_BikeShop_Text_Wheelies:
	.string "B vo wheelie. Wieeeeeeee.\p"
	.string "Nog e pagina?$"

MauvilleCity_BikeShop_Text_BunnyHops:
	.string "Bluft B drukkn vo bunny hop!$"

MauvilleCity_BikeShop_Text_Jumps:
	.string "Jumpn is nog beter me hardstyle.\p"
	.string "Nog e pagina?$"

