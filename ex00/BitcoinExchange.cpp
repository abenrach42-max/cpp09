/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:51:33 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/06 17:20:46 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

Database::Database(void) {}

std::string Database::take_str_data(std::string line)
{
    unsigned int    i = 0;
    while (i < line.length())
    {
        if (line[i] == ',')
            break;
        i++;
    }
    std::string date = line.substr(0, i);
    return (date);
}

double  Database::take_dbl_data(std::string line)
{
    unsigned int    i = 0;
    while (i < line.length())
    {
        if (line[i] == ',')
            break;
        i++;
    }
    std::string nb = line.substr(i + 1, line.length());
    return (std::atof(nb.c_str()));
}

void    Database::fill_csv(void)
{
    std::ifstream   file("data.csv");
    if (file.is_open())
    {
        std::string line;
        getline(file, line); // on souhaite sauter la premiere ligne qui contient pas quelque chose d'utile
        while (getline(file, line))
            this->_data[this->take_str_data(line)] = this->take_dbl_data(line);
        file.close();
    }
    else
        throw std::runtime_error("Error: ifstream fail to open data.csv");
    return ;
}

std::map<std::string, double>   &Database::getData(void)
{
    return (this->_data);
}

Database::Database(const Database &src): _data(src._data){}

Database    &Database::operator=(const Database &src)
{
    if (this != &src)
    {
        this->_data = src._data;
    }
    return (*this);
}

Database::~Database(void){}

std::string take_str_input(std::string line)
{
    size_t  pos = line.find('|');
    if (pos == std::string::npos)
        throw std::invalid_argument("Error: Bad date input => " + line);
    std::string date = line.substr(0, pos);
    // find if space at the last
    pos = date.find_last_not_of(" \n\t");
    if (pos != std::string::npos)
        date = date.substr(0, pos + 1);
    else
        throw std::invalid_argument("Error: Bad date input => " + line);
    // find if space at the end
    pos = date.find_first_not_of(" \n\t");
    if (pos != std::string::npos)
        date = date.substr(pos);
    // parsing
    if (date.length() != 10 || date[4] != '-' || date[7] != '-')
        throw std::invalid_argument("Error: Bad date input => " + line);
    for (size_t i = 0; i < date.length(); i++)
    {
        if (i != 4 && i != 7 && !std::isdigit(date[i]))
            throw std::invalid_argument("Error: bad input => fdas" + line);
    }
    int year = std::atoi(date.substr(0, 4).c_str()); // en cas d'erreur substr envoie une exception et c'est parfait car j'ai un catch
    int month = std::atoi(date.substr(5, 2).c_str());
    int day = std::atoi(date.substr(8, 2).c_str());
    int max_days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        max_days[1] = 29;
    if (month < 1 || month > 12)
        throw std::invalid_argument("Error: bad input month => " + line);
    if (day < 1 || max_days[month - 1] < day)
        throw std::invalid_argument("Error: bad input day => " + line);
    return (date);
}

double take_dbl_input(const std::string& line)
{
    size_t pos = line.find('|');
    if (pos == std::string::npos)
        throw std::invalid_argument("Error: bad input => " + line);
    std::string nb = line.substr(pos + 1);
    pos = nb.find_last_not_of(" \n\t\r");
    if (pos == std::string::npos)
        throw std::invalid_argument("Error: bad input => " + line);
    nb = nb.substr(0, pos + 1);
    char *ptr = NULL;
    errno = 0;
    double value = std::strtod(nb.c_str(), &ptr);
    if (ptr == nb.c_str() || errno == ERANGE)
        throw std::invalid_argument("Error: bad input => " + line);
    for (size_t i = 0; ptr[i] != '\0'; i++)
    {
        if (!std::isspace(static_cast<unsigned char>(ptr[i])))
            throw std::invalid_argument("Error: bad input => " + line);
    }
    if (value < 0)
        throw std::invalid_argument("Error: not a positive number");
    if (value > 1000)
        throw std::invalid_argument("Error: too large a number");
    return value;
}

void    Database::find_line_in_csv(std::string line)
{
    std::string date = take_str_input(line);
    double  nb = take_dbl_input(line);
    if (nb < 0)
        throw std::invalid_argument("Error: Not valid number");
    if (nb > 1000)
        throw std::invalid_argument("Error: too large a number");
    std::map<std::string, double>::iterator it = this->_data.find(date);
    if (it == this->_data.end())
    {
        std::map<std::string, double>::iterator it = this->_data.lower_bound(date);
        if (it == this->_data.begin())
            throw std::invalid_argument("Error: bad input => " + line);
        --it;
        std::cout << std::setprecision(15);
        std::cout << it->first << " => " << nb << " = " << (it->second * nb) << std::endl;
    }
    else
    {
        std::cout << std::setprecision(15); // par defaut le cout affiche les valeur en ecriture scientifique donc voici la ligne pour y remedier
        std::cout << it->first << " => " << nb << " = " << (it->second * nb) << std::endl;
    }
}
