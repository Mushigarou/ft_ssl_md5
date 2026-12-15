NAME = ft_ssl

CC = cc
CFLAGS = -Wall -Wextra -Werror
DEBUG_FLAGS = -g
SRC_DIR = src
SRC_FILES = $(shell find ${SRC_DIR} -type f -name '*.c')
OBJ_DIR = obj
OBJ_FILES = $(patsubst ${SRC_DIR}/%, $(OBJ_DIR)/%, $(SRC_FILES:.c=.o))
DEPS_FILES = $(patsubst ${SRC_DIR}/%, $(OBJ_DIR)/%, $(SRC_FILES:.c=.d))
DEPFLAGS := -MMD -MP
LIBFT_DIR = BedrockLibc
LIBFT_A = BedrockLibc/libft.a
INCLUDE = -I${SRC_DIR}/utils/include -I${SRC_DIR}/lib/include -I ${LIBFT_DIR}/inc
RM = rm -rf
CMD ?= ls -la

HRED = "\e[1;91m"
HWHT = "\e[1;97m"
NC ='\033[0m'

MAKE_FLAGS= --no-print-directory -C

export UID := $(shell id -u)
export GID := $(shell id -g)

all: ${NAME}

${NAME}: ${LIBFT_A} ${OBJ_FILES}
	@${CC} ${CFLAGS} ${DEBUG_FLAGS} ${OBJ_FILES} ${LIBFT_A} -o $@ 

${LIBFT_A}: FORCE
	@${MAKE} ${MAKE_FLAGS} BedrockLibc

FORCE:

${OBJ_DIR}/%.o: ${SRC_DIR}/%.c
	@mkdir -p ${dir $@}
	@ printf $(HRED)"[+]"$(HWHT)" COMPILING"$(HRED)" ⤐  "$(HWHT)"%s\n"$(NC) $(notdir $<)
	@${CC} ${CFLAGS} ${DEBUG_FLAGS} ${INCLUDE} ${DEPFLAGS}  -c $<  -o $@ 

clean :
	@ ${MAKE} clean ${MAKE_FLAGS} BedrockLibc
	@ $(RM) $(OBJ_DIR)

fclean : clean
	@ ${MAKE} fclean ${MAKE_FLAGS} BedrockLibc
	@ $(RM) $(NAME)

re : fclean all

vs-intell: fclean
	@bear -- ${MAKE}

-include ${DEPS_FILES}

.PHONY: all clean fclean re vs-intell


# ---- lab (Docker) -----------------------------------------------------------
# up    : build the image if needed and start the container
# down  : stop and remove the container
# sh    : open a shell inside the container
# run   : run one command inside, e.g.  make run CMD="ls -la"

up:
	docker compose up -d --build

down:
	docker compose down

sh:
	docker compose exec lab bash

run:
	docker compose exec lab sh -c '$(CMD)'

.PHONY: up down sh run
