# ---- lab (Docker) -----------------------------------------------------------
# up    : build the image if needed and start the container
# down  : stop and remove the container
# sh    : open a shell inside the container
# run   : run one command inside, e.g.  make run CMD="ls -la"

export UID := $(shell id -u)
export GID := $(shell id -g)

CMD ?= ls -la

up:
	docker compose up -d --build

down:
	docker compose down

sh:
	docker compose exec lab bash

run:
	docker compose exec lab sh -c '$(CMD)'

.PHONY: up down sh run
