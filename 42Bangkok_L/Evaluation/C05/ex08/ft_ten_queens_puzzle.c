/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_ten_queens_puzzle.c                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/07/24 21:13:11 by username         #+#    #+#              */
/*   Updated: 2026/07/29 17:16:14 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	check_safe(int *board, int row, int col)
{
	int	i;

	i = 0;
	while (i < row)
	{
		if (board[i] == col)
			return (0);
		if (board[i] == col + (row - i) || board[i] == col - (row - i))
			return (0);
		i++;
	}
	return (1);
}

void	print_solution(int *board, int *count)
{
	int		i;
	char	c;

	i = 0;
	while (i < 10)
	{
		c = board[i] + '0';
		write(1, &c, 1);
		i++;
	}
	write(1, "\n", 1);
	(*count)++;
}

void	solve(int *board, int row, int *count)
{
	int	col;

	if (row == 10)
	{
		print_solution(board, count);
		return ;
	}
	col = 0;
	while (col < 10)
	{
		if (check_safe(board, row, col))
		{
			board[row] = col;
			solve(board, row + 1, count);
		}
		col++;
	}
}

int	ft_ten_queens_puzzle(void)
{
	int	board[10];
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (i < 10)
	{
		board[i] = 0;
		i++;
	}
	solve(board, 0, &count);
	return (count);
}

//int	main(void)
//{
//	ft_ten_queens_puzzle();
//}
