NAME		= miniRT

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

MLX_DIR		= minilibx-linux
MLX			= $(MLX_DIR)/libmlx.a

INCLUDES	= -Iincludes -I$(LIBFT_DIR) -Iget_next_line -I$(MLX_DIR)

LIBS		= -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lbsd

SRCS		= src/main.c \
			  src/parsing/parse_scene.c \
			  src/parsing/parse_scene_utils.c \
			  src/parsing/parse_utils.c \
			  src/parsing/parse_error.c \
			  src/parsing/parse_elements.c \
			  src/parsing/parse_number.c \
			  src/parsing/parse_vector.c \
			  src/parsing/parse_objects.c \
			  src/parsing/parse_cylinder.c \
			  src/parsing/obj_list.c \
			  src/parsing/free_scene.c \
			  src/tracing/color_seen.c \
			  src/tracing/lambert.c \
			  src/tracing/intersections.c \
			  src/tracing/intersections_cy.c \
			  src/camera/camera.c \
			  src/vec3/direction.c \
			  src/vec3/vec3_ops.c \
			  src/vector/operation_vector.c \
			  src/render/render.c \
			  get_next_line/get_next_line.c \
			  get_next_line/get_next_line_utils.c

OBJ_DIR		= obj

OBJS		= $(SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

$(OBJ_DIR)/%.o: %.c includes/minirt.h
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR)

$(MLX):
	make -C $(MLX_DIR)

clean:
	rm -rf $(OBJ_DIR)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re

TESTFILENAME = simple

test: all
	./$(NAME) scenes/$(TESTFILENAME).rt

vtest: all
	valgrind  --track-origins=yes ./$(NAME) scenes/$(TESTFILENAME).rt
