#include <gtest/gtest.h>
#include "orderbook/order_book.hpp"
using namespace ob;

TEST(OrderBook, EmptyBookHasNoBestBidOrAsk) {
    OrderBook book;
    EXPECT_FALSE(book.best_bid().has_value());
    EXPECT_FALSE(book.best_ask().has_value());
}

TEST(OrderBook, RestingBuyBecomesBestBid) {
    OrderBook book;
    book.add_limit({1, Side::Buy, 10100, 400});
    ASSERT_TRUE(book.best_bid().has_value());
    EXPECT_EQ(*book.best_bid(), 10100);
    EXPECT_FALSE(book.best_ask().has_value());
}

TEST(OrderBook, BestBidIsHighestPrice_BestAskIsLowestPrice) {
    OrderBook book;
    book.add_limit({1, Side::Buy, 10099, 100});
    book.add_limit({2, Side::Buy, 10100, 100});
    book.add_limit({3, Side::Sell, 10103, 100});
    book.add_limit({4, Side::Sell, 10102, 100});
    EXPECT_EQ(*book.best_bid(), 10100);
    EXPECT_EQ(*book.best_ask(), 10102);
}