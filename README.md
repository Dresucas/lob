# Limit Order Book in C++
---

## Steps (non low latency version)
### 1. Defining the Structure of the Order, Trades and TradeBook
Note 1: the varname_ naming convention is generally used to denote private data members.
Note 2: using `deque` to implement FIFO structure. 
Note 3: `map` allows to store (price, deque<Order(orders of same price)>) by price. 
Note 4: combining `deque` and `map` we create Price-Time priority. 
Note 5: The Bids are stored in descending order(Highest priced first) and asks are stored in ascending order(Lowest ask first).
<br>
<br>
