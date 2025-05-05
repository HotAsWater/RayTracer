##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## used to compile RayTracer
##

NAME		=	raytracer

CPPFLAGS 	= 	-std=c++20 -Wall -Wextra -Werror

SFMLFLAGS	=	-lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

BREWFLAGS	=	-I/opt/homebrew/include -L/opt/homebrew/lib

LIBCONFIG	=	-lconfig++

PRIMITIVES	=	./src/primitives/
VISION		=	./src/vision/
MATH		=	./src/math/
MATERIAL	=	./src/material/
RAYTRACER	=	./src/rays/
LIGHTS		=	./src/lights/
UTILS		=	./src/utils/

SRC 		= 	$(PRIMITIVES)FactoryPrimitives.cpp \
				$(PRIMITIVES)APrimitives.cpp \
				$(PRIMITIVES)Cylinder.cpp \
				$(PRIMITIVES)Disk.cpp \
				$(PRIMITIVES)Sphere.cpp \
				$(PRIMITIVES)Plane.cpp \
				$(VISION)Camera.cpp \
				$(MATH)Point3D.cpp \
				$(MATH)Rectangle3D.cpp \
				$(MATH)Vector3D.cpp \
				$(MATERIAL)Material.cpp \
				$(MATERIAL)Color.cpp \
				$(RAYTRACER)Ray.cpp \
				$(RAYTRACER)HitRecord.cpp \
				$(LIGHTS)FactoryLights.cpp \
				$(LIGHTS)ALights.cpp \
				$(LIGHTS)AmbiantLight.cpp \
				$(LIGHTS)DirectionalLight.cpp \
				$(LIGHTS)PointLight.cpp \
				$(UTILS)Utils.cpp \
				./src/main.cpp \
				./src/Scene.cpp \
				./src/Simulation.cpp

OBJ			=	$(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(SRC)
	g++ $^ -o $@ $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG)
# 	g++ $(SRC) -o $(NAME) $(CPPFLAGS) -I/opt/homebrew/opt/sfml@2/include -L/opt/homebrew/opt/sfml@2/lib $(SFMLFLAGS)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME_CLT) $(NAME_SERV)

re:	fclean all
