NAME = ircserv

CXX = c++
CXXFLAGS = -Wall -Werror -Wextra -std=c++98

INC = -Iinc
SRC_DIR = src
OBJ_DIR = obj

# ==== Source Files ====

SRC_MAIN = \
	$(SRC_DIR)/main.cpp

SRC_CORE = \
	$(SRC_DIR)/utils.cpp

SRC_CHANNEL = \
	$(SRC_DIR)/channel/Channel.cpp \
	$(SRC_DIR)/channel/Channel_autoop.cpp

SRC_CLIENT = \
	$(SRC_DIR)/client/Client.cpp

SRC_COMMANDS = \
	$(SRC_DIR)/commands/CommandHandler.cpp \
	$(SRC_DIR)/commands/CommandUtils.cpp \
	$(SRC_DIR)/commands/Invite.cpp \
	$(SRC_DIR)/commands/Join.cpp \
	$(SRC_DIR)/commands/Kick.cpp \
	$(SRC_DIR)/commands/List.cpp \
	$(SRC_DIR)/commands/Mode.cpp \
	$(SRC_DIR)/commands/Nick.cpp \
	$(SRC_DIR)/commands/Notice.cpp \
	$(SRC_DIR)/commands/Part.cpp \
	$(SRC_DIR)/commands/Pass.cpp \
	$(SRC_DIR)/commands/Ping.cpp \
	$(SRC_DIR)/commands/Privmsg.cpp \
	$(SRC_DIR)/commands/Quit.cpp \
	$(SRC_DIR)/commands/Topic.cpp \
	$(SRC_DIR)/commands/User.cpp \
	$(SRC_DIR)/commands/Who.cpp

SRC_SERVER = \
	$(SRC_DIR)/server/Server.cpp \
	$(SRC_DIR)/server/ServerChannels.cpp \
	$(SRC_DIR)/server/ServerClient.cpp \
	$(SRC_DIR)/server/ServerFds.cpp \
	$(SRC_DIR)/server/ServerSocket.cpp \
	$(SRC_DIR)/server/ServerUtils.cpp

# All sources combined
SRC = $(SRC_MAIN) $(SRC_CORE) $(SRC_CHANNEL) $(SRC_CLIENT) $(SRC_COMMANDS) $(SRC_SERVER) 

# Object files
OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRC))


# ==== Build Rules ====

all: $(NAME)

$(OBJ_DIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re