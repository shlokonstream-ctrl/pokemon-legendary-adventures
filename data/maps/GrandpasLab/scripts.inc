@ The lab beside Grandpa's house, where his old lab workers still work.
@ Uses Professor Birch's lab layout as a stand-in. Dialogue lines are
@ placeholders until Shlok provides them.

GrandpasLab_MapScripts::
	.byte 0

GrandpasLab_EventScript_Worker1::
	msgbox GrandpasLab_Text_Worker1, MSGBOX_NPC
	end

GrandpasLab_EventScript_Worker2::
	msgbox GrandpasLab_Text_Worker2, MSGBOX_NPC
	end

GrandpasLab_EventScript_Worker3::
	msgbox GrandpasLab_Text_Worker3, MSGBOX_NPC
	end

GrandpasLab_Text_Worker1:
	.string "LAB WORKER: (LINE)\n"
	.string "Placeholder: I worked for your Grandpa.$"

GrandpasLab_Text_Worker2:
	.string "LAB WORKER: (LINE)\n"
	.string "Placeholder.$"

GrandpasLab_Text_Worker3:
	.string "LAB WORKER: (LINE)\n"
	.string "Placeholder.$"
