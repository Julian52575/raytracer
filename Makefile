name 				= 	raytracer
CXXFLAGS			=	-std=c++20 -Wall -Wextra -O3 -g -pthread

rwildcard		=	$(foreach d, $(wildcard $(1:=/*)), $(call rwildcard, $d, $2) $(filter $(subst *, %, $2), $d))

SRC				=	$(call rwildcard, src, *.cpp)

OBJ				=	$(SRC:.cpp=.o)

LIBS 			=	sfml-graphics	\
					sfml-window		\
					sfml-system		\
					m				\
					config++
LDLIBS      	:= $(addprefix -l, $(LIBS))

#
all:	build_plugin $(name)

$(name): $(OBJ)
	g++ $(CXXFLAGS) -o $(name) $(OBJ) $(LDLIBS)

clean:
	rm -f $(OBJ) || true

fclean: clean
	rm -f $(name) || true
	rm -f plugin/*.so || true

re:	fclean all

tests_run:
	./tests/tests_run.sh

build_plugin:
	make -C plugin_src


.PHONY: $(name) all clean fclean re build_plugin