NAME		:= plume
CC			:= cc
CFLAGS		:= -Wall -Wextra -Werror -std=c11
CPPFLAGS	:= -Iinclude -MMD -MP
CPPFLAGS	+= -D_XOPEN_SOURCE=700 -D_DEFAULT_SOURCE -D_DARWIN_C_SOURCE
LDFLAGS		:=
OBJ_DIR		:= obj

ifeq ($(MODE),debug)
NAME		:= debug/plume
OBJ_DIR		:= debug/obj
CFLAGS		+= -g3 -fno-omit-frame-pointer -fsanitize=address,undefined
LDFLAGS		+= -fsanitize=address,undefined
endif

SRC_DIR		:= src
SRC			:= $(wildcard $(SRC_DIR)/*.c $(SRC_DIR)/*/*.c)
OBJ			:= $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEP			:= $(OBJ:.o=.d)

TTY			:= $(shell [ -t 2 ] && [ -z "$$NO_COLOR" ] && echo oui)

ifeq ($(TTY),oui)
CITRON		:= \033[38;5;191m
CYAN		:= \033[38;5;117m
GRIS		:= \033[38;5;245m
GRAS		:= \033[1m
FIN			:= \033[0m
endif

ifeq ($(V),1)
Q			:=
annoncer	= :
else
Q			:= @
annoncer	= printf "  $(1)%-3s$(FIN) %s\n" "$(2)" "$(3)"
endif

MAKEFLAGS	+= --no-print-directory

all: $(NAME)

$(NAME): $(OBJ)
	@mkdir -p $(@D)
	@$(call annoncer,$(CITRON),LD,$@)
	$(Q)$(CC) $(LDFLAGS) $(OBJ) -o $@
	@printf "$(CITRON)$(GRAS)%s$(FIN) est prêt\n" "$@"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	@$(call annoncer,$(CYAN),CC,$<)
	$(Q)$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

debug:
	$(Q)$(MAKE) MODE=debug

clean:
	@$(call annoncer,$(GRIS),RM,obj/ debug/)
	$(Q)rm -rf obj debug

fclean: clean
	@$(call annoncer,$(GRIS),RM,plume)
	$(Q)rm -f plume

re: fclean
	$(Q)$(MAKE) all

help:
	@printf "$(GRAS)Cibles de plume$(FIN)\n"
	@printf "  $(CYAN)%-8s$(FIN) %s\n" \
		"all" "compile ./plume (cible par défaut)" \
		"debug" "compile ./debug/plume avec ASan et UBSan" \
		"clean" "supprime les fichiers objets" \
		"fclean" "supprime aussi les binaires" \
		"re" "recompile tout depuis zéro"
	@printf "$(GRAS)Options$(FIN)\n"
	@printf "  $(CYAN)%-8s$(FIN) %s\n" \
		"V=1" "affiche les commandes complètes" \
		"NO_COLOR" "désactive les couleurs (NO_COLOR=1 make)"

.PHONY: all debug clean fclean re help

-include $(DEP)
