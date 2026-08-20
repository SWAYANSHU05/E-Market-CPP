# C++ Order Matcher

A console-based inventory and order management system written in modern C++.

This project demonstrates how multiple data structures can work together to manage products, search inventory efficiently, process priority orders, and cache frequently accessed products.

## Features

- Add products with ID, name, price, and stock
- Search products by name prefix using a Trie
- Display product information by ID
- Place Prime and Standard orders
- Process Prime orders before Standard orders
- Preserve order arrival order within the same priority
- Manage product stock after successful orders
- Cache recently accessed products using an LRU cache
- Display cache size, hits, and misses

## Data Structures Used

### Trie

Used for efficient product-name prefix searching.

### Priority Queue

Used to process Prime orders before Standard orders.

### LRU Cache

Used to store recently accessed products and reduce repeated lookups.

### Hash Maps

Used for fast product and cache lookups.

## Requirements

- C++20-compatible compiler
- GCC, Clang, or MSVC

## Compilation

Using GCC:

```bash
g++ -std=c++20 "E - Market.cpp" -o order_matcher
