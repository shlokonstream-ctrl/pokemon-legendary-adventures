@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CityWest_House1_MapScripts::
	.byte 0

CityWest_House1_EventScript_Npc01::
	msgbox CityWest_House1_Text_Npc01, MSGBOX_NPC
	end

CityWest_House1_EventScript_Npc02::
	msgbox CityWest_House1_Text_Npc02, MSGBOX_NPC
	end

CityWest_House1_Text_Npc01:
	.string "Welcome to our home! Make yourself\ncomfortable.$"

CityWest_House1_Text_Npc02:
	.string "Oh, a visitor! Please, come in.$"
