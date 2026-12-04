YEAR     ?= 2026
DAY      ?= 01
PART     ?= 01
APPROACH ?= 1

CXX      := c++
CXXFLAGS := -Werror -Wall -Wextra -std=c++17

DAY_DIR  := $(YEAR)/day$(DAY)

ifneq ($(wildcard $(DAY_DIR)/part*/),)
	SRC_DIR := $(DAY_DIR)/part$(PART)
else
	SRC_DIR := $(DAY_DIR)
endif

BUILD_DIR := build/$(SRC_DIR)

SRCS := $(SRC_DIR)/approach_$(APPROACH).cpp
NAME := $(BUILD_DIR)/approach_$(APPROACH)

OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: all
	cd $(DAY_DIR) && "$(abspath $(NAME))"

clean:
	rm -rf $(BUILD_DIR)

fclean:
	rm -rf build

re: clean
	$(MAKE) all YEAR=$(YEAR) DAY=$(DAY) PART=$(PART) APPROACH=$(APPROACH)

-include $(DEPS)

.PHONY: all run clean fclean re
