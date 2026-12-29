#include <gtest/gtest.h>
#include "Histogram.h"
#include <iostream>

using namespace std;

double vals [] = {84.0188,39.4383,78.3099,79.844,91.1647,19.7551,33.5223,76.823,27.7775,55.397,47.7397,62.8871,36.4784,51.3401,95.223,91.6195,63.5712,71.7297,14.1603,60.6969,1.63006,24.2887,13.7232,80.4177,15.6679,40.0944,12.979,10.8809,99.8925,21.8257,51.2932,83.9112};

TEST(Histogram, addDouble)
{
    //time_t t = time(nullptr);
    //srand(t);
    
    Histogram<double> hs({0.0, 3.14, 20.0, 42.42}); // Arguments c-tor
    for (int i = 0; i < 32; ++i)
    {
        hs.update(vals[i]);   
    }
        
    EXPECT_TRUE(hs.getBuckets()[0].size() == 0);
    EXPECT_TRUE(hs.getBuckets()[1].size() == 1);
    EXPECT_TRUE(hs.getBuckets()[2].size() == 6); 
    // ..
}

TEST(Histogram, copyConstructor)
{
    Histogram<double> hs({0.0, 3.14, 20.0, 42.42}); // Arguments c-tor
    for (int i = 0; i < 32; ++i)
    {
        hs.update(vals[i]);   
    }
        
    Histogram hs2 = hs; // Copy c-tor
    EXPECT_TRUE(hs.getBuckets().size() == 5);
    EXPECT_TRUE(hs2.getBuckets().size() == 5);
}

TEST(Histogram, moveConstructor)
{
    Histogram<double> hs({0.0, 3.14, 20.0, 42.42}); // Arguments c-tor
    for (int i = 0; i < 32; ++i)
    {
        hs.update(vals[i]);   
    }
        
    Histogram hs2 = move(hs); // Move c-tor
    EXPECT_TRUE(hs.getBuckets().size() == 0);
    EXPECT_TRUE(hs2.getBuckets().size() == 5);
}