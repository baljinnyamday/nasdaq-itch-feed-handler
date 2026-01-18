#include <gtest/gtest.h>
#include "market_data_utils.h"

TEST(ByteSwap, Swap16) {
    EXPECT_EQ(itch::swap16(0x0102), 0x0201);
    EXPECT_EQ(itch::swap16(0xFF00), 0x00FF);
    EXPECT_EQ(itch::swap16(0x0000), 0x0000);
    EXPECT_EQ(itch::swap16(0xFFFF), 0xFFFF);
}

TEST(ByteSwap, Swap32) {
    EXPECT_EQ(itch::swap32(0x01020304), 0x04030201u);
    EXPECT_EQ(itch::swap32(0xFF000000), 0x000000FFu);
    EXPECT_EQ(itch::swap32(0x00000000), 0x00000000u);
}

TEST(ByteSwap, Swap64) {
    EXPECT_EQ(itch::swap64(0x0102030405060708ULL), 0x0807060504030201ULL);
    EXPECT_EQ(itch::swap64(0xFF00000000000000ULL), 0x00000000000000FFULL);
}

TEST(Timestamp, ReadTimestamp) {
    uint8_t ts[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x01};
    EXPECT_EQ(itch::read_timestamp(ts), 1ULL);

    uint8_t ts2[6] = {0x01, 0x00, 0x00, 0x00, 0x00, 0x00};
    EXPECT_EQ(itch::read_timestamp(ts2), 0x010000000000ULL);

    uint8_t ts3[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    EXPECT_EQ(itch::read_timestamp(ts3), 0xFFFFFFFFFFFFULL);
}

TEST(Price, Conversion) {
    uint32_t network_order_price = itch::swap32(1000000);
    double price = itch::price_to_double(network_order_price);
    EXPECT_DOUBLE_EQ(price, 100.0);
}

TEST(Price, RoundTrip) {
    double original = 123.4567;
    uint32_t encoded = itch::double_to_price(original);
    double decoded = itch::price_to_double(encoded);
    EXPECT_NEAR(decoded, 123.4567, 0.0001);
}

TEST(StringView, TrimSpaces) {
    std::array<char, 8> symbol = {'A', 'A', 'P', 'L', ' ', ' ', ' ', ' '};
    auto sv = itch::to_string_view(symbol);
    EXPECT_EQ(sv, "AAPL");
    EXPECT_EQ(sv.size(), 4);
}

TEST(StringView, FullSymbol) {
    std::array<char, 8> symbol = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    auto sv = itch::to_string_view(symbol);
    EXPECT_EQ(sv, "ABCDEFGH");
    EXPECT_EQ(sv.size(), 8);
}

TEST(TimeConversion, NsToSeconds) {
    EXPECT_EQ(itch::ns_to_seconds(1'000'000'000ULL), 1);
    EXPECT_EQ(itch::ns_to_seconds(5'500'000'000ULL), 5);
}

TEST(TimeConversion, NsToMillis) {
    EXPECT_EQ(itch::ns_to_millis(1'000'000ULL), 1);
    EXPECT_EQ(itch::ns_to_millis(1'500'000ULL), 1);
}

TEST(TimeConversion, NsToMicros) {
    EXPECT_EQ(itch::ns_to_micros(1'000ULL), 1);
    EXPECT_EQ(itch::ns_to_micros(1'500ULL), 1);
}
