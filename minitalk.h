#ifndef MINITALK_H
# define MINITALK_H

# include "libft.h"
# include <signal.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdbool.h>

typedef struct s_dyntab
{
	char					*data;
	size_t					size;
	size_t					count;
	volatile sig_atomic_t	bit_count;
	volatile sig_atomic_t	byte;
}	t_dyntab;

#endif
