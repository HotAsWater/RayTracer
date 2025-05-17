##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## used to compile RayTracer
##

NAME		=	raytracer

CPPFLAGS 	= 	-std=c++20 -Wall -Wno-return-type-c-linkage -Wno-unused-command-line-argument -Wextra

SFMLFLAGS	=	-lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

BREWFLAGS	=	-I/opt/homebrew/include -L/opt/homebrew/lib

BREWSFML	=	-I/opt/homebrew/opt/sfml@2/include -L/opt/homebrew/opt/sfml@2/lib

LIBCONFIG	=	-lconfig++

PICFLAGS    = -fPIC

PRIMITIVES	=	./src/primitives/
VISION		=	./src/vision/
MATH		=	./src/math/
MATERIAL	=	./src/material/
RAYTRACER	=	./src/rays/
LIGHTS		=	./src/lights/
UTILS		=	./src/utils/
ERROR		=	./src/error/
SCENE		=	./src/scene/

SRC 		= 	$(PRIMITIVES)FactoryPrimitives.cpp \
				$(VISION)Camera.cpp \
				$(MATH)Point3D.cpp \
				$(MATH)Rectangle3D.cpp \
				$(MATH)Vector3D.cpp \
				$(MATH)Matrices.cpp \
				$(MATH)AABB.cpp \
				$(MATERIAL)Material.cpp \
				$(MATERIAL)Color.cpp \
				$(RAYTRACER)Ray.cpp \
				$(RAYTRACER)HitRecord.cpp \
				$(LIGHTS)FactoryLights.cpp \
				$(ERROR)Error.cpp \
				$(UTILS)Utils.cpp \
				$(UTILS)DynamicPlugins.cpp \
				$(SCENE)Scene.cpp \
				$(SCENE)BVHPrimitivesBuilder.cpp \
				./src/main.cpp \
				./src/SFMLWindow.cpp \
				./src/WindowAtt.cpp \
				./src/Simulation.cpp

SPHERE_SRC	=	$(PRIMITIVES)Sphere.cpp
SPHERE_OBJ	=	$(SPHERE_SRC:.cpp=.o)
PLANE_SRC	=	$(PRIMITIVES)Plane.cpp
PLANE_OBJ	=	$(PLANE_SRC:.cpp=.o)
DISK_SRC	=	$(PRIMITIVES)Disk.cpp
DISK_OBJ	=	$(DISK_SRC:.cpp=.o)
CYLINDER_SRC	=	$(PRIMITIVES)Cylinder.cpp
CYLINDER_OBJ	=	$(CYLINDER_SRC:.cpp=.o)
CONE_SRC	=	$(PRIMITIVES)Cone.cpp
CONE_OBJ	=	$(CONE_SRC:.cpp=.o)
APRIM_SRC	=	$(PRIMITIVES)APrimitives.cpp
APRIM_OBJ	=	$(APRIM_SRC:.cpp=.o)

POINT_SRC	=	$(LIGHTS)PointLight.cpp
POINT_OBJ	=	$(POINT_SRC:.cpp=.o)
AMBIANT_SRC	=	$(LIGHTS)AmbiantLight.cpp
AMBIANT_OBJ	=	$(AMBIANT_SRC:.cpp=.o)
DIRECTIONAL_SRC	=	$(LIGHTS)DirectionalLight.cpp
DIRECTIONAL_OBJ	=	$(DIRECTIONAL_SRC:.cpp=.o)
ALIGHT_SRC	=	$(LIGHTS)ALights.cpp
ALIGHT_OBJ	=	$(ALIGHT_SRC:.cpp=.o)

OBJ			=	$(SRC:.cpp=.o)

PLUGIN_CYLINDER	=	./plugins/cylinder_lib.so
PLUGIN_PLANE	=	./plugins/plane_lib.so
PLUGIN_SPHERE	=	./plugins/sphere_lib.so
PLUGIN_DISK		=	./plugins/disk_lib.so
PLUGIN_CONE		=	./plugins/cone_lib.so

PLUGIN_POINT	=	./plugins/point_lib.so
PLUGIN_AMBIANT	=	./plugins/ambiant_lib.so
PLUGIN_DIRECTIONAL	=	./plugins/directional_lib.so

PLUGINS = \
	$(PLUGIN_CYLINDER) \
	$(PLUGIN_PLANE) \
	$(PLUGIN_SPHERE) \
	$(PLUGIN_DISK) \
	$(PLUGIN_CONE) \
	$(PLUGIN_POINT) \
	$(PLUGIN_AMBIANT) \
	$(PLUGIN_DIRECTIONAL)

all: core primitives_lib lights_lib

core: $(NAME)

$(NAME): $(SRC)
	g++ $(SRC) -o $(NAME) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG) $(BREWSFML) $(SFMLFLAGS)

clean:
	rm -f $(OBJ)
	rm -f $(NAME)

clean_plugins:
	rm -f $(PLUGINS)
	rm -f $(SPHERE_OBJ) $(PLANE_OBJ) $(DISK_OBJ) $(CYLINDER_OBJ) $(CONE_OBJ) $(APRIM_OBJ)
	rm -f $(POINT_OBJ) $(AMBIANT_OBJ) $(DIRECTIONAL_OBJ) $(ALIGHT_OBJ)

fclean:	clean clean_plugins

re:	fclean all

$(SPHERE_OBJ) $(PLANE_OBJ) $(DISK_OBJ) $(CYLINDER_OBJ) $(CONE_OBJ) $(APRIM_OBJ): %.o: %.cpp
	g++ -c $< -o $@ $(PICFLAGS) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG)

$(POINT_OBJ) $(AMBIANT_OBJ) $(DIRECTIONAL_OBJ) $(ALIGHT_OBJ): %.o: %.cpp
	g++ -c $< -o $@ $(PICFLAGS) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG)

primitives_lib: $(SPHERE_OBJ) $(PLANE_OBJ) $(DISK_OBJ) $(CYLINDER_OBJ) $(CONE_OBJ) $(APRIM_OBJ)
	g++ -shared -o $(PLUGIN_CYLINDER) $(SRC) $(DISK_OBJ) $(CYLINDER_SRC) $(APRIM_OBJ) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG) $(BREWSFML) $(SFMLFLAGS) $(PICFLAGS)
	g++ -shared -o $(PLUGIN_CONE) $(SRC) $(DISK_OBJ) $(CONE_SRC) $(APRIM_OBJ) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG) $(BREWSFML) $(SFMLFLAGS) $(PICFLAGS)
	g++ -shared -o $(PLUGIN_DISK) $(SRC) $(DISK_SRC) $(APRIM_OBJ) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG) $(BREWSFML) $(SFMLFLAGS) $(PICFLAGS)
	g++ -shared -o $(PLUGIN_SPHERE) $(SRC) $(SPHERE_SRC) $(APRIM_OBJ) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG) $(BREWSFML) $(SFMLFLAGS) $(PICFLAGS)
	g++ -shared -o $(PLUGIN_PLANE) $(SRC) $(PLANE_SRC) $(APRIM_OBJ) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG) $(BREWSFML) $(SFMLFLAGS) $(PICFLAGS)

lights_lib: $(POINT_OBJ) $(AMBIANT_OBJ) $(DIRECTIONAL_OBJ) $(ALIGHT_OBJ)
	g++ -shared -o $(PLUGIN_POINT) $(SRC) $(POINT_OBJ) $(ALIGHT_OBJ) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG) $(BREWSFML) $(SFMLFLAGS) $(PICFLAGS)
	g++ -shared -o $(PLUGIN_AMBIANT) $(SRC) $(AMBIANT_OBJ) $(ALIGHT_OBJ) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG) $(BREWSFML) $(SFMLFLAGS) $(PICFLAGS)
	g++ -shared -o $(PLUGIN_DIRECTIONAL) $(SRC) $(DIRECTIONAL_OBJ) $(ALIGHT_OBJ) $(CPPFLAGS) $(BREWFLAGS) $(LIBCONFIG) $(BREWSFML) $(SFMLFLAGS) $(PICFLAGS)
