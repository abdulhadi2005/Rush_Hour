CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude

SRCS = src/util.cpp src/game.cpp src/helpers.cpp src/MyGame.cpp \
       src/Leaderboard.cpp src/Player.cpp src/Timer.cpp src/Board.cpp \
       src/Car.cpp src/Driver.cpp src/DeliveryDriver.cpp src/TaxiDriver.cpp \
       src/SoundManager.cpp src/win32_glut.cpp

ifeq ($(OS),Windows_NT)
    TARGET = rush_hour.exe
    LIBS = -lopengl32 -lglu32 -lgdi32 -lwinmm
    RM = del /Q
else
    TARGET = rush_hour
    LIBS = -lglut -lGLU -lGL -lX11 -pthread
    RM = rm -f
endif

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS) $(LIBS)

clean:
	$(RM) $(TARGET)
