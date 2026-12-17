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
        // w[4] holds the last 6 characters, w[3] the 6 before that, etc.
        // Groups with fewer than 6 characters are padded with leading zeros.
        unsigned long long w[5] = {0, 0, 0, 0, 0};

        int end = static_cast<int>(k.size());   // one past the last char of the current group
        int group = 4;
        while(end > 0 && group >= 0)
        {
            int start = end - 6;
            if(start < 0) {
                start = 0;
            }
            // convert k[start..end) to a base-36 value
            unsigned long long value = 0;
            for(int i = start; i < end; i++)
            {
                value = value * 36 + letterDigitToNumber(k[i]);
            }
            w[group] = value;
            end = start;
            group--;
        }

        unsigned long long h = 0;
        for(int i = 0; i < 5; i++)
        {
            h += static_cast<unsigned long long>(rValues[i]) * w[i];
        }
        return static_cast<HASH_INDEX_T>(h);
    }

    // Convert a-z (or A-Z) to 0-25 and 0-9 to 26-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        if(letter >= 'A' && letter <= 'Z') {
            letter = letter - 'A' + 'a';
        }
        if(letter >= 'a' && letter <= 'z') {
            return static_cast<HASH_INDEX_T>(letter - 'a');
        }
        if(letter >= '0' && letter <= '9') {
            return static_cast<HASH_INDEX_T>(letter - '0') + 26;
        }
        return 0;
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