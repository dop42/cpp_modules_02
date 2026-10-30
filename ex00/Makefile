NAME        = fixed

CXX         = c++
CXXFLAGS    = -Wall -Wextra -Werror -std=c++98

INC         = -I inc/

SRC_DIR     = src/
OBJ_DIR     = obj/

SRC_FILES   = Fixed.cpp \
			  main.cpp

HEADERS     = inc/Fixed.hpp

SRCS        = $(addprefix $(SRC_DIR), $(SRC_FILES))

OBJS        = $(addprefix $(OBJ_DIR), $(SRC_FILES:.cpp=.o))

GREEN       = \033[0;32m
YELLOW      = \033[0;33m
RESET       = \033[0m

all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(YELLOW)Linking $(NAME)...$(RESET)"
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)Done! ./$(NAME) is ready.$(RESET)"

$(OBJ_DIR)%.o: $(SRC_DIR)%.cpp $(HEADERS)
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	@$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

clean:
	@echo "$(YELLOW)Cleaning objects...$(RESET)"
	@rm -rf $(OBJ_DIR)

fclean: clean
	@echo "$(YELLOW)Cleaning executable...$(RESET)"
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
