CC=g++
CXX=g++

CODESRC= memory_latency.cpp
EXESRC= $(CODESRC) measure.cpp
EXEOBJ= memory_latency

INCS=-I.
CFLAGS = -Wall -std=c++11 -O3 $(INCS) -o
CXXFLAGS = -Wall -std=c++11 -O3 $(INCS) -o



all: $(TARGETS)

$(TARGETS): $(EXESRC)
	$(CXX) $(CXXFLAGS) $@ $^

clean:
	$(RM) $(TARGETS)

depend:
	makedepend -- $(CFLAGS) -- $(SRC) $(EXESRC)
