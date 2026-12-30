// The core functions | NLL(non low latency)
#include<cstdint>
#include<deque>
#include<map>
#include <unordered_map>
#include<vector>
#include<algorithm>
#include<iostream>
using namespace std;

enum class Side{
    Buy, Sell
};

struct Order {
    uint64_t orderID = 0;
    int64_t price = 0;
    uint32_t quantity = 0;
    Side side = Side::Buy;
};

struct Trade{
    uint64_t tradeID = 0;
    int64_t price = 0;
    uint32_t quantity = 0;
    uint64_t bid_order_id = 0;
    uint64_t ask_order_id = 0;
    Side aggressor_side = Side::Buy; //incoming order that actively matches against a resting order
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

        bool process_order(Order incoming) {
            if (orders_.find(incoming.orderID) != orders_.end()) {
                cerr << "Duplicate orderID: " << incoming.orderID << '\n';
                return false;
            }

            if (incoming.side == Side::Buy) {
                match_buy(incoming, asks_);
                if (incoming.quantity > 0) {
                    bids_[incoming.price].push_back(incoming);
                    orders_[incoming.orderID] = incoming;
                }
            } else {
                match_sell(incoming, bids_);
                if (incoming.quantity > 0) {
                    asks_[incoming.price].push_back(incoming);
                    orders_[incoming.orderID] = incoming;
                }
            }
            return true;
        }

        bool cancel_order(uint64_t id){
            if(orders_.find(id)==orders_.end()){
                cerr << "The passed order with orderID: " << id << "does not exist. Retry.\n";
                return false;
            }
            int64_t erasePrice = orders_[id].price;
            Side eraseSide = orders_[id].side;

            if(eraseSide == Side::Buy){
                auto erase_it = bids_.find(erasePrice);
                if(erase_it!=bids_.end()){
                    auto& queue = erase_it->second;
                    auto it = find_if(queue.begin(), queue.end(), [id](const Order& o){return o.orderID == id;});
                    if(it != queue.end()){
                        queue.erase(it);
                    }
                    if(queue.empty()){
                        bids_.erase(erase_it);
                    }
                }
            }
            else{
                auto erase_it = asks_.find(erasePrice);
                if(erase_it!=asks_.end()){
                    auto& queue = erase_it->second;
                    auto it = find_if(queue.begin(), queue.end(), [id](const Order& o){return o.orderID == id;});
                    if(it != queue.end()){
                        queue.erase(it);
                    }
                    if(queue.empty()){
                        asks_.erase(erase_it);
                    }
                }
            }
            orders_.erase(id);
            return true;
        }

    private:
        map<int64_t, deque<Order>, greater<int64_t>> bids_;
        map<int64_t, deque<Order>> asks_;
        unordered_map<uint64_t, Order> orders_;

        void match_sell(Order& incoming, map<int64_t, deque<Order>, greater<int64_t>>& bids){
            while(incoming.quantity>0 && !bids.empty()){
                auto best_bid_it = bids.begin();
                if(best_bid_it->first<incoming.price) break;
                auto& queue = best_bid_it->second;
                while(incoming.quantity>0 && !queue.empty()){
                    Order& resting = queue.front();
                    uint32_t fill_qty = min(incoming.quantity, resting.quantity);
                    ledger_.record(
                        resting.price,
                        fill_qty,
                        incoming.orderID,
                        resting.orderID,
                        Side::Buy
                    );
                    incoming.quantity-=fill_qty;
                    resting.quantity-=fill_qty;
                    if(resting.quantity == 0){
                        queue.pop_front();
                        orders_.erase(resting.orderID);
                    }
                }
                if(queue.empty()){
                    bids.erase(best_bid_it);
                }
            }
        }
        void match_buy(Order& incoming, map<int64_t, deque<Order>>& asks){
            while (incoming.quantity>0 && !asks.empty()) {
                auto best_ask_it = asks.begin();
                if(best_ask_it->first>incoming.price) break;
                auto& queue = best_ask_it->second;
                while(incoming.quantity>0 && !queue.empty()){
                    Order& resting = queue.front();
                    uint32_t fill_qty = min(incoming.quantity, resting.quantity);
                    ledger_.record(
                        resting.price,
                        fill_qty,
                        incoming.orderID,
                        resting.orderID,
                        Side::Buy
                    );
                    incoming.quantity-=fill_qty;
                    resting.quantity-=fill_qty;
                    if(resting.quantity == 0){
                        queue.pop_front();
                        orders_.erase(resting.orderID);
                    }
                }
                if(queue.empty()){
                    asks.erase(best_ask_it);
                }
            }
        }

        TradeLedger ledger_;
};

int main() {
    OrderBook book;

    Order resting_ask{101, 3225, 5, Side::Sell};
    Order crossing_buy{102, 3226, 3, Side::Buy};
    Order resting_bid{103, 3220, 4, Side::Buy};

    book.process_order(resting_ask);
    book.process_order(crossing_buy);
    book.process_order(resting_bid);

    book.cancel_order(resting_bid.orderID);

    return 0;
}
