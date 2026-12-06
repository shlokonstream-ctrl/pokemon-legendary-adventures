@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CityEast_House3_MapScripts::
	.byte 0

CityEast_House3_EventScript_Npc01::
	msgbox CityEast_House3_Text_Npc01, MSGBOX_NPC
	end

CityEast_House3_EventScript_Npc02::
	msgbox CityEast_House3_Text_Npc02, MSGBOX_NPC
	end

CityEast_House3_Text_Npc01:
	.string "Welcome to our home! Make yourself\ncomfortable.$"

CityEast_House3_Text_Npc02:
	.string "Oh, a visitor! Please, come in.$"
