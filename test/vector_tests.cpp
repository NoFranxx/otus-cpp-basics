#include <gtest/gtest.h>
#include <vector>
#include <stdexcept>


TEST(vector, default_constructor) {
    std::vector<int> vec;
    
    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(vec.size(), 0);
    EXPECT_EQ(vec.capacity(), 0);
}

TEST(vector, size_constructor) {
    const size_t size = 5;
    std::vector<int> vec(size);
    
    EXPECT_FALSE(vec.empty());
    EXPECT_EQ(vec.size(), size);
    EXPECT_GE(vec.capacity(), size);
}

TEST(vector, size_value_constructor) {
    const size_t size = 3;
    const int value = 42;
    std::vector<int> vec(size, value);
    
    EXPECT_FALSE(vec.empty());
    EXPECT_EQ(vec.size(), size);
    for (size_t i = 0; i < size; ++i) {
        EXPECT_EQ(vec[i], value);
    }
}

TEST(vector, push_back) {
    std::vector<int> vec;
    const int test_value = 10;
    
    vec.push_back(test_value);
    
    EXPECT_FALSE(vec.empty());
    EXPECT_EQ(vec.size(), 1);
    EXPECT_EQ(vec[0], test_value);
    EXPECT_EQ(vec.front(), test_value);
    EXPECT_EQ(vec.back(), test_value);
}

TEST(vector, push_back_multiple) {
    std::vector<int> vec;
    const size_t count = 10;
    
    for (int i = 0; i < static_cast<int>(count); ++i) {
        vec.push_back(i);
    }
    
    EXPECT_FALSE(vec.empty());
    EXPECT_EQ(vec.size(), count);
    for (size_t i = 0; i < count; ++i) {
        EXPECT_EQ(vec[i], static_cast<int>(i));
    }
}

TEST(vector, pop_back) {
    std::vector<int> vec = {1, 2, 3, 4, 5};
    const size_t initial_size = vec.size();
    
    vec.pop_back();
    
    EXPECT_EQ(vec.size(), initial_size - 1);
    EXPECT_EQ(vec.back(), 4);
}

TEST(vector, pop_back_empty) {
    std::vector<int> vec;
    
    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(vec.size(), 0);
}

TEST(vector, insert_begin) {
    std::vector<int> vec = {2, 3, 4};
    const int value = 1;
    
    vec.insert(vec.begin(), value);
    
    EXPECT_EQ(vec.size(), 4);
    EXPECT_EQ(vec[0], value);
    EXPECT_EQ(vec[1], 2);
}

TEST(vector, insert_middle) {
    std::vector<int> vec = {1, 3, 4};
    const int value = 2;
    
    vec.insert(vec.begin() + 1, value);
    
    EXPECT_EQ(vec.size(), 4);
    EXPECT_EQ(vec[1], value);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[2], 3);
}

TEST(vector, insert_end) {
    std::vector<int> vec = {1, 2, 3};
    const int value = 4;
    
    vec.insert(vec.end(), value);
    
    EXPECT_EQ(vec.size(), 4);
    EXPECT_EQ(vec[3], value);
    EXPECT_EQ(vec.back(), value);
}

TEST(vector, erase_begin) {
    std::vector<int> vec = {1, 2, 3, 4};
    const size_t initial_size = vec.size();
    
    vec.erase(vec.begin());
    
    EXPECT_EQ(vec.size(), initial_size - 1);
    EXPECT_EQ(vec[0], 2);
    EXPECT_EQ(vec[1], 3);
}

TEST(vector, erase_middle) {
    std::vector<int> vec = {1, 2, 3, 4};
    const size_t initial_size = vec.size();
    
    vec.erase(vec.begin() + 1);
    
    EXPECT_EQ(vec.size(), initial_size - 1);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[1], 3);
    EXPECT_EQ(vec[2], 4);
}

TEST(vector, erase_end) {
    std::vector<int> vec = {1, 2, 3, 4};
    const size_t initial_size = vec.size();
    
    vec.erase(vec.end() - 1);
    
    EXPECT_EQ(vec.size(), initial_size - 1);
    EXPECT_EQ(vec.back(), 3);
}

TEST(vector, at_valid_index) {
    std::vector<int> vec = {10, 20, 30, 40};
    
    EXPECT_EQ(vec.at(0), 10);
    EXPECT_EQ(vec.at(1), 20);
    EXPECT_EQ(vec.at(2), 30);
    EXPECT_EQ(vec.at(3), 40);
}

TEST(vector, at_invalid_index) {
    std::vector<int> vec = {10, 20, 30};
    
#pragma warning(push)
#pragma warning(disable: 4834)
    EXPECT_THROW(vec.at(3), std::out_of_range);
    EXPECT_THROW(vec.at(10), std::out_of_range);
#pragma warning(pop)
}

TEST(vector, operator_bracket) {
    std::vector<int> vec = {100, 200, 300};
    
    EXPECT_EQ(vec[0], 100);
    EXPECT_EQ(vec[1], 200);
    EXPECT_EQ(vec[2], 300);
    
    vec[1] = 250;
    EXPECT_EQ(vec[1], 250);
}

TEST(vector, front_back) {
    std::vector<int> vec = {5, 10, 15, 20};
    
    EXPECT_EQ(vec.front(), 5);
    EXPECT_EQ(vec.back(), 20);
    
    vec.front() = 1;
    vec.back() = 25;
    EXPECT_EQ(vec.front(), 1);
    EXPECT_EQ(vec.back(), 25);
}

TEST(vector, front_back_empty) {
    std::vector<int> vec;
    
    (void)vec.front();
    (void)vec.back();
}

TEST(vector, clear) {
    std::vector<int> vec = {1, 2, 3, 4, 5};
    
    vec.clear();
    
    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(vec.size(), 0);
}

TEST(vector, resize_grow) {
    std::vector<int> vec = {1, 2, 3};
    
    vec.resize(5, 99);
    
    EXPECT_EQ(vec.size(), 5);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[1], 2);
    EXPECT_EQ(vec[2], 3);
    EXPECT_EQ(vec[3], 99);
    EXPECT_EQ(vec[4], 99);
}

TEST(vector, resize_shrink) {
    std::vector<int> vec = {1, 2, 3, 4, 5};
    
    vec.resize(3);
    
    EXPECT_EQ(vec.size(), 3);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[1], 2);
    EXPECT_EQ(vec[2], 3);
}

TEST(vector, reserve) {
    std::vector<int> vec;
    const size_t capacity = 100;
    
    vec.reserve(capacity);
    
    EXPECT_GE(vec.capacity(), capacity);
    EXPECT_TRUE(vec.empty());
}

TEST(vector, capacity_growth) {
    std::vector<int> vec;
    const size_t initial_capacity = vec.capacity();
    
    for (int i = 0; i < 20; ++i) {
        vec.push_back(i);
    }
    
    EXPECT_GT(vec.capacity(), initial_capacity);
    EXPECT_EQ(vec.size(), 20);
}
