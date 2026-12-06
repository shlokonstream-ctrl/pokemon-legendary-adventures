@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CitySouth_House3_MapScripts::
	.byte 0

CitySouth_House3_EventScript_Npc01::
	msgbox CitySouth_House3_Text_Npc01, MSGBOX_NPC
	end

CitySouth_House3_EventScript_Npc02::
	msgbox CitySouth_House3_Text_Npc02, MSGBOX_NPC
	end

CitySouth_House3_Text_Npc01:
	.string "My grandma knits sweaters for our\nPokémon.$"

CitySouth_House3_Text_Npc02:
	.string "You look tired. You should rest at\nthe Pokémon Center.$"
