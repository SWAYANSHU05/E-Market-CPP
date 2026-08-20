# C++ Order Matcher

A console-based inventory and order management system written in modern C++.

This project demonstrates how multiple data structures can work together to manage products, search inventory efficiently, process priority orders, and cache frequently accessed products.

## Features

- Add products with:
  - Product ID
  - Product name
  - Price
  - Stock quantity
- Search products by name prefix
- Display product details using the product ID
- Place Prime orders
- Place Standard orders
- Process Prime orders before Standard orders
- Preserve arrival order for orders with the same priority
- Automatically reduce stock after successful order processing
- Reject orders with invalid quantities
- Reject orders for unavailable products
- Cache recently accessed products
- Display cache size, cache hits, and cache misses
- Interactive command-line menu

## Data Structures Used

### 1. Trie

A Trie stores product names character by character.

It is used to search products efficiently by a name prefix. For example, searching for `lap` can find products such as `Laptop` and `Laptop Stand`.

### 2. Priority Queue

A priority queue stores pending orders.

Prime orders have a higher priority than Standard orders. When two orders have the same priority, the order placed earlier is processed first.

### 3. LRU Cache

An LRU cache stores recently accessed products.

The cache has a capacity of three products. When the cache is full and a new product is added, the least recently used product is removed.

### 4. Hash Map

Hash maps are used for fast product lookup by product ID and for maintaining the LRU cache lookup table.

### 5. Linked List

A linked list is used internally by the LRU cache to maintain the order of recently used products.

### 6. Smart Pointers

The project uses `unique_ptr` and `shared_ptr` for automatic memory management and safer ownership of dynamically allocated objects.

## Menu Options

```text
1. Add product
2. Search products by prefix
3. Show product by ID
4. Place Prime order
5. Place Standard order
6. Process next order
7. Show cache statistics
0. Exit
```

## Requirements

- C++20-compatible compiler
- GCC, Clang, or Microsoft Visual C++
- Windows, Linux, or macOS

## Compilation

### GCC

If the source file is named `E-Market.cpp`:

```bash
g++ -std=c++20 E-Market.cpp -o order_matcher
```

If the source file is named `E - Market.cpp`:

```bash
g++ -std=c++20 "E - Market.cpp" -o order_matcher
```

### Windows

```bash
g++ -std=gnu++20 "E - Market.cpp" -o order_matcher.exe
```

## Running the Program

### Linux and macOS

```bash
./order_matcher
```

### Windows

```bash
order_matcher.exe
```

## Example Workflow

```text
1. Add a product
2. Enter the product ID, name, price, and stock
3. Search for the product using its name prefix
4. Place a Prime or Standard order
5. Process the next order
6. View the updated stock
7. Check cache statistics
```

## Time Complexity

Let:

- `L` be the length of a product name or search prefix
- `P` be the number of products
- `R` be the number of products returned by a prefix search
- `N` be the number of pending orders

| Operation | Time Complexity |
|---|---:|
| Add product to hash map | Average `O(1)` |
| Insert product name into Trie | `O(L)` |
| Search product by ID | Average `O(1)` |
| Search products by prefix | `O(L + R)` |
| Collect Trie search results | `O(R)` |
| Place an order | `O(log N)` |
| Process the next order | `O(log N)` |
| Reduce product stock | `O(1)` |
| LRU cache lookup | Average `O(1)` |
| LRU cache insertion | Average `O(1)` |
| Display cache statistics | `O(1)` |

## Space Complexity

| Component | Space Complexity |
|---|---:|
| Product hash map | `O(P)` |
| Trie | `O(T)` |
| Pending orders | `O(N)` |
| LRU cache | `O(C)` |
| Overall system | `O(P + T + N + C)` |

Where:

- `P` is the number of products
- `T` is the total number of characters in all product names
- `N` is the number of pending orders
- `C` is the cache capacity

The current cache capacity is three products.

## Project Structure

```text
.
├── E-Market.cpp
├── README.md
└── .gitignore
```

If your actual source filename contains spaces, use this structure instead:

```text
.
├── E - Market.cpp
├── README.md
└── .gitignore
```

## Object-Oriented Design

The project is divided into several classes:

### Product

Stores product information and manages stock reduction.

### Trie

Supports product-name insertion and prefix-based searching.

### LRUCache

Stores recently accessed products and removes the least recently used item when the cache is full.

### Order

Represents a customer order, including its ID, product ID, quantity, type, and arrival sequence.

### InventoryManager

Coordinates products, orders, Trie searches, cache operations, and stock updates.

## Order Processing Logic

Prime orders have a higher priority than Standard orders.

For orders with the same priority, the order that was placed first is processed first.

Example:

```text
Order 1: Standard
Order 2: Prime
Order 3: Standard
Order 4: Prime
```

The processing order will be:

```text
Order 2
Order 4
Order 1
Order 3
```

## Input Validation

The program handles the following cases:

- Duplicate product IDs
- Products that do not exist
- Non-positive order quantities
- Orders with insufficient stock
- Empty order queues
- Invalid menu options
- Invalid or incomplete input

## Limitations

- Data is stored only in memory.
- Products and orders are lost when the program exits.
- There is no database or file-based storage.
- The cache capacity is fixed at three products.
- Product names are searched with case-sensitive matching.
- The program is currently controlled through a command-line interface.
- There are no automated unit tests yet.

## Future Improvements

- Add file-based data persistence
- Add database support
- Add product update and delete operations
- Make the cache capacity configurable
- Add case-insensitive product searching
- Add automated unit and integration tests
- Improve input validation
- Add user accounts and authentication
- Add order cancellation
- Add order history
- Add a graphical or web interface
- Separate classes into `.hpp` and `.cpp` files

## Learning Objectives

This project helps demonstrate:

- Object-oriented programming in C++
- Generic programming using templates
- Trie-based prefix searching
- Priority queue ordering
- LRU cache implementation
- Hash-map-based lookup
- Smart pointer memory management
- Custom comparators
- Time and space complexity analysis
- Basic inventory and order-management logic

## License

This project is available for educational and personal use.

You may modify and improve it as needed.
