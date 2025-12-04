EXE			= $(addprefix $(PREFIX)/, solver)
CC			= clang++

SRCS		= $(wildcard $(SRCDIR)/*.cpp)
OBJS		= $(patsubst $(SRCDIR)/%.cpp,$(PREFIX)/%.o,$(SRCS))

PREFIX	= bin
SRCDIR	= .

DEBUG		= -g
WARN		= -Wall -Wextra
CFLAGS	= -I. $(DEBUG) $(WARN) -O2 -std=c++20
LIBS		= -lm

.PHONY: clean default


default: $(EXE)
	$(EXE)

$(PREFIX):
	mkdir -p $(PREFIX)

$(PREFIX)/%.o: 	$(SRCDIR)/%.cpp | $(PREFIX)
	$(CC) $(CFLAGS) -c -o $@ $<

$(PREFIX)/%.o: 	$(SRCDIR)/%.cpp $(SRCDIR)/%.hpp | $(PREFIX)
	$(CC) $(CFLAGS) -c -o $@ $<

$(EXE):	$(OBJS) $(PREFIX)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIBS)


clean:
	rm -rf $(PREFIX)
