CXX = c++
CXXFLAGS = -std=c++20 -I include -g
LDFLAGS =

SRC_DIR = src
BUILD_DIR = build
OBJS = $(BUILD_DIR)/random_stream_gen.o $(BUILD_DIR)/hash_func_gen.o \
       $(BUILD_DIR)/hyper_log_log.o $(BUILD_DIR)/hyper_log_log_improved.o

all: $(BUILD_DIR)/untitled10 $(BUILD_DIR)/hyperloglog_experiment

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BUILD_DIR)/untitled10: main.cpp $(BUILD_DIR)/random_stream_gen.o $(BUILD_DIR)/hash_func_gen.o $(BUILD_DIR)/hyper_log_log.o | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ main.cpp $(BUILD_DIR)/random_stream_gen.o $(BUILD_DIR)/hash_func_gen.o $(BUILD_DIR)/hyper_log_log.o $(LDFLAGS)

$(BUILD_DIR)/hyperloglog_experiment: $(SRC_DIR)/experiment.cpp $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC_DIR)/experiment.cpp $(OBJS) $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR)/*.o $(BUILD_DIR)/untitled10 $(BUILD_DIR)/hyperloglog_experiment

.PHONY: all clean
