TARGET = DMC_REGRESSION_QA
MODULES = dante_combat_fsm dante_gameplay weapon_quick_switch audio_events dante_audio_system enemy_ai marionette_ai devil_trigger sword_combo_fsm dante_jump dante_idle_fidget alastor_vfx gu_textures dante_core_moveset sword_moveset ifrit_moveset combat_targeting ground_contact sword_attachment dante_mesh_skinning dante_character_pipeline
TESTS = sword_combo_fsm combo_strict13 combat_feedback13 interrupt13 ifrit_death13 dante_jump dante_idle_fidget alastor_vfx devil_trigger13 dante_core_moveset sword_moveset ifrit_moveset combat_flow13 combat_targeting ground_contact sword_attachment dante_mesh_skinning
OBJS = main.o $(addsuffix .o,$(MODULES)) $(addprefix qa_,$(addsuffix .o,$(TESTS)))
CFLAGS = -I.. -Os -G0 -Wall -Wextra -std=gnu11 -UNDEBUG
LIBS = -lpspgum -lpspvfpu -lpspgu -lpspge -lpspaudio -lm
BUILD_PRX = 1
PSP_LARGE_MEMORY = 0
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = DMC regression QA
PSPSDK := $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
$(addsuffix .o,$(MODULES)): %.o: ../%.c
	$(CC) $(CFLAGS) -c $< -o $@
$(addprefix qa_,$(addsuffix .o,$(TESTS))): qa_%.o: ../tests/test_%.c
	$(CC) $(CFLAGS) -Dmain=qa_$* -c $< -o $@
