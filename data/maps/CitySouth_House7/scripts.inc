@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CitySouth_House7_MapScripts::
	.byte 0

CitySouth_House7_EventScript_Npc01::
	msgbox CitySouth_House7_Text_Npc01, MSGBOX_NPC
	end

CitySouth_House7_EventScript_Npc02::
	msgbox CitySouth_House7_Text_Npc02, MSGBOX_NPC
	end

CitySouth_House7_Text_Npc01:
	.string "Living in a big city is fun, but\nhome is the best.$"

CitySouth_House7_Text_Npc02:
	.string "Please don't mind the mess.$"
