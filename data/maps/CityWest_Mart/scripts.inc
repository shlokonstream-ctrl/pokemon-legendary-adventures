@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CityWest_Mart_MapScripts::
	.byte 0

CityWest_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CityWest_Mart_EventScript_Clerk_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
CityWest_Mart_EventScript_Clerk_Items:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	pokemartlistend

CityWest_Mart_EventScript_Npc01::
	msgbox CityWest_Mart_Text_Npc01, MSGBOX_NPC
	end

CityWest_Mart_EventScript_Npc02::
	msgbox CityWest_Mart_Text_Npc02, MSGBOX_NPC
	end

CityWest_Mart_EventScript_Npc03::
	msgbox CityWest_Mart_Text_Npc03, MSGBOX_NPC
	end

CityWest_Mart_Text_Npc01:
	.string "Stock up before you go on a long\ntrip!$"

CityWest_Mart_Text_Npc02:
	.string "Potions are cheap, but they work\ngreat.$"

CityWest_Mart_Text_Npc03:
	.string "I always carry a few Poké Balls\njust in case.$"
