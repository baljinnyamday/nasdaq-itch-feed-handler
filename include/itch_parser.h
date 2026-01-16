#pragma once

#include "itch_messages.h"
#include "market_data_utils.h"
#include <cstddef>
#include <expected>
#include <functional>

namespace itch {

enum class ParseError {
    BufferTooSmall,
    UnknownMessageType,
    InvalidMessageLength
};

struct ParsedMessage {
    MessageType type;
    const char* data;
    uint8_t length;
    uint64_t timestamp_ns;
    uint16_t stock_locate;
};

class ITCHParser {
public:
    using MessageHandler = std::function<void(const ParsedMessage&)>;

    explicit ITCHParser(MessageHandler handler) : handler_(std::move(handler)) {}

    std::expected<std::size_t, ParseError> parse(const char* buffer, std::size_t size) {
        std::size_t offset = 0;
        std::size_t message_count = 0;

        while (offset < size) {
            if (offset + 1 > size) [[unlikely]] {
                break;
            }

            char msg_type = buffer[offset];
            uint8_t msg_len = get_message_length(msg_type);

            if (msg_len == 0) [[unlikely]] {
                return std::unexpected(ParseError::UnknownMessageType);
            }

            if (offset + msg_len > size) [[unlikely]] {
                break;
            }

            const char* msg_data = buffer + offset;

            ParsedMessage parsed;
            parsed.type = static_cast<MessageType>(msg_type);
            parsed.data = msg_data;
            parsed.length = msg_len;

            auto* base = reinterpret_cast<const SystemEventMsg*>(msg_data);
            parsed.stock_locate = swap16(base->stock_locate);
            parsed.timestamp_ns = read_timestamp(base->timestamp);

            handler_(parsed);

            offset += msg_len;
            ++message_count;
        }

        return message_count;
    }

    template<typename T>
    static const T* cast(const ParsedMessage& msg) {
        return reinterpret_cast<const T*>(msg.data);
    }

private:
    MessageHandler handler_;
};

class ITCHFeedParser {
public:
    struct Stats {
        std::size_t total_messages = 0;
        std::size_t add_orders = 0;
        std::size_t delete_orders = 0;
        std::size_t execute_orders = 0;
        std::size_t replace_orders = 0;
        std::size_t trades = 0;
    };

    std::expected<Stats, ParseError> parse_feed(const char* buffer, std::size_t size) {
        Stats stats;

        auto handler = [&stats](const ParsedMessage& msg) {
            ++stats.total_messages;

            switch (msg.type) {
                case MessageType::AddOrderNoMpid:
                case MessageType::AddOrderMpid:
                    ++stats.add_orders;
                    break;
                case MessageType::OrderDelete:
                    ++stats.delete_orders;
                    break;
                case MessageType::OrderExecuted:
                case MessageType::OrderExecutedPrice:
                    ++stats.execute_orders;
                    break;
                case MessageType::OrderReplace:
                    ++stats.replace_orders;
                    break;
                case MessageType::TradeNonCross:
                case MessageType::TradeCross:
                    ++stats.trades;
                    break;
                default:
                    break;
            }
        };

        ITCHParser parser(handler);
        auto result = parser.parse(buffer, size);

        if (!result) {
            return std::unexpected(result.error());
        }

        return stats;
    }
};

}
