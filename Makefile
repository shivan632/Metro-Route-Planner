CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -pedantic -Werror -O2
DBGFLAGS = -std=c11 -Wall -Wextra -pedantic -g -O0 -fsanitize=address,undefined

SRC_DIR = src
OBJ_DIR = build
SRCS    = $(wildcard $(SRC_DIR)/*.c)
OBJS    = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

ifeq ($(OS),Windows_NT)
    TARGET = metro_planner.exe
    RM     = cmd /C del /Q
    MKDIR  = if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
    RMDIR  = if exist $(OBJ_DIR) rmdir /S /Q $(OBJ_DIR)
else
    TARGET = metro_planner
    RM     = rm -f
    MKDIR  = mkdir -p $(OBJ_DIR)
    RMDIR  = rm -rf $(OBJ_DIR)
endif

.PHONY: all run debug clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(MKDIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) data/metro_network.txt

debug:
	$(CC) $(DBGFLAGS) -o $(TARGET) $(SRCS)

clean:
	$(RMDIR)
	-$(RM) $(TARGET) 2>nul || true
