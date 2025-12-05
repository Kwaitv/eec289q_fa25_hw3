EXE			= $(addprefix $(PREFIX)/, tests)
EXE2		= $(addprefix $(PREFIX)/, tsp_solver)
CC			= clang++

SRCS		= $(wildcard $(SRCDIR)/*.cpp)
OBJS		= $(patsubst $(SRCDIR)/%.cpp,$(PREFIX)/%.o,$(filter-out $(SRCDIR)/tsp_solver.cpp, $(SRCS)))
OBJS2		= $(patsubst $(SRCDIR)/%.cpp,$(PREFIX)/%.o,$(filter-out $(SRCDIR)/tests.cpp, $(SRCS)))

PREFIX	= bin
SRCDIR	= .

DEBUG		= -g
WARN		= -Wall -Wextra
CFLAGS	= -I. $(DEBUG) $(WARN) -O3 -std=c++20
LIBS		= -lm

.PHONY: clean default


default: $(EXE) $(EXE2)
	$(EXE2)

$(PREFIX):
	mkdir -p $(PREFIX)

$(PREFIX)/%.o: 	$(SRCDIR)/%.cpp | $(PREFIX)
	$(CC) $(CFLAGS) -c -o $@ $<

$(PREFIX)/%.o: 	$(SRCDIR)/%.cpp $(SRCDIR)/%.hpp | $(PREFIX)
	$(CC) $(CFLAGS) -c -o $@ $<

$(EXE):	$(OBJS) $(PREFIX)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIBS)

$(EXE2): $(OBJS2) $(PREFIX)
	$(CC) $(CFLAGS) -o $@ $(OBJS2) $(LIBS)

clean:
	rm -rf $(PREFIX)
