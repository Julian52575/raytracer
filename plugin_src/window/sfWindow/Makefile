##
## EPITECH PROJECT, 2024
## raytracer
## File description:
## builds window plugin
##

NAME	=	sfWindow.so
SRC		=	sfWindow.cpp \
			../../APlugin.cpp
LIB		=	sfml-graphics	\
			sfml-window		\
			sfml-system
LDLIBS      	:= $(addprefix -l, $(LIBS))

all:
	gcc -shared -fPIC -o $(NAME) $(SRC) $(LDLIBS)

.Phony:	all