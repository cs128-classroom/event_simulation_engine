CXX=clang++
INCLUDES=-Iincludes/ -Itests/
CXXFLAGS=-std=c++20 -O0 -gdwarf-4 -Wall -Wextra -Werror -pedantic \
	-fsanitize=address,undefined,implicit-conversion,local-bounds \
	-fno-omit-frame-pointer -fno-optimize-sibling-calls \
	-fsanitize-address-use-after-return=always \
	-Wno-error=unused-parameter \
	$(INCLUDES)

HEADERS=$(wildcard includes/*.hpp)
SUPPORT_SRC=src/game_state.cc \
	src/damage_event.cc \
	src/heal_event.cc \
	src/move_event.cc \
	src/spawn_event.cc \
	src/status_effect_event.cc
STUDENT_SRC=src/event_queue.cc

.DEFAULT_GOAL := exec

exec: bin/exec
tests: bin/tests

bin/exec: src/driver.cc $(STUDENT_SRC) $(SUPPORT_SRC) $(HEADERS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) src/driver.cc $(STUDENT_SRC) $(SUPPORT_SRC) -o $@

bin/tests: tests/tests.cc tests/catch.hpp $(STUDENT_SRC) $(SUPPORT_SRC) $(HEADERS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) tests/tests.cc $(STUDENT_SRC) $(SUPPORT_SRC) -o $@

.PHONY: clean exec tests

clean:
	rm -fr bin/* obj/*
