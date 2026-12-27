CC       = clang
CFLAGS   = -std=c99 -Wall -Wextra -O2
CPPFLAGS = -MMD -MP
LDFLAGS  =

TARGET = TempAnaltic.exe


SRCS = TempAnaltic.c temp_functions.c

OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

-include $(DEPS)             

run: $(TARGET)
	./$(TARGET)

clean:
	-cmd /c "del /Q $(OBJS) $(DEPS) $(TARGET)"

.PHONY: all clean run