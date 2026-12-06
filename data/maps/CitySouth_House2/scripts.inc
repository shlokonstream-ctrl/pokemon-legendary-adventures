@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CitySouth_House2_MapScripts::
	.byte 0

CitySouth_House2_EventScript_Npc01::
	msgbox CitySouth_House2_Text_Npc01, MSGBOX_NPC
	end

CitySouth_House2_EventScript_Npc02::
	msgbox CitySouth_House2_Text_Npc02, MSGBOX_NPC
	end

CitySouth_House2_Text_Npc01:
	.string "We moved here a few years ago. We\nlove it.$"

CitySouth_House2_Text_Npc02:
	.string "I'm busy cleaning today. Lots to\ndo!$"
