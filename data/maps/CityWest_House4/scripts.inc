@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CityWest_House4_MapScripts::
	.byte 0

CityWest_House4_EventScript_Npc01::
	msgbox CityWest_House4_Text_Npc01, MSGBOX_NPC
	end

CityWest_House4_EventScript_Npc02::
	msgbox CityWest_House4_Text_Npc02, MSGBOX_NPC
	end

CityWest_House4_Text_Npc01:
	.string "We moved here a few years ago. We\nlove it.$"

CityWest_House4_Text_Npc02:
	.string "I'm busy cleaning today. Lots to\ndo!$"
