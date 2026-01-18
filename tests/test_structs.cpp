#include <gtest/gtest.h>
#include "itch_messages.h"

TEST(StructSizes, SystemEventMsg) {
    EXPECT_EQ(sizeof(itch::SystemEventMsg), 12);
}

TEST(StructSizes, StockDirectoryMsg) {
    EXPECT_EQ(sizeof(itch::StockDirectoryMsg), 39);
}

TEST(StructSizes, StockTradingActionMsg) {
    EXPECT_EQ(sizeof(itch::StockTradingActionMsg), 25);
}

TEST(StructSizes, AddOrderNoMpidMsg) {
    EXPECT_EQ(sizeof(itch::AddOrderNoMpidMsg), 36);
}

TEST(StructSizes, AddOrderMpidMsg) {
    EXPECT_EQ(sizeof(itch::AddOrderMpidMsg), 40);
}

TEST(StructSizes, OrderExecutedMsg) {
    EXPECT_EQ(sizeof(itch::OrderExecutedMsg), 31);
}

TEST(StructSizes, OrderExecutedPriceMsg) {
    EXPECT_EQ(sizeof(itch::OrderExecutedPriceMsg), 36);
}

TEST(StructSizes, OrderCancelMsg) {
    EXPECT_EQ(sizeof(itch::OrderCancelMsg), 23);
}

TEST(StructSizes, OrderDeleteMsg) {
    EXPECT_EQ(sizeof(itch::OrderDeleteMsg), 19);
}

TEST(StructSizes, OrderReplaceMsg) {
    EXPECT_EQ(sizeof(itch::OrderReplaceMsg), 35);
}

TEST(StructSizes, TradeMsg) {
    EXPECT_EQ(sizeof(itch::TradeMsg), 44);
}

TEST(StructSizes, CrossTradeMsg) {
    EXPECT_EQ(sizeof(itch::CrossTradeMsg), 40);
}

TEST(StructSizes, BrokenTradeMsg) {
    EXPECT_EQ(sizeof(itch::BrokenTradeMsg), 19);
}

TEST(StructSizes, NoiiMsg) {
    EXPECT_EQ(sizeof(itch::NoiiMsg), 50);
}

TEST(MessageLength, KnownTypes) {
    EXPECT_EQ(itch::get_message_length('S'), 12);
    EXPECT_EQ(itch::get_message_length('R'), 39);
    EXPECT_EQ(itch::get_message_length('A'), 36);
    EXPECT_EQ(itch::get_message_length('F'), 40);
    EXPECT_EQ(itch::get_message_length('E'), 31);
    EXPECT_EQ(itch::get_message_length('X'), 23);
    EXPECT_EQ(itch::get_message_length('D'), 19);
    EXPECT_EQ(itch::get_message_length('U'), 35);
    EXPECT_EQ(itch::get_message_length('P'), 44);
}

TEST(MessageLength, UnknownType) {
    EXPECT_EQ(itch::get_message_length('Z'), 0);
    EXPECT_EQ(itch::get_message_length('\0'), 0);
}
