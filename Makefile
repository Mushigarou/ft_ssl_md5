NAME = ft_ssl

CC = gcc
CFLAGS = -Wall -Werror -Wextra
DEBUG_FLAGS = -g
SRC_DIR = src
SRC_FILES = $(shell find ${SRC_DIR} -type f -name '*.c')
OBJ_DIR = obj
OBJ_FILES = $(patsubst ${SRC_DIR}/%, $(OBJ_DIR)/%, $(SRC_FILES:.c=.o))
DEPS_FILES = $(patsubst ${SRC_DIR}/%, $(OBJ_DIR)/%, $(SRC_FILES:.c=.d))
DEPFLAGS := -MMD -MP
INCLUDE = -I${SRC_DIR}/utils/include -I${SRC_DIR}/lib/include
RM = rm -rf
CMD ?= ls -la

HRED = "\e[1;91m"
HWHT = "\e[1;97m"
NC ='\033[0m'

export UID := $(shell id -u)
export GID := $(shell id -g)

all: ${NAME}

${NAME}: ${OBJ_FILES}
	@${CC} ${CFLAGS} ${DEBUG_FLAGS} $^ -o $@ 

${OBJ_DIR}/%.o: ${SRC_DIR}/%.c
	@mkdir -p ${dir $@}
	@ printf $(HRED)"[+]"$(HWHT)" COMPILING"$(HRED)" ⤐  "$(HWHT)"%s\n"$(NC) $(notdir $<)
	@${CC} ${CFLAGS} ${INCLUDE} ${DEPFLAGS}  -c $< -o $@

clean :
	@ $(RM) $(OBJ_DIR)

fclean : clean
	@ $(RM) $(NAME)

re : fclean all

vs-intell: fclean
	@bear -- make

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
