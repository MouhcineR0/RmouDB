DatabaseCli = src/DatabaseCli/init.cpp src/DatabaseCli/DisplayHelp.cpp src/DatabaseCli/helpers.cpp src/DatabaseCli/ExecuteCommand.cpp src/DatabaseCli/QueryParser.cpp

DatabaseAPI = src/DatabaseApi/create.cpp src/DatabaseApi/init.cpp src/DatabaseApi/open.cpp src/DatabaseApi/put.cpp src/DatabaseApi/close.cpp src/DatabaseApi/get.cpp \
			src/DatabaseApi/record.cpp src/DatabaseApi/serialization.cpp src/DatabaseApi/delete.cpp


FILES += $(DatabaseCli)
FILES += $(DatabaseAPI)

OBJS = $(FILES:.cpp=.o)

FLAGS = -std=c++17 -Wall -Wextra -Werror -fsanitize=address -g

NAME = rmoudb

CPP = c++

HEADERS = $(wildcard include/*.hpp)

dep : all
	@clear
	@./$(NAME)

all : $(NAME)

$(NAME) : $(OBJS)
	$(CPP) $(FLAGS) $(OBJS) -o $(NAME)

%.o : %.cpp $(HEADERS)
	$(CPP) $(FLAGS) -c $< -o $@

clean :
	rm -rf $(OBJS)

fclean : clean
	rm -rf $(NAME)

re : fclean all

.PHONY : clean

push : fclean
	@git checkout $(BRANCH)
	@git add .
	@git commit -m "$(MSG)"
	@git push origin $(BRANCH)