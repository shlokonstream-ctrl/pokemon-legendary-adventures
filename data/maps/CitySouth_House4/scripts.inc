@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CitySouth_House4_MapScripts::
	.byte 0

CitySouth_House4_EventScript_Npc01::
	msgbox CitySouth_House4_Text_Npc01, MSGBOX_NPC
	end

CitySouth_House4_EventScript_Npc02::
	msgbox CitySouth_House4_Text_Npc02, MSGBOX_NPC
	end

CitySouth_House4_Text_Npc01:
	.string "My kids are out playing in the\npark.$"

CitySouth_House4_Text_Npc02:
	.string "Did you knock? Oh well, hello\nanyway!$"
