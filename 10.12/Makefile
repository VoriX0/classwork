CXXFLAGS += -Wall -Wextra -std=c++14

run: paint
	@./paint
SRCS := $(wildcard *.cpp)
OBJS := $(SRCS:.cpp=.o)

paint: $(OBJS)
	$(CXX) $^ -o $@

clean:
	$(RM) paint $(OBJS)

.PHONY: run clean
