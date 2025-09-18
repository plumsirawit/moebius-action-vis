TARGET = main
OBJS = \
	vector.o \
	base.o \
	raytrace.o \
	random.o \
	moebius.o \
	main.o
HEADERS = \
	vector.h \
	base.h \
	random.h \
	moebius.h
SRCS = \
	vector.cpp \
	base.cpp \
	raytrace.cpp \
	random.cpp \
	moebius.cpp \
	main.cpp

REBUILDABLES = $(OBJS) $(TARGET)
NVCC = nvcc

ifeq ($(OS),Windows_NT)
	RM = del
	OMP_FLAGS = -fopenmp -Ofast
	CC = g++
else
	ifeq ($(shell uname), Linux)
		CC = g++
		OMP_FLAGS = -fopenmp -Ofast
	else
		CC = clang++
		OMP_FLAGS = -L/usr/local/opt/libomp/lib -I/usr/local/opt/libomp/include -Xpreprocessor -fopenmp -lomp -Ofast
	endif
	RM = rm
endif

all: $(TARGET)

clean:
	$(RM) -f $(REBUILDABLES)

main: $(OBJS)
	$(CC) -std=c++17 -g $(OBJS) -o main $(OMP_FLAGS) -DMULTITHREAD_ENABLED=1

cuda: $(SRCS)
	$(NVCC) -std=c++17 -DCUDA_ENABLED -D_USE_MATH_DEFINES -o cuda $(SRCS)

%.o : %.cpp $(HEADERS)
	$(CC) -g -std=c++17 -Wall -Wpedantic -o $@ -c $< $(OMP_FLAGS) -DMULTITHREAD_ENABLED=1