NAME = cub3D
BONUS_NAME = cub3D_bonus

CC = cc
CFLAGS := -Wall -Wextra -Werror -O2 -g
RM = rm -f

# CFLAGS := -Wall -Wextra -Werror -Wunreachable-code -Ofast -O3
MLX_DIR = MLX42
MLX_LIB = $(MLX_DIR)/build/libmlx42.a
MLX_INC = -I$(MLX_DIR)/include

HEADERS := cub3d.h libft/libft.h
MANDATORY_SRCS     := main.c \
					  open_file.c \
					  colour.c \
					  init.c \
					  parse.c \
					  parse_map.c \
					  parse_map_utils.c \
					  set_texture.c \
					  get_texture.c \
					  draw.c \
					  frame.c \
					  moves.c \
					  keyhooks.c \
					  clear.c \
					  utils.c

MANDATORY_OBJS_DIR := ./objects/
MANDATORY_SRCS_OBJS:= ${MANDATORY_SRCS:.c=.o}
MANDATORY_OBJS     := $(addprefix $(MANDATORY_OBJS_DIR), $(MANDATORY_SRCS_OBJS))

# Bonus: mandatory files, except the ones that have a _bonus version
BONUS_HEADERS      := cub3d_bonus.h
BONUS_ONLY_SRCS    := main_bonus.c \
					  frame_bonus.c \
					  parse_map_utils_bonus.c \
					  sprite_bonus.c \
					  sprite_draw_bonus.c \
					  clear_bonus.c \
					  merge_sort_bonus.c
BONUS_REPLACED     := main.c frame.c parse_map_utils.c
BONUS_SRCS         := $(filter-out $(BONUS_REPLACED), $(MANDATORY_SRCS)) \
					  $(BONUS_ONLY_SRCS)

BONUS_OBJS_DIR     := ./objects_bonus/
BONUS_OBJS         := $(addprefix $(BONUS_OBJS_DIR), $(BONUS_SRCS:.c=.o))

INC_DIR = ./

# Libft
LIBFT_NAME = libft.a
LIBFT_DIR = ./libft
LIBFT_INC := -I$(LIBFT_DIR)
LIBFT = $(LIBFT_DIR)/$(LIBFT_NAME)

INCLUDES	= -I$(INC_DIR) $(MLX_INC) $(LIBFT_INC)

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S), Linux)
	MLX_FLAGS = -ldl -lglfw -pthread -lm
endif

ifeq ($(UNAME_S), Darwin)
	GLFW_PATH = $(shell brew --prefix glfw)
	MLX_FLAGS = -lglfw -L$(GLFW_PATH)/lib \
                -framework Cocoa -framework OpenGL -framework IOKit
endif

all: $(NAME)

bonus: $(BONUS_NAME)

$(NAME): $(MANDATORY_OBJS_DIR) $(MANDATORY_OBJS) $(LIBFT) $(MLX_LIB)
	$(CC) $(CFLAGS) $(MANDATORY_OBJS) $(LIBFT) $(MLX_LIB) $(MLX_FLAGS) -o $(NAME)

$(MANDATORY_OBJS_DIR)%.o: %.c $(HEADERS) | $(MANDATORY_OBJS_DIR)
	@$(CC) $(CFLAGS) $(INCLUDES) -o $@ -c $< 

$(MANDATORY_OBJS_DIR):
	@mkdir -p $(MANDATORY_OBJS_DIR)

$(BONUS_NAME): $(BONUS_OBJS) $(LIBFT) $(MLX_LIB)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT) $(MLX_LIB) $(MLX_FLAGS) -o $(BONUS_NAME)

$(BONUS_OBJS_DIR)%.o: %.c $(HEADERS) $(BONUS_HEADERS) | $(BONUS_OBJS_DIR)
	@$(CC) $(CFLAGS) $(INCLUDES) -o $@ -c $<

$(BONUS_OBJS_DIR):
	@mkdir -p $(BONUS_OBJS_DIR)

$(MLX_LIB):
	@cmake -B $(MLX_DIR)/build -S $(MLX_DIR)
	@cmake --build $(MLX_DIR)/build -j4

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

clean:
	$(RM) -r $(MANDATORY_OBJS_DIR) $(BONUS_OBJS_DIR)
	@$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) -r $(MANDATORY_OBJS_DIR)
	@$(MAKE) -C $(LIBFT_DIR) fclean
	$(RM) -r $(NAME) $(BONUS_NAME)

fclean_all: fclean
	$(RM) -r $(MLX_DIR)/build

re: fclean all

.PHONY: all bonus clean fclean fclean_all re

