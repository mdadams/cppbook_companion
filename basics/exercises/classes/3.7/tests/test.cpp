#include <gtest/gtest.h>
#include "Stack.h"

using namespace std;

TEST(StackTest, Push)
{
    Stack<vector<int>> s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(s.size(), 2);
}

TEST(StackTest, Pop)
{
    Stack<vector<int>> s;
    s.push(1);
    s.push(2);
    s.pop();
    EXPECT_EQ(s.size(), 1);
}

TEST(StackTest, Top)
{
    Stack<vector<int>> s;
    s.push(1);
    s.push(2);
    s.pop();
    EXPECT_EQ(s.top(), 1);
}

TEST(StackTest, Begin)
{
    Stack<vector<int>> s;
    s.push(1);
    s.push(2);
    auto it = s.begin();
    EXPECT_EQ(*it, 1);
}

TEST(StackTest, End)
{
    Stack<vector<int>> s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(&(*s.end())-&(*s.begin()), s.size());
}