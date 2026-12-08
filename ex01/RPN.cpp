/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RNP.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 17:35:58 by abenrach          #+#    #+#             */
/*   Updated: 2026/11/13 17:35:58 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

void    do_add(std::stack<long, std::list<long> > &pile)
{
    if (pile.size() <= 1)
        throw std::invalid_argument("Error: We can't perform addition");
    long tmp = pile.top();
    pile.pop();
    tmp += pile.top();
    pile.pop();
    pile.push(tmp);
    if (pile.top() > INT_MAX || pile.top() < INT_MIN)
        throw std::runtime_error("Error: integer overflow");
    return ;
}

void    do_sub(std::stack<long, std::list<long> > &pile)
{
    if (pile.size() <= 1)
        throw std::invalid_argument("Error: We can't perform subtraction");
    long tmp1 = pile.top();
    pile.pop();
    long tmp2 = pile.top();
    pile.pop();
    pile.push((tmp2 - tmp1));
    if (pile.top() > INT_MAX || pile.top() < INT_MIN)
        throw std::runtime_error("Error: integer overflow");
    return ;
}

void    do_mult(std::stack<long, std::list<long> > &pile)
{
    if (pile.size() <= 1)
        throw std::invalid_argument("Error: We can't perform multiplication");
    long tmp = pile.top();
    pile.pop();
    tmp *= pile.top();
    pile.pop();
    pile.push(tmp);
    if (pile.top() > INT_MAX || pile.top() < INT_MIN)
        throw std::runtime_error("Error: integer overflow");
    return ;
}

void    do_div(std::stack<long, std::list<long> > &pile)
{
    if (pile.size() <= 1)
        throw std::invalid_argument("Error: We can't perform division");
    long tmp1 = pile.top();
    if (tmp1 == 0)
        throw std::invalid_argument("Error: division by zero");
    pile.pop();
    long tmp2 = pile.top();
    pile.pop();
    pile.push((tmp2 / tmp1));
    if (pile.top() > INT_MAX || pile.top() < INT_MIN)
        throw std::runtime_error("Error: integer overflow");
    return ;
}

void    do_operation(std::stack<long, std::list<long> > &pile, char c)
{
    // ici je n'ai pas gerer les nb negatif car deja de 1 ce n'es pas l'objectif de l'exo et de 2 le sujet dit "Your program must be able to use a positive integer sequence as an argument." mais il precise aucunement qu'on doit gerer les nombres negatifs
    if (c == '+')
        do_add(pile);
    else if (c == '-')
        do_sub(pile);
    else if (c == '*')
        do_mult(pile);
    else if (c == '/')
        do_div(pile);
    else if (std::isdigit(c))
        pile.push(static_cast<long>(c - '0'));
    else
        throw std::invalid_argument("Error: Not valid element in operation (valid element = ' ', 1-9, +, -, /, *)");
}