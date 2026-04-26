/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   printf.h                                           :+:    :+:            */
/*                                                     +:+                    */
/*   By: oznachki <oznachki@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/11/06 16:08:04 by oznachki      #+#    #+#                 */
/*   Updated: 2025/11/08 18:01:01 by oznachki      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef PRINTF_H
# define PRINTF_H

# include <stdarg.h> //	multiple args
# include <unistd.h> //	write
# include "libft/libft.h"

int ft_printf(const char *format, ...);
int	print_char(int c);
int	handle_format(char c, va_list *args);
int print_str(char *str);
int print_integer(int n);


#endif