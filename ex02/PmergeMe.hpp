/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 16:53:56 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/03 18:44:04 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <iostream>
# include <string>
# include <exception>
# include <algorithm>
# include <cstdlib>
# include <vector>
# include <sys/time.h>
# include <iomanip>
# include <ctime>
# include <list>
# include <deque>
# include <stack>
# include <utility>

void    aff_vector(const std::vector<long> &v);
std::vector<long>   ford_johson_algo_vector(std::vector<long> v);
std::deque<long>    ford_johson_algo_deque(std::deque<long> d);

#endif