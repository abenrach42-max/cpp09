/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 16:54:01 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/08 13:13:02 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"



void    aff_vector(const std::vector<long> &v)
{
    if (v.size() > 7)
    {
        for (size_t i = 0; i < 7; i++)
        {
            if (i != 7 - 1)
                std::cout << v[i] << " ";
            else
                std::cout << v[i] << " [...]" << std::endl;
        }
    }
    else
    {
        for (size_t i = 0; i < v.size(); i++)
        {
            if (i != v.size() - 1)
                std::cout << v[i] << " ";
            else
                std::cout << v[i] << std::endl;
        }
    }
    return ;
}

size_t  insert_v(std::vector<long>& mainChain, long value, size_t upperBound)
{
    size_t left = 0;
    size_t right = upperBound;
    while (left < right)
    {
        size_t mid = left + (right - left) / 2;
        if (mainChain[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }
    mainChain.insert(mainChain.begin() + left, value);
    return (left);
}

size_t  insert_d(std::deque<long>& mainChain, long value, size_t upperBound)
{
    size_t left = 0;
    size_t right = upperBound;
    while (left < right)
    {
        size_t mid = left + (right - left) / 2;
        if (mainChain[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }
    mainChain.insert(mainChain.begin() + left, value);
    return (left);
}

std::vector<size_t> buildJacobsthalOrder_v(size_t pendSize)
{
    std::vector<size_t> order;
    if (pendSize == 0)
        return (order);
    size_t maxK = pendSize + 1;
    size_t prevJ = 1;
    size_t currJ = 3;
    while (prevJ < maxK)
    {
        size_t high;
        if (currJ < maxK)
            high = currJ;
        else
            high = maxK;
        for (size_t k = high; k > prevJ; --k)
            order.push_back(k - 2);
        size_t nextJ = currJ + 2 * prevJ;
        prevJ = currJ;
        currJ = nextJ;
    }
    return (order);
}

std::deque<size_t> buildJacobsthalOrder_d(size_t pendSize)
{
    std::deque<size_t> order;
    if (pendSize == 0)
        return (order);
    size_t maxK = pendSize + 1;
    size_t prevJ = 1;
    size_t currJ = 3;
    while (prevJ < maxK)
    {
        size_t high;
        if (currJ < maxK)
            high = currJ;
        else
            high = maxK;
        for (size_t k = high; k > prevJ; --k)
            order.push_back(k - 2);
        size_t nextJ = currJ + 2 * prevJ;
        prevJ = currJ;
        currJ = nextJ;
    }
    return (order);
}

std::vector<long>    ford_johson_algo_vector(std::vector<long> v)
{
    if (v.size() <= 1)
        return (v);
    long reste;
    int has_reste = 0;
    if ((v.size() % 2) != 0)
    {
        reste = v.back();
        has_reste = 1;
        v.pop_back();
    }
    std::vector<std::pair<long, long> > pairs;
    for (size_t i = 0; i < v.size(); i += 2)
    {
        if (v[i] > v[i + 1])
            pairs.push_back(std::make_pair(v[i], v[i + 1]));
        else
            pairs.push_back(std::make_pair(v[i + 1], v[i]));
    }
    std::vector<long>   winners;
    for (size_t i = 0; i < pairs.size(); i++)
        winners.push_back(pairs[i].first);
    winners = ford_johson_algo_vector(winners);
    std::vector<std::pair<long, long> > sortPairs;
    std::vector<bool>   used(pairs.size(), false);
    for (size_t i = 0; i < winners.size(); i++)
    {
        for (size_t j = 0; j < pairs.size(); j++)
        {
            if (!used[j] && pairs[j].first == winners[i])
            {
                used[j] = true;
                sortPairs.push_back(pairs[j]);
                break;
            }
        }
    }
    std::vector<long>   main;
    std::vector<long>   pend;
    main.push_back(sortPairs[0].second);
    for (size_t i = 0; i < sortPairs.size(); i++)
    {
        main.push_back(sortPairs[i].first);
        if (i > 0)
            pend.push_back(sortPairs[i].second);
    }
    std::vector<size_t> winnerPos(sortPairs.size());
    for (size_t i = 0; i < sortPairs.size(); ++i)
        winnerPos[i] = i + 1;
    std::vector<size_t> order = buildJacobsthalOrder_v(pend.size());
    for (size_t i = 0; i < order.size(); ++i)
    {
        size_t pendIdx = order[i];
        int valueToInsert = pend[pendIdx];
        size_t bound = winnerPos[pendIdx + 1];
        size_t insertedAt = insert_v(main, valueToInsert, bound);
        for (size_t j = 0; j < winnerPos.size(); ++j)
        {
            if (winnerPos[j] >= insertedAt)
                winnerPos[j]++;
        }
    }
    if (has_reste)
        insert_v(main, reste, main.size());
    return (main);
}

std::deque<long>    ford_johson_algo_deque(std::deque<long> d)
{
    if (d.size() <= 1)
        return (d);
    long reste;
    int has_reste = 0;
    if ((d.size() % 2) != 0)
    {
        reste = d.back();
        has_reste = 1;
        d.pop_back();
    }
    std::deque<std::pair<long, long> > pairs;
    for (size_t i = 0; i < d.size(); i += 2)
    {
        if (d[i] > d[i + 1])
            pairs.push_back(std::make_pair(d[i], d[i + 1]));
        else
            pairs.push_back(std::make_pair(d[i + 1], d[i]));
    }
    std::deque<long>   winners;
    for (size_t i = 0; i < pairs.size(); i++)
        winners.push_back(pairs[i].first);
    winners = ford_johson_algo_deque(winners);
    std::deque<std::pair<long, long> > sortPairs;
    std::deque<bool>   used(pairs.size(), false);
    for (size_t i = 0; i < winners.size(); i++)
    {
        for (size_t j = 0; j < pairs.size(); j++)
        {
            if (!used[j] && pairs[j].first == winners[i])
            {
                used[j] = true;
                sortPairs.push_back(pairs[j]);
                break;
            }
        }
    }
    std::deque<long>   main;
    std::deque<long>   pend;
    main.push_back(sortPairs[0].second);
    for (size_t i = 0; i < sortPairs.size(); i++)
    {
        main.push_back(sortPairs[i].first);
        if (i > 0)
            pend.push_back(sortPairs[i].second);
    }
    std::deque<size_t> winnerPos(sortPairs.size());
    for (size_t i = 0; i < sortPairs.size(); ++i)
        winnerPos[i] = i + 1;
    std::deque<size_t> order = buildJacobsthalOrder_d(pend.size());
    for (size_t i = 0; i < order.size(); ++i)
    {
        size_t pendIdx = order[i];
        int valueToInsert = pend[pendIdx];
        size_t bound = winnerPos[pendIdx + 1];
        size_t insertedAt = insert_d(main, valueToInsert, bound);
        for (size_t j = 0; j < winnerPos.size(); ++j)
        {
            if (winnerPos[j] >= insertedAt)
                winnerPos[j]++;
        }
    }
    if (has_reste)
        insert_d(main, reste, main.size());
    return (main);
}
