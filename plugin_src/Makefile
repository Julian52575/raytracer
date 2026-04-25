##
## EPITECH PROJECT, 2024
## raytracer
## File description:
## Makefile
##

PLUGIN_LIST = window

all:
	$(foreach current,$(PLUGIN_LIST), make -C $(current) && mv ./*.so ../plugin/ ;)

.Phony : all clean