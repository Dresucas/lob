# Limit Order Book in C++
---

## Steps (non low latency version)
### 1. Defining the Structure of the Order, Trades and TradeBook
Note 1: the varname_ naming convention is generally used to denote private data members.<br>
Note 2: using `deque` to implement FIFO structure. <br>
Note 3: `map` allows to store (price, deque<Order(orders of same price)>) by price. <br>
Note 4: combining `deque` and `map` we create Price-Time priority. <br>
Note 5: The Bids are stored in descending order(Highest priced first) and asks are stored in ascending<br> order(Lowest ask first).
<br>
<br>
### 2. Implementing `process_order`, `match_sell`, `match_buy` functions for incoming orders.
Note 1: `process_order` takes incoming order and passes it to `match_sell` or `match_buy` depending on order Side. <br>
Note 2: After the processing of order, if some quantity remains, it is pushed to the OrderBook.<br>
Note 3: each matching function runs until the incoming quantity is greater than 0.<br>
Note 4: if the best ask price is greater than the incoming order (bid), no transaction occurs. Similarly, if best buy price is less than the incoming order (ask), no transaction occurs.<br>
Note 5: if transaction is possible and the time based deque is not empty then the first order in that deque is the current resting order and it will be matched to the incoming order. <br>
Note 6: `fill_qty` is the quantity traded. it is the minimum of incoming quantity and resting quantity.
Note 7: after calculating `fill_qty`, the ledger is updated with the current transaction.<br>
Note 8: the `fill_qty` is deducted from the incoming and resting quantities. after this operation, if the resting quantity is 0, we can remove the first element from the queue.<br>
Note 9: If `queue` (`queue` is a `deque<Order>&` (reference to the deque)) is empty, we can erase that particular (price, deque) entry from the map.<br>
Note 10: The current code does not include processing of MarketOrders.<br>
<br>
<br>
### 3. Inspection and Order Cancellation (Took quite some time to implement ;-;)
Note 1: This step involves implementing a read only book and ledger inspection and order cancellation by `orderID`<br>
Note 2: `find_if` iterates through the deque and stops at the first Order whose orderID matches `id` and handles an iterator to that position.
Note 3: After erasing order from the queue, we involve multiple checks to keep `orders_` and `bids_`, `sells_` synchronized.
