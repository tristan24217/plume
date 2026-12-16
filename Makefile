NAME := plume
CC := cc
CFLAGS := -Wall -Wextra -Werror -std=c11
CPPFLAGS := -Iinclude -MMD -MP
CPPFLAGS += -D_XOPEN_SOURCE=700 -D_DEFAULT_SOURCE -D_DARWIN_C_SOURCE
LDFLAGS :=
OBJ_DIR := obj

ifeq ($(MODE),debug)
NAME := debug/plume
OBJ_DIR := debug/obj
CFLAGS += -g3 -fno-omit-frame-pointer -fsanitize=address,undefined
LDFLAGS += -fsanitize=address,undefined
endif

SRC_DIR := src
SRC := $(wildcard $(SRC_DIR)/*.c $(SRC_DIR)/*/*.c)
OBJ := $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
OBJ_LIB := $(filter-out $(OBJ_DIR)/main.o,$(OBJ))

TEST_DIR := tests
TEST_SRC := $(wildcard $(TEST_DIR)/*.c)
TEST_OBJ := $(TEST_SRC:$(TEST_DIR)/%.c=$(OBJ_DIR)/tests/%.o)
TEST_BIN := $(OBJ_DIR)/tests/runner

DEP := $(OBJ:.o=.d) $(TEST_OBJ:.o=.d)

TTY := $(shell [ -t 2 ] && [ -z "$$NO_COLOR" ] && echo oui)

ifeq ($(TTY),oui)
LIME := \033[38;5;191m
CYAN := \033[38;5;117m
GREY := \033[38;5;245m
BOLD := \033[1m
RESET := \033[0m
endif

ifeq ($(V),1)
Q :=
announce = :
else
Q := @
announce = printf "  $(1)%-3s$(RESET) %s\n" "$(2)" "$(3)"
endif

MAKEFLAGS += --no-print-directory

all: $(NAME)

$(NAME): $(OBJ)
	@mkdir -p $(@D)
	@$(call announce,$(LIME),LD,$@)
	$(Q)$(CC) $(LDFLAGS) $(OBJ) -o $@
	@printf "$(LIME)$(BOLD)%s$(RESET) est prêt\n" "$@"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	@$(call announce,$(CYAN),CC,$<)
	$(Q)$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(OBJ_DIR)/tests/%.o: $(TEST_DIR)/%.c
	@mkdir -p $(@D)
	@$(call announce,$(CYAN),CC,$<)
	$(Q)$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(TEST_BIN): $(TEST_OBJ) $(OBJ_LIB)
	@$(call announce,$(LIME),LD,$@)
	$(Q)$(CC) $(LDFLAGS) $(TEST_OBJ) $(OBJ_LIB) -o $@

test: $(NAME) $(TEST_BIN)
	@$(call announce,$(LIME),RUN,$(TEST_BIN))
	$(Q)./$(TEST_BIN)

debug:
	$(Q)$(MAKE) MODE=debug

clean:
	@$(call announce,$(GREY),RM,obj/ debug/)
	$(Q)rm -rf obj debug

fclean: clean
	@$(call announce,$(GREY),RM,plume)
	$(Q)rm -f plume

re: fclean
	$(Q)$(MAKE) all

help:
	@printf "$(BOLD)Cibles de plume$(RESET)\n"
	@printf "  $(CYAN)%-10s$(RESET) %s\n" \
        "all" "compile ./plume (cible par défaut)" \
        "debug" "compile ./debug/plume avec ASan et UBSan" \
        "test" "compile et lance les tests unitaires" \
        "clean" "supprime les fichiers objets" \
        "fclean" "supprime aussi les binaires" \
        "re" "recompile tout depuis zéro"
	@printf "$(BOLD)Options$(RESET)\n"
	@printf "  $(CYAN)%-10s$(RESET) %s\n" \
        "V=1" "affiche les commandes complètes" \
        "MODE=debug" "avec test : lance les tests sous ASan et UBSan" \
        "NO_COLOR" "désactive les couleurs (NO_COLOR=1 make)"

.PHONY: all test debug clean fclean re help

-include $(DEP)
