#include <gtest/gtest.h>
#include "../includes/bidirectional_list.h"
#include "../includes/fixed_block_memory_resource.h"

struct ComplexType {
    double x, y;
    
    ComplexType(double x_val = 0.0, double y_val = 0.0) : x(x_val), y(y_val) {}
    
    bool operator==(const ComplexType& other) const {
        return x == other.x && y == other.y;
    }
};

TEST(FixedBlockMemoryResourceTest, BasicAllocationDeallocation) {
    fixed_block_memory_resource resource(512);
    
    void* ptr1 = resource.allocate(64);
    EXPECT_NE(ptr1, nullptr);
    
    void* ptr2 = resource.allocate(128);
    EXPECT_NE(ptr2, nullptr);
    
    resource.deallocate(ptr1, 64);
    void* ptr3 = resource.allocate(64);
    EXPECT_EQ(ptr1, ptr3);
    
    resource.deallocate(ptr2, 128);
    resource.deallocate(ptr3, 64);
}

TEST(BidirectionalListTest, IntListBasicOperations) {
    fixed_block_memory_resource resource(1024);
    bidirectional_list<int> list(&resource);
    
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
    
    list.push_back(1);
    list.push_back(2);
    list.push_front(0);
    
    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.front(), 0);
    EXPECT_EQ(list.back(), 2);
    
    list.pop_front();
    EXPECT_EQ(list.front(), 1);
    
    list.pop_back();
    EXPECT_EQ(list.back(), 1);
    EXPECT_EQ(list.size(), 1);
    
    list.clear();
    EXPECT_TRUE(list.empty());
}

TEST(BidirectionalListTest, ComplexTypeOperations) {
    fixed_block_memory_resource resource(2048);
    bidirectional_list<ComplexType> list(&resource);
    
    list.emplace_back(1.1, 2.2);
    list.emplace_back(3.3, 4.4);
    
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.front().x, 1.1);
    EXPECT_EQ(list.back().y, 4.4);
    
    auto it = list.begin();
    EXPECT_EQ(it->x, 1.1);
    ++it;
    EXPECT_EQ(it->y, 4.4);
    
    list.pop_front();
    EXPECT_EQ(list.front().x, 3.3);
    EXPECT_EQ(list.size(), 1);
}

TEST(BidirectionalListTest, IteratorFunctionality) {
    fixed_block_memory_resource resource(1024);
    bidirectional_list<int> list(&resource);
    
    for (int i = 1; i <= 3; ++i) {
        list.push_back(i * 10);
    }
    
    int expected = 10;
    for (auto it = list.begin(); it != list.end(); ++it) {
        EXPECT_EQ(*it, expected);
        expected += 10;
    }
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}