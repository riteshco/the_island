main: main.cpp
	g++ main.cpp glad.c -I./include -o app -lGL -lglfw -ldl -lX11 -lpthread -lXrandr -lXi
