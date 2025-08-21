CFLAGS = -Wall -Wextra -Werror
SOURCES = my_mouse.c source/*.c
TARGET = my_mouse
CC = gcc

$(TARGET) : $(SOURCES)
	$(CC) $(CFLAGS) -o $@ $^
.PHONY:
	fclean

fclean:
	@rm -f $(OBJECTS) $(TARGET)