#include "mmap_reader.h"
#include "itch_parser.h"
#include "order_book.h"
#include <chrono>
#include <print>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::print(stderr, "Usage: {} <itch_file>\n", argv[0]);
        return 1;
    }

    auto reader_result = itch::MmapReader::open(argv[1]);
    if (!reader_result) {
        std::print(stderr, "Failed to open file: {}\n", argv[1]);
        return 1;
    }

    auto& reader = *reader_result;
    std::print("Loaded file: {} ({} bytes)\n", argv[1], reader.size());

    itch::OrderBook book;
    std::size_t message_count = 0;

    auto handler = [&book, &message_count](const itch::ParsedMessage& msg) {
        ++message_count;

        switch (msg.type) {
            case itch::MessageType::AddOrderNoMpid: {
                auto* add = itch::ITCHParser::cast<itch::AddOrderNoMpidMsg>(msg);
                book.add_order(
                    itch::swap64(add->order_ref_number),
                    msg.stock_locate,
                    add->side,
                    itch::swap32(add->shares),
                    itch::swap32(add->price)
                );
                break;
            }
            case itch::MessageType::AddOrderMpid: {
                auto* add = itch::ITCHParser::cast<itch::AddOrderMpidMsg>(msg);
                book.add_order(
                    itch::swap64(add->order_ref_number),
                    msg.stock_locate,
                    add->side,
                    itch::swap32(add->shares),
                    itch::swap32(add->price)
                );
                break;
            }
            case itch::MessageType::OrderDelete: {
                auto* del = itch::ITCHParser::cast<itch::OrderDeleteMsg>(msg);
                book.delete_order(itch::swap64(del->order_ref_number));
                break;
            }
            case itch::MessageType::OrderCancel: {
                auto* cancel = itch::ITCHParser::cast<itch::OrderCancelMsg>(msg);
                book.cancel_order(
                    itch::swap64(cancel->order_ref_number),
                    itch::swap32(cancel->cancelled_shares)
                );
                break;
            }
            case itch::MessageType::OrderExecuted: {
                auto* exec = itch::ITCHParser::cast<itch::OrderExecutedMsg>(msg);
                book.execute_order(
                    itch::swap64(exec->order_ref_number),
                    itch::swap32(exec->executed_shares)
                );
                break;
            }
            case itch::MessageType::OrderReplace: {
                auto* repl = itch::ITCHParser::cast<itch::OrderReplaceMsg>(msg);
                book.replace_order(
                    itch::swap64(repl->original_order_ref),
                    itch::swap64(repl->new_order_ref),
                    itch::swap32(repl->shares),
                    itch::swap32(repl->price)
                );
                break;
            }
            default:
                break;
        }
    };

    itch::ITCHParser parser(handler);

    auto start = std::chrono::high_resolution_clock::now();
    auto result = parser.parse(reader.data(), reader.size());
    auto end = std::chrono::high_resolution_clock::now();

    if (!result) {
        std::print(stderr, "Parse error\n");
        return 1;
    }

    auto duration_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
    double duration_s = duration_ns / 1e9;
    double msgs_per_sec = message_count / duration_s;
    double ns_per_msg = static_cast<double>(duration_ns) / message_count;

    std::print("\n=== Results ===\n");
    std::print("Messages parsed: {}\n", message_count);
    std::print("Active orders:   {}\n", book.total_orders());
    std::print("Time:            {:.3f} ms\n", duration_ns / 1e6);
    std::print("Throughput:      {:.2f} M msg/sec\n", msgs_per_sec / 1e6);
    std::print("Latency:         {:.1f} ns/msg\n", ns_per_msg);

    return 0;
}
