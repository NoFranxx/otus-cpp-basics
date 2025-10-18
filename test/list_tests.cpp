#include <gtest/gtest.h>
#include <list>
#include <stdexcept>


TEST(list, default_constructor) {
    std::list<int> lst;
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0);
}

TEST(list, size_constructor) {
    const size_t size = 5;
    std::list<int> lst(size);
    
    EXPECT_FALSE(lst.empty());
    EXPECT_EQ(lst.size(), size);
}

TEST(list, size_value_constructor) {
    const size_t size = 3;
    const int value = 42;
    std::list<int> lst(size, value);
    
    EXPECT_FALSE(lst.empty());
    EXPECT_EQ(lst.size(), size);
    for (const auto& item : lst) {
        EXPECT_EQ(item, value);
    }
}

TEST(list, initializer_list_constructor) {
    std::list<int> lst = {1, 2, 3, 4, 5};
    
    EXPECT_FALSE(lst.empty());
    EXPECT_EQ(lst.size(), 5);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 4);
    EXPECT_EQ(*it++, 5);
}

TEST(list, push_back) {
    std::list<int> lst;
    const int test_value = 10;
    
    lst.push_back(test_value);
    
    EXPECT_FALSE(lst.empty());
    EXPECT_EQ(lst.size(), 1);
    EXPECT_EQ(lst.back(), test_value);
    EXPECT_EQ(lst.front(), test_value);
}

TEST(list, push_back_multiple) {
    std::list<int> lst;
    const size_t count = 10;
    
    for (int i = 0; i < static_cast<int>(count); ++i) {
        lst.push_back(i);
    }
    
    EXPECT_FALSE(lst.empty());
    EXPECT_EQ(lst.size(), count);
    
    int expected = 0;
    for (const auto& item : lst) {
        EXPECT_EQ(item, expected++);
    }
}

TEST(list, push_front) {
    std::list<int> lst = {2, 3, 4};
    const int test_value = 1;
    
    lst.push_front(test_value);
    
    EXPECT_EQ(lst.size(), 4);
    EXPECT_EQ(lst.front(), test_value);
    EXPECT_EQ(lst.back(), 4);
}

TEST(list, push_front_multiple) {
    std::list<int> lst = {5, 6, 7};
    
    for (int i = 4; i >= 1; --i) {
        lst.push_front(i);
    }
    
    EXPECT_EQ(lst.size(), 7);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 4);
    EXPECT_EQ(*it++, 5);
    EXPECT_EQ(*it++, 6);
    EXPECT_EQ(*it++, 7);
}

TEST(list, pop_back) {
    std::list<int> lst = {1, 2, 3, 4, 5};
    const size_t initial_size = lst.size();
    
    lst.pop_back();
    
    EXPECT_EQ(lst.size(), initial_size - 1);
    EXPECT_EQ(lst.back(), 4);
}

TEST(list, pop_back_empty) {
    std::list<int> lst;
    
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0);
}

TEST(list, pop_front) {
    std::list<int> lst = {1, 2, 3, 4, 5};
    const size_t initial_size = lst.size();
    
    lst.pop_front();
    
    EXPECT_EQ(lst.size(), initial_size - 1);
    EXPECT_EQ(lst.front(), 2);
}

TEST(list, pop_front_empty) {
    std::list<int> lst;
    
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0);
}

TEST(list, insert_begin) {
    std::list<int> lst = {2, 3, 4};
    const int value = 1;
    
    lst.insert(lst.begin(), value);
    
    EXPECT_EQ(lst.size(), 4);
    EXPECT_EQ(lst.front(), value);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 4);
}

TEST(list, insert_middle) {
    std::list<int> lst = {1, 3, 4};
    const int value = 2;
    
    auto it = lst.begin();
    ++it;
    lst.insert(it, value);
    
    EXPECT_EQ(lst.size(), 4);
    
    auto check_it = lst.begin();
    EXPECT_EQ(*check_it++, 1);
    EXPECT_EQ(*check_it++, 2);
    EXPECT_EQ(*check_it++, 3);
    EXPECT_EQ(*check_it++, 4);
}

TEST(list, insert_end) {
    std::list<int> lst = {1, 2, 3};
    const int value = 4;
    
    lst.insert(lst.end(), value);
    
    EXPECT_EQ(lst.size(), 4);
    EXPECT_EQ(lst.back(), value);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 4);
}

TEST(list, erase_begin) {
    std::list<int> lst = {1, 2, 3, 4};
    const size_t initial_size = lst.size();
    
    lst.erase(lst.begin());
    
    EXPECT_EQ(lst.size(), initial_size - 1);
    EXPECT_EQ(lst.front(), 2);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 4);
}

TEST(list, erase_middle) {
    std::list<int> lst = {1, 2, 3, 4};
    const size_t initial_size = lst.size();
    
    auto it = lst.begin();
    ++it;
    lst.erase(it);
    
    EXPECT_EQ(lst.size(), initial_size - 1);
    
    auto check_it = lst.begin();
    EXPECT_EQ(*check_it++, 1);
    EXPECT_EQ(*check_it++, 3);
    EXPECT_EQ(*check_it++, 4);
}

TEST(list, erase_end) {
    std::list<int> lst = {1, 2, 3, 4};
    const size_t initial_size = lst.size();
    
    auto it = lst.end();
    --it;
    lst.erase(it);
    
    EXPECT_EQ(lst.size(), initial_size - 1);
    EXPECT_EQ(lst.back(), 3);
    
    auto check_it = lst.begin();
    EXPECT_EQ(*check_it++, 1);
    EXPECT_EQ(*check_it++, 2);
    EXPECT_EQ(*check_it++, 3);
}

TEST(list, front_back) {
    std::list<int> lst = {5, 10, 15, 20};
    
    EXPECT_EQ(lst.front(), 5);
    EXPECT_EQ(lst.back(), 20);
    
    lst.front() = 1;
    lst.back() = 25;
    EXPECT_EQ(lst.front(), 1);
    EXPECT_EQ(lst.back(), 25);
}

TEST(list, front_back_empty) {
    std::list<int> lst;
    
}

TEST(list, clear) {
    std::list<int> lst = {1, 2, 3, 4, 5};
    
    lst.clear();
    
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0);
}

TEST(list, remove) {
    std::list<int> lst = {1, 2, 3, 2, 4, 2, 5};
    
    lst.remove(2);
    
    EXPECT_EQ(lst.size(), 4);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 4);
    EXPECT_EQ(*it++, 5);
}

TEST(list, remove_all) {
    std::list<int> lst = {2, 2, 2, 2};
    
    lst.remove(2);
    
    EXPECT_TRUE(lst.empty());
    EXPECT_EQ(lst.size(), 0);
}

TEST(list, remove_nonexistent) {
    std::list<int> lst = {1, 3, 5, 7};
    
    lst.remove(2);
    
    EXPECT_EQ(lst.size(), 4);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 5);
    EXPECT_EQ(*it++, 7);
}

TEST(list, unique) {
    std::list<int> lst = {1, 1, 2, 2, 2, 3, 3, 4};
    
    lst.unique();
    
    EXPECT_EQ(lst.size(), 4);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 4);
}

TEST(list, sort) {
    std::list<int> lst = {5, 2, 8, 1, 9, 3};
    
    lst.sort();
    
    EXPECT_EQ(lst.size(), 6);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 5);
    EXPECT_EQ(*it++, 8);
    EXPECT_EQ(*it++, 9);
}

TEST(list, reverse) {
    std::list<int> lst = {1, 2, 3, 4, 5};
    
    lst.reverse();
    
    EXPECT_EQ(lst.size(), 5);
    
    auto it = lst.begin();
    EXPECT_EQ(*it++, 5);
    EXPECT_EQ(*it++, 4);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 1);
}

TEST(list, merge) {
    std::list<int> lst1 = {1, 3, 5};
    std::list<int> lst2 = {2, 4, 6};
    
    lst1.merge(lst2);
    
    EXPECT_EQ(lst1.size(), 6);
    EXPECT_TRUE(lst2.empty());
    
    auto it = lst1.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 4);
    EXPECT_EQ(*it++, 5);
    EXPECT_EQ(*it++, 6);
}

TEST(list, splice) {
    std::list<int> lst1 = {1, 2, 3};
    std::list<int> lst2 = {4, 5, 6};
    
    lst1.splice(lst1.end(), lst2);
    
    EXPECT_EQ(lst1.size(), 6);
    EXPECT_TRUE(lst2.empty());
    
    auto it = lst1.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it++, 3);
    EXPECT_EQ(*it++, 4);
    EXPECT_EQ(*it++, 5);
    EXPECT_EQ(*it++, 6);
}
