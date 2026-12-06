@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CityEast_House2_MapScripts::
	.byte 0

CityEast_House2_EventScript_Npc01::
	msgbox CityEast_House2_Text_Npc01, MSGBOX_NPC
	end

CityEast_House2_EventScript_Npc02::
	msgbox CityEast_House2_Text_Npc02, MSGBOX_NPC
	end

CityEast_House2_Text_Npc01:
	.string "My kids are out playing in the\npark.$"

CityEast_House2_Text_Npc02:
	.string "Did you knock? Oh well, hello\nanyway!$"
