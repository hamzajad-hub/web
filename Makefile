CXX=g++	
CXXFLAGS=-Wall -Wextra -Werror -std=c++98 #-g -fsanitize=address
INCLUDES= ./includes/config.hpp ./includes/location.hpp ./includes/server.hpp  ./includes/response.hpp ./includes/router.hpp ./multi/HttpRequest.hpp ./multi/serverm.hpp
SRCS= main.cpp $(wildcard srcs/*.cpp) $(wildcard multi/*.cpp)
OBJS=$(SRCS:.cpp=.o)
NAME=webserv
RM=rm -f


all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $(NAME) $(OBJS)


re: fclean all

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all
.PHONY: all clean fclean re	