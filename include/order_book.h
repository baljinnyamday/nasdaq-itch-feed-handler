#pragma once

#include "itch_messages.h"
#include "market_data_utils.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <vector>

namespace itch {

struct Order {
    uint64_t order_ref;
    uint32_t price;
    uint32_t shares;
    uint16_t stock_locate;
    char side;
};

struct PriceLevel {
    uint32_t price;
    uint32_t total_shares;
    uint32_t order_count;
};

class OrderBook {
public:
    static constexpr std::size_t DEFAULT_CAPACITY = 1'000'000;
    static constexpr std::size_t MAX_PRICE_LEVELS = 10;

    OrderBook() {
        orders_.reserve(DEFAULT_CAPACITY);
        order_index_.resize(DEFAULT_CAPACITY, INVALID_INDEX);
    }

    explicit OrderBook(std::size_t capacity) {
        orders_.reserve(capacity);
        order_index_.resize(capacity, INVALID_INDEX);
    }

    void add_order(uint64_t order_ref, uint16_t stock_locate, char side, 
                   uint32_t shares, uint32_t price) {
        std::size_t idx = order_ref % order_index_.size();
        
        Order order;
        order.order_ref = order_ref;
        order.stock_locate = stock_locate;
        order.side = side;
        order.shares = shares;
        order.price = price;

        if (orders_.size() < orders_.capacity()) [[likely]] {
            order_index_[idx] = orders_.size();
            orders_.push_back(order);
            ++total_orders_;
        }
    }

    void delete_order(uint64_t order_ref) {
        std::size_t idx = order_ref % order_index_.size();
        std::size_t order_idx = order_index_[idx];

        if (order_idx != INVALID_INDEX && order_idx < orders_.size()) [[likely]] {
            if (orders_[order_idx].order_ref == order_ref) {
                orders_[order_idx].shares = 0;
                order_index_[idx] = INVALID_INDEX;
                --total_orders_;
            }
        }
    }

    void cancel_order(uint64_t order_ref, uint32_t cancelled_shares) {
        std::size_t idx = order_ref % order_index_.size();
        std::size_t order_idx = order_index_[idx];

        if (order_idx != INVALID_INDEX && order_idx < orders_.size()) [[likely]] {
            Order& order = orders_[order_idx];
            if (order.order_ref == order_ref) {
                if (cancelled_shares >= order.shares) {
                    order.shares = 0;
                    order_index_[idx] = INVALID_INDEX;
                    --total_orders_;
                } else {
                    order.shares -= cancelled_shares;
                }
            }
        }
    }

    void execute_order(uint64_t order_ref, uint32_t executed_shares) {
        cancel_order(order_ref, executed_shares);
    }

    void replace_order(uint64_t old_order_ref, uint64_t new_order_ref,
                       uint32_t new_shares, uint32_t new_price) {
        std::size_t old_idx = old_order_ref % order_index_.size();
        std::size_t order_idx = order_index_[old_idx];

        if (order_idx != INVALID_INDEX && order_idx < orders_.size()) [[likely]] {
            Order& order = orders_[order_idx];
            if (order.order_ref == old_order_ref) {
                order_index_[old_idx] = INVALID_INDEX;

                order.order_ref = new_order_ref;
                order.shares = new_shares;
                order.price = new_price;

                std::size_t new_idx = new_order_ref % order_index_.size();
                order_index_[new_idx] = order_idx;
            }
        }
    }

    [[nodiscard]] const Order* find_order(uint64_t order_ref) const {
        std::size_t idx = order_ref % order_index_.size();
        std::size_t order_idx = order_index_[idx];

        if (order_idx != INVALID_INDEX && order_idx < orders_.size()) {
            const Order& order = orders_[order_idx];
            if (order.order_ref == order_ref && order.shares > 0) {
                return &order;
            }
        }
        return nullptr;
    }

    [[nodiscard]] std::size_t total_orders() const { return total_orders_; }
    [[nodiscard]] std::size_t capacity() const { return orders_.capacity(); }

    void clear() {
        orders_.clear();
        std::fill(order_index_.begin(), order_index_.end(), INVALID_INDEX);
        total_orders_ = 0;
    }

private:
    static constexpr std::size_t INVALID_INDEX = ~std::size_t{0};

    std::vector<Order> orders_;
    std::vector<std::size_t> order_index_;
    std::size_t total_orders_ = 0;
};

}
