/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 16:53:53 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/03 18:54:51 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

int main(int ac, char **av)
{
    if (ac <= 1)
    {
        std::cout << "Error: Not valid number of argument" << std::endl;
        return (1);
    }
    try
    {
        std::vector<long>   v;
        for (int i = 1; i < ac; i++)
        {
            long nb = std::atol(av[i]);
            if (nb < 0)
                throw std::invalid_argument("Error");
            v.push_back(nb);
        }
        std::deque<long>   d(v.begin(), v.end());
        
        struct timespec start_v, end_v, start_d, end_d;
        
        std::cout << "Before: ";
        aff_vector(v);
        clock_gettime(CLOCK_MONOTONIC, &start_v);
        v = ford_johson_algo_vector(v);
        clock_gettime(CLOCK_MONOTONIC, &end_v);
        std::cout << "After:  ";
        aff_vector(v);

        clock_gettime(CLOCK_MONOTONIC, &start_d);
        d = ford_johson_algo_deque(d); // ici aussi
        clock_gettime(CLOCK_MONOTONIC, &end_d);
                
        std::cout << "Time to process a range of " << v.size() << " elements with std::vector : " << static_cast<double>(end_v.tv_sec - start_v.tv_sec) * 1000000.0 + static_cast<double>(end_v.tv_nsec - start_v.tv_nsec) / 1000.0 << " us" << std::endl;
        std::cout << "Time to process a range of " << v.size() << " elements with std::deque :  " << static_cast<double>(end_d.tv_sec - start_d.tv_sec) * 1000000.0 + static_cast<double>(end_d.tv_nsec - start_d.tv_nsec) / 1000.0 << " us" << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
        return (1);
    }
    return (0);
}