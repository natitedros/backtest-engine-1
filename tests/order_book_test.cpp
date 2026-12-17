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

TEST(Matching, NonCrossingOrderJustRests) {
    OrderBook book;
    book.add_limit({1, Side::Sell, 10102, 100});
    auto trades = book.add_limit({2, Side::Buy, 10100, 100});
    EXPECT_TRUE(trades.empty());
    EXPECT_EQ(*book.best_bid(), 10100);
    EXPECT_EQ(*book.best_ask(), 10102);
}

TEST(Matching, TradeHappensAtRestingPrice) {
    OrderBook book;
    book.add_limit({1, Side::Sell, 10102, 100});
    auto trades = book.add_limit({2, Side::Buy, 10105, 100}); // willing to pay more
    ASSERT_EQ(trades.size(), 1u);
    EXPECT_EQ(trades[0].price, 10102);   // the resting order sets the price
    EXPECT_EQ(trades[0].qty, 100);
    EXPECT_FALSE(book.best_ask().has_value()); // fully consumed
    EXPECT_FALSE(book.best_bid().has_value()); // nothing left to rest
}

TEST(Matching, WorkedExampleFromSession1) {
    OrderBook book;
    book.add_limit({1, Side::Sell, 10102, 200}); // A
    book.add_limit({2, Side::Sell, 10102, 100}); // B (arrived after A)
    book.add_limit({3, Side::Sell, 10103, 300}); // C
    auto trades = book.add_limit({4, Side::Buy, 10102, 350});

    ASSERT_EQ(trades.size(), 2u);
    EXPECT_EQ(trades[0].sell_id, 1u);  EXPECT_EQ(trades[0].qty, 200); // A first: time priority
    EXPECT_EQ(trades[1].sell_id, 2u);  EXPECT_EQ(trades[1].qty, 100);
    EXPECT_EQ(*book.best_bid(), 10102); // leftover 50 rests
    EXPECT_EQ(*book.best_ask(), 10103); // C untouched: above the buyer's limit
}

TEST(Matching, IncomingSellHitsBestBid) {
    OrderBook book;
    book.add_limit({1, Side::Buy, 10100, 100});
    book.add_limit({2, Side::Buy, 10101, 100});   // the best bid, though it arrived later
    auto trades = book.add_limit({3, Side::Sell, 10100, 150});
    ASSERT_EQ(trades.size(), 2u);
    EXPECT_EQ(trades[0].buy_id, 2u);  EXPECT_EQ(trades[0].price, 10101);  // best price first
    EXPECT_EQ(trades[1].buy_id, 1u);  EXPECT_EQ(trades[1].price, 10100);
    EXPECT_EQ(trades[0].sell_id, 3u);
    EXPECT_EQ(*book.best_bid(), 10100);  // 50 left on order 1
}