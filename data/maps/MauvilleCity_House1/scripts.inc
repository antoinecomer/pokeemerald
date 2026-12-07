MauvilleCity_House1_MapScripts::
	.byte 0

MauvilleCity_House1_EventScript_RockSmashDude::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_ROCK_SMASH, MauvilleCity_House1_EventScript_ReceivedRockSmash
	msgbox MauvilleCity_House1_Text_ImRockSmashDudeTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_HM_ROCK_SMASH
	setflag FLAG_RECEIVED_HM_ROCK_SMASH
	setflag FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY
	msgbox MauvilleCity_House1_Text_ExplainRockSmash, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House1_EventScript_ReceivedRockSmash::
	msgbox MauvilleCity_House1_Text_MonCanFlyOutOfSmashedRock, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House1_Text_ImRockSmashDudeTakeThis:
	.string "Woehoew!\p"
	.string "Ik 'ooren de menschn zeggn da ze mie\n"
	.string "Menjir Rock Smash noemn. Gênant!\p"
	.string "Ik peize dakkik mjir respect verdien,\n"
	.string "en ik wil VOORAL nie hassocieerd wor'n me\l"
	.string "dien 'alvegaren van Kotrik!!!\p"
	.string "Woehoew!\p"
	.string "....\n"
	.string "(klapt in z'n 'andn)\p"
	.string "Hwôed!!\n"
	.string "Iere, ne Haa Em! Vangt!$"

MauvilleCity_House1_Text_ExplainRockSmash:
	.string "'t Es de Haa Em vo Rock Smash.\p"
	.string "Eindelik een oplossinge veur al dien\n"
	.string "dien BROL op de boan…\p"
	.string "Die 'ollanders in Kanto lachn al henoeh\n"
	.string "me ons wegdek!\p"
	.string "Dus bie deze! Smasht et na de wuppe!\n"
	.string "Woehoew!$"

MauvilleCity_House1_Text_MonCanFlyOutOfSmashedRock:
	.string "'k Woarn ip boane, ik smash ne stjin,\n"
	.string "en ton é!! OMMETEKÉ!.\p"
	.string "N'en Geodude! Kzweeeirem!$"

