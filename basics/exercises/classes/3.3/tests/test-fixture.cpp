#include <gtest/gtest.h>
#include "Histogram.h"
#include <iostream>

using namespace std;

class HistogramTest : public ::testing::Test
{
public:
    HistogramTest() : hs({0.0, 3.14, 20.0, 42.42})
    {
        double vals [] = {84.0188,39.4383,78.3099,79.844,91.1647,19.7551,33.5223,76.823,27.7775,55.397,47.7397,62.8871,36.4784,51.3401,95.223,91.6195,63.5712,71.7297,14.1603,60.6969,1.63006,24.2887,13.7232,80.4177,15.6679,40.0944,12.979,10.8809,99.8925,21.8257,51.2932,83.9112};
        for (int i = 0; i < 32; ++i)
        {
            hs.update(vals[i]);   
        }
    }

    void SetUp() override {}

    void TearDown() override {}
    
protected:
    Histogram<double> hs;
};

TEST_F(HistogramTest, copyAssign)
{
    Histogram<double> hs2 {0.0};
    hs2 = hs;
    EXPECT_EQ(hs.getBuckets().size(), 5);
    EXPECT_EQ(hs2.getBuckets().size(), 5);
}

TEST_F(HistogramTest, moveAssign)
{
    Histogram<double> hs2 {0.0};
    hs2 = move(hs);
    EXPECT_EQ(hs.getBuckets().size(), 0);
    EXPECT_EQ(hs2.getBuckets().size(), 5);
}