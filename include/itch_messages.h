#pragma once

#include <cstdint>
#include <array>

namespace itch {

// NASDAQ ITCH 5.0 Message Types
enum class MessageType : char {
    SystemEvent         = 'S',
    StockDirectory      = 'R',
    StockTradingAction  = 'H',
    RegShoRestriction   = 'Y',
    MarketParticipant   = 'L',
    MwcbDeclineLevel    = 'V',
    MwcbStatus          = 'W',
    IpoQuotingPeriod    = 'K',
    LuldAuctionCollar   = 'J',
    OperationalHalt     = 'h',
    AddOrderNoMpid      = 'A',
    AddOrderMpid        = 'F',
    OrderExecuted       = 'E',
    OrderExecutedPrice  = 'C',
    OrderCancel         = 'X',
    OrderDelete         = 'D',
    OrderReplace        = 'U',
    TradeNonCross       = 'P',
    TradeCross          = 'Q',
    BrokenTrade         = 'B',
    Noii                = 'I',
    Rpii                = 'N'
};

// Side indicator
enum class Side : char {
    Buy  = 'B',
    Sell = 'S'
};

#pragma pack(push, 1)

// Common header for all messages (not a real ITCH struct, just for reference)
// All messages start with: msg_type (1) + stock_locate (2) + tracking_number (2) + timestamp (6)

// System Event Message - Type 'S' - 12 bytes
struct SystemEventMsg {
    char        msg_type;           // 1 byte  - 'S'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes - 48-bit nanoseconds since midnight
    char        event_code;         // 1 byte  - O, S, Q, M, E, C
};
static_assert(sizeof(SystemEventMsg) == 12, "SystemEventMsg must be 12 bytes");

// Stock Directory Message - Type 'R' - 39 bytes
struct StockDirectoryMsg {
    char        msg_type;               // 1 byte  - 'R'
    uint16_t    stock_locate;           // 2 bytes
    uint16_t    tracking_number;        // 2 bytes
    uint8_t     timestamp[6];           // 6 bytes
    std::array<char, 8> stock;          // 8 bytes - Stock symbol (space-padded)
    char        market_category;        // 1 byte
    char        financial_status;       // 1 byte
    uint32_t    round_lot_size;         // 4 bytes
    char        round_lots_only;        // 1 byte
    char        issue_classification;   // 1 byte
    std::array<char, 2> issue_subtype;  // 2 bytes
    char        authenticity;           // 1 byte
    char        short_sale_threshold;   // 1 byte
    char        ipo_flag;               // 1 byte
    char        luld_ref_price_tier;    // 1 byte
    char        etp_flag;               // 1 byte
    uint32_t    etp_leverage_factor;    // 4 bytes
    char        inverse_indicator;      // 1 byte
};
static_assert(sizeof(StockDirectoryMsg) == 39, "StockDirectoryMsg must be 39 bytes");

// Stock Trading Action Message - Type 'H' - 25 bytes
struct StockTradingActionMsg {
    char        msg_type;           // 1 byte  - 'H'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    std::array<char, 8> stock;      // 8 bytes
    char        trading_state;      // 1 byte  - H, P, Q, T
    char        reserved;           // 1 byte
    std::array<char, 4> reason;     // 4 bytes
};
static_assert(sizeof(StockTradingActionMsg) == 25, "StockTradingActionMsg must be 25 bytes");

// Add Order (No MPID Attribution) Message - Type 'A' - 36 bytes
struct AddOrderNoMpidMsg {
    char        msg_type;           // 1 byte  - 'A'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    uint64_t    order_ref_number;   // 8 bytes
    char        side;               // 1 byte  - 'B' or 'S'
    uint32_t    shares;             // 4 bytes
    std::array<char, 8> stock;      // 8 bytes
    uint32_t    price;              // 4 bytes - Price (4 decimal places implied)
};
static_assert(sizeof(AddOrderNoMpidMsg) == 36, "AddOrderNoMpidMsg must be 36 bytes");

// Add Order (MPID Attribution) Message - Type 'F' - 40 bytes
struct AddOrderMpidMsg {
    char        msg_type;           // 1 byte  - 'F'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    uint64_t    order_ref_number;   // 8 bytes
    char        side;               // 1 byte
    uint32_t    shares;             // 4 bytes
    std::array<char, 8> stock;      // 8 bytes
    uint32_t    price;              // 4 bytes
    std::array<char, 4> attribution;// 4 bytes - MPID
};
static_assert(sizeof(AddOrderMpidMsg) == 40, "AddOrderMpidMsg must be 40 bytes");

// Order Executed Message - Type 'E' - 31 bytes
struct OrderExecutedMsg {
    char        msg_type;           // 1 byte  - 'E'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    uint64_t    order_ref_number;   // 8 bytes
    uint32_t    executed_shares;    // 4 bytes
    uint64_t    match_number;       // 8 bytes
};
static_assert(sizeof(OrderExecutedMsg) == 31, "OrderExecutedMsg must be 31 bytes");

// Order Executed With Price Message - Type 'C' - 36 bytes
struct OrderExecutedPriceMsg {
    char        msg_type;           // 1 byte  - 'C'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    uint64_t    order_ref_number;   // 8 bytes
    uint32_t    executed_shares;    // 4 bytes
    uint64_t    match_number;       // 8 bytes
    char        printable;          // 1 byte  - 'Y' or 'N'
    uint32_t    execution_price;    // 4 bytes
};
static_assert(sizeof(OrderExecutedPriceMsg) == 36, "OrderExecutedPriceMsg must be 36 bytes");

// Order Cancel Message - Type 'X' - 23 bytes
struct OrderCancelMsg {
    char        msg_type;           // 1 byte  - 'X'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    uint64_t    order_ref_number;   // 8 bytes
    uint32_t    cancelled_shares;   // 4 bytes
};
static_assert(sizeof(OrderCancelMsg) == 23, "OrderCancelMsg must be 23 bytes");

// Order Delete Message - Type 'D' - 19 bytes
struct OrderDeleteMsg {
    char        msg_type;           // 1 byte  - 'D'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    uint64_t    order_ref_number;   // 8 bytes
};
static_assert(sizeof(OrderDeleteMsg) == 19, "OrderDeleteMsg must be 19 bytes");

// Order Replace Message - Type 'U' - 35 bytes
struct OrderReplaceMsg {
    char        msg_type;               // 1 byte  - 'U'
    uint16_t    stock_locate;           // 2 bytes
    uint16_t    tracking_number;        // 2 bytes
    uint8_t     timestamp[6];           // 6 bytes
    uint64_t    original_order_ref;     // 8 bytes
    uint64_t    new_order_ref;          // 8 bytes
    uint32_t    shares;                 // 4 bytes
    uint32_t    price;                  // 4 bytes
};
static_assert(sizeof(OrderReplaceMsg) == 35, "OrderReplaceMsg must be 35 bytes");

// Trade Message (Non-Cross) - Type 'P' - 44 bytes
struct TradeMsg {
    char        msg_type;           // 1 byte  - 'P'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    uint64_t    order_ref_number;   // 8 bytes
    char        side;               // 1 byte
    uint32_t    shares;             // 4 bytes
    std::array<char, 8> stock;      // 8 bytes
    uint32_t    price;              // 4 bytes
    uint64_t    match_number;       // 8 bytes
};
static_assert(sizeof(TradeMsg) == 44, "TradeMsg must be 44 bytes");

// Cross Trade Message - Type 'Q' - 40 bytes
struct CrossTradeMsg {
    char        msg_type;           // 1 byte  - 'Q'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    uint64_t    shares;             // 8 bytes
    std::array<char, 8> stock;      // 8 bytes
    uint32_t    cross_price;        // 4 bytes
    uint64_t    match_number;       // 8 bytes
    char        cross_type;         // 1 byte
};
static_assert(sizeof(CrossTradeMsg) == 40, "CrossTradeMsg must be 40 bytes");

// Broken Trade Message - Type 'B' - 19 bytes
struct BrokenTradeMsg {
    char        msg_type;           // 1 byte  - 'B'
    uint16_t    stock_locate;       // 2 bytes
    uint16_t    tracking_number;    // 2 bytes
    uint8_t     timestamp[6];       // 6 bytes
    uint64_t    match_number;       // 8 bytes
};
static_assert(sizeof(BrokenTradeMsg) == 19, "BrokenTradeMsg must be 19 bytes");

// NOII Message - Type 'I' - 50 bytes
struct NoiiMsg {
    char        msg_type;               // 1 byte  - 'I'
    uint16_t    stock_locate;           // 2 bytes
    uint16_t    tracking_number;        // 2 bytes
    uint8_t     timestamp[6];           // 6 bytes
    uint64_t    paired_shares;          // 8 bytes
    uint64_t    imbalance_shares;       // 8 bytes
    char        imbalance_direction;    // 1 byte
    std::array<char, 8> stock;          // 8 bytes
    uint32_t    far_price;              // 4 bytes
    uint32_t    near_price;             // 4 bytes
    uint32_t    current_ref_price;      // 4 bytes
    char        cross_type;             // 1 byte
    char        price_variation;        // 1 byte
};
static_assert(sizeof(NoiiMsg) == 50, "NoiiMsg must be 50 bytes");

#pragma pack(pop)

// Message length lookup table (by message type character)
constexpr uint8_t get_message_length(char msg_type) {
    switch (msg_type) {
        case 'S': return 12;  // SystemEvent
        case 'R': return 39;  // StockDirectory
        case 'H': return 25;  // StockTradingAction
        case 'Y': return 20;  // RegShoRestriction
        case 'L': return 26;  // MarketParticipant
        case 'V': return 35;  // MwcbDeclineLevel
        case 'W': return 12;  // MwcbStatus
        case 'K': return 28;  // IpoQuotingPeriod
        case 'J': return 35;  // LuldAuctionCollar
        case 'h': return 21;  // OperationalHalt
        case 'A': return 36;  // AddOrderNoMpid
        case 'F': return 40;  // AddOrderMpid
        case 'E': return 31;  // OrderExecuted
        case 'C': return 36;  // OrderExecutedPrice
        case 'X': return 23;  // OrderCancel
        case 'D': return 19;  // OrderDelete
        case 'U': return 35;  // OrderReplace
        case 'P': return 44;  // TradeNonCross
        case 'Q': return 40;  // TradeCross
        case 'B': return 19;  // BrokenTrade
        case 'I': return 50;  // Noii
        case 'N': return 20;  // Rpii
        default:  return 0;   // Unknown
    }
}

} // namespace itch
