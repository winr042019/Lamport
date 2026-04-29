CXX = g++
CXXFLAGS = -pthread -Wall -Wextra

TARGETS = test app

COMMON_OBJS = clock.o my_queue.o

TEST_OBJS = test.o $(COMMON_OBJS)
APP_OBJS  = main.o $(COMMON_OBJS)

all: $(TARGETS)

test: $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

app: $(APP_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

clock.o: clock.cpp clock.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

my_queue.o: my_queue.cpp my_queue.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test.o: test.cpp clock.hpp my_queue.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

main.o: main.cpp clock.hpp my_queue.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(COMMON_OBJS) test.o main.o $(TARGETS)