##
## EPITECH PROJECT, 2024
## raytracer
## File description:
## builds all windows plugin
##

FOLDERS	=	sfWindow

all:
	$(foreach current,$(FOLDERS), make -C $(current) && mv $(current)/$(current).so .. ;)

.Phony:	all