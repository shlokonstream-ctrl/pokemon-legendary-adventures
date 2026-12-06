@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CitySouth_House5_MapScripts::
	.byte 0

CitySouth_House5_EventScript_Npc01::
	msgbox CitySouth_House5_Text_Npc01, MSGBOX_NPC
	end

CitySouth_House5_EventScript_Npc02::
	msgbox CitySouth_House5_Text_Npc02, MSGBOX_NPC
	end

CitySouth_House5_Text_Npc01:
	.string "Welcome to our home! Make yourself\ncomfortable.$"

CitySouth_House5_Text_Npc02:
	.string "Oh, a visitor! Please, come in.$"
