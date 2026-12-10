#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <string>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        unsigned long long w[5] = {0, 0, 0, 0, 0};
        size_t end = k.size();

        for(int i = 4; i >= 0 && end > 0; --i)
        {
            size_t start = end > 6 ? end - 6 : 0;
            unsigned long long value = 0;
            for(size_t j = start; j < end; ++j)
            {
                value = value * 36 + letterDigitToNumber(k[j]);
            }
            w[i] = value;
            end = start;
        }

        unsigned long long result = 0;
        for(int i = 0; i < 5; ++i)
        {
            result += static_cast<unsigned long long>(rValues[i]) * w[i];
        }
        return static_cast<HASH_INDEX_T>(result);
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        if(letter >= 'A' && letter <= 'Z')
        {
            letter = static_cast<char>(letter - 'A' + 'a');
        }
        if(letter >= 'a' && letter <= 'z')
        {
            return static_cast<HASH_INDEX_T>(letter - 'a');
        }
        return static_cast<HASH_INDEX_T>(letter - '0' + 26);

    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
