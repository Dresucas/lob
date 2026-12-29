// The core functions | NLL(non low latency)
#include<cstdint>
#include<deque>
#include<map>
#include<vector>
using namespace std;

enum class Side{
    Buy, Sell
};

struct Order {
    uint64_t orderID = 0;
    int64_t price = 0;
    uint32_t quantity = 0;
    Side side;
};

struct Trade{
    uint64_t tradeID = 0;
    int64_t price = 0;
    uint32_t quantity = 0;
    uint64_t bid_order_id = 0;
    uint64_t ask_order_id = 0;
    Side aggressor_side; //incoming order that actively matches against a resting order
};

class TradeLedger{
    public:
        void record(int64_t price,uint32_t quantity,uint64_t bid_order_id,uint64_t ask_order_id,Side aggressor_side){
        trades_.push_back(Trade{next_trade_id_++,price,quantity,bid_order_id,ask_order_id,aggressor_side});
        }
        const std::vector<Trade>& trades() const { return trades_; } // trades() serves as a getter function for the trade history

    private:
        uint64_t next_trade_id_ = 1;
        std::vector<Trade> trades_;
};

class OrderBook{
    public:
        OrderBook() = default;

    private:
        map<int64_t, deque<Order>, greater<int64_t>> bids_;
        map<int64_t, deque<Order>> asks_;


        TradeLedger ledger_;
};
