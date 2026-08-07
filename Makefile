main: main.cpp
	g++ main.cpp glad.c stb_image.cpp -I./include -o app -lGL -lglfw -ldl -lX11 -lpthread -lXrandr -lXi
