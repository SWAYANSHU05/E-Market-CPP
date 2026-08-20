#include <bits/stdc++.h>
using namespace std;

class Product {
private:
    string id_;
    string name_;
    double price_;
    int stock_;

public:
    Product(string id, string name, double price, int stock)
        : id_(move(id)), name_(move(name)), price_(price), stock_(stock) {}

    const string& id() const { return id_; }
    const string& name() const { return name_; }
    double price() const { return price_; }
    int stock() const { return stock_; }

    bool reduceStock(int quantity) {
        if (quantity <= 0 || quantity > stock_) {
            return false;
        }

        stock_ -= quantity;
        return true;
    }

    void print() const {
        cout << "ID: " << id_
             << " | Name: " << name_
             << " | Price: $" << fixed << setprecision(2) << price_
             << " | Stock: " << stock_ << '\n';
    }
};

class Trie {
private:
    struct Node {
        unordered_map<char, unique_ptr<Node>> children;
        vector<string> productIds;
    };

    unique_ptr<Node> root_ = make_unique<Node>();

    void collect(const Node* node, vector<string>& result) const {
        for (const string& id : node->productIds) {
            result.push_back(id);
        }

        for (const auto& [character, child] : node->children) {
            collect(child.get(), result);
        }
    }

public:
    void insert(const string& name, const string& productId) {
        Node* current = root_.get();

        for (char character : name) {
            auto& next = current->children[character];

            if (!next) {
                next = make_unique<Node>();
            }

            current = next.get();
        }

        current->productIds.push_back(productId);
    }

    vector<string> autocomplete(const string& prefix) const {
        const Node* current = root_.get();

        for (char character : prefix) {
            auto it = current->children.find(character);

            if (it == current->children.end()) {
                return {};
            }

            current = it->second.get();
        }

        vector<string> result;
        collect(current, result);
        return result;
    }
};

template <typename Key, typename Value>
class LRUCache {
private:
    using Entry = pair<Key, Value>;

    size_t capacity_;
    list<Entry> items_;
    unordered_map<Key, typename list<Entry>::iterator> lookup_;

public:
    explicit LRUCache(size_t capacity)
        : capacity_(capacity) {}

    bool get(const Key& key, Value& value) {
        auto it = lookup_.find(key);

        if (it == lookup_.end()) {
            return false;
        }

        items_.splice(items_.begin(), items_, it->second);
        value = it->second->second;
        return true;
    }

    void put(const Key& key, const Value& value) {
        auto it = lookup_.find(key);

        if (it != lookup_.end()) {
            it->second->second = value;
            items_.splice(items_.begin(), items_, it->second);
            return;
        }

        items_.emplace_front(key, value);
        lookup_[key] = items_.begin();

        if (items_.size() > capacity_) {
            auto last = prev(items_.end());
            lookup_.erase(last->first);
            items_.pop_back();
        }
    }

    size_t size() const {
        return items_.size();
    }
};

enum class OrderType {
    Standard,
    Prime
};

class Order {
private:
    int orderId_;
    string productId_;
    int quantity_;
    OrderType type_;
    long long sequence_;

public:
    Order(int orderId,
          string productId,
          int quantity,
          OrderType type,
          long long sequence)
        : orderId_(orderId),
          productId_(move(productId)),
          quantity_(quantity),
          type_(type),
          sequence_(sequence) {}

    int id() const { return orderId_; }
    const string& productId() const { return productId_; }
    int quantity() const { return quantity_; }
    OrderType type() const { return type_; }

    int priority() const {
        return type_ == OrderType::Prime ? 2 : 1;
    }

    long long sequence() const {
        return sequence_;
    }
};

struct OrderComparator {
    bool operator()(const Order& first, const Order& second) const {
        if (first.priority() != second.priority()) {
            return first.priority() < second.priority();
        }

        return first.sequence() > second.sequence();
    }
};

class InventoryManager {
private:
    unordered_map<string, shared_ptr<Product>> products_;
    Trie trie_;

    priority_queue<Order, vector<Order>, OrderComparator> orders_;

    LRUCache<string, shared_ptr<Product>> cache_{3};

    int nextOrderId_ = 1;
    long long nextSequence_ = 0;
    int cacheHits_ = 0;
    int cacheMisses_ = 0;

public:
    bool addProduct(const string& id,
                    const string& name,
                    double price,
                    int stock) {
        if (products_.count(id) > 0) {
            return false;
        }

        auto product = make_shared<Product>(
            id,
            name,
            price,
            stock
        );

        products_[id] = product;
        trie_.insert(name, id);

        return true;
    }

    shared_ptr<Product> getProduct(const string& id) {
        shared_ptr<Product> product;

        if (cache_.get(id, product)) {
            ++cacheHits_;
            return product;
        }

        ++cacheMisses_;

        auto it = products_.find(id);

        if (it == products_.end()) {
            return nullptr;
        }

        cache_.put(id, it->second);
        return it->second;
    }

    void searchProducts(const string& prefix) {
        vector<string> productIds = trie_.autocomplete(prefix);

        if (productIds.empty()) {
            cout << "No products found.\n";
            return;
        }

        cout << "\nSearch results:\n";

        for (const string& id : productIds) {
            auto product = getProduct(id);

            if (product) {
                product->print();
            }
        }
    }

    void placeOrder(const string& productId,
                    int quantity,
                    OrderType type) {
        if (!products_.count(productId)) {
            cout << "Product not found.\n";
            return;
        }

        if (quantity <= 0) {
            cout << "Quantity must be positive.\n";
            return;
        }

        orders_.emplace(
            nextOrderId_++,
            productId,
            quantity,
            type,
            nextSequence_++
        );

        cout << "Order placed successfully.\n";
    }

    void processNextOrder() {
        if (orders_.empty()) {
            cout << "No pending orders.\n";
            return;
        }

        Order order = orders_.top();
        orders_.pop();

        auto product = getProduct(order.productId());

        if (!product) {
            cout << "Order failed: product no longer exists.\n";
            return;
        }

        if (!product->reduceStock(order.quantity())) {
            cout << "Order #" << order.id()
                 << " failed: insufficient stock.\n";
            return;
        }

        cout << "Processed Order #" << order.id()
             << " ("
             << (order.type() == OrderType::Prime ? "Prime" : "Standard")
             << ") for "
             << order.quantity()
             << " x "
             << product->name()
             << '\n';
    }

    void showProduct(const string& id) {
        auto product = getProduct(id);

        if (!product) {
            cout << "Product not found.\n";
            return;
        }

        product->print();
    }

    void showCacheStats() const {
        cout << "Cache size: " << cache_.size() << '\n'
             << "Cache hits: " << cacheHits_ << '\n'
             << "Cache misses: " << cacheMisses_ << '\n';
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(&cout);

    InventoryManager inventory;

    while (true) {
        cout << "\n========== Order Matcher ==========\n"
             << "1. Add product\n"
             << "2. Search products by prefix\n"
             << "3. Show product by ID\n"
             << "4. Place Prime order\n"
             << "5. Place Standard order\n"
             << "6. Process next order\n"
             << "7. Show cache statistics\n"
             << "0. Exit\n"
             << "Choose an option: "
             << flush;

        int choice;
        cin >> choice;

        if (!cin) {
            cout << "\nInvalid input. Exiting.\n";
            break;
        }

        if (choice == 0) {
            cout << "Exiting...\n";
            break;
        }

        if (choice == 1) {
            string id;
            string name;
            double price;
            int stock;

            cout << "Product ID: ";
            cin >> id;

            cout << "Product name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, name);

            cout << "Price: ";
            cin >> price;

            cout << "Stock: ";
            cin >> stock;

            if (inventory.addProduct(id, name, price, stock)) {
                cout << "Product added.\n";
            } else {
                cout << "Product ID already exists.\n";
            }
        } else if (choice == 2) {
            string prefix;

            cout << "Search prefix: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, prefix);

            inventory.searchProducts(prefix);
        } else if (choice == 3) {
            string id;

            cout << "Product ID: ";
            cin >> id;

            inventory.showProduct(id);
        } else if (choice == 4 || choice == 5) {
            string productId;
            int quantity;

            cout << "Product ID: ";
            cin >> productId;

            cout << "Quantity: ";
            cin >> quantity;

            inventory.placeOrder(
                productId,
                quantity,
                choice == 4 ? OrderType::Prime : OrderType::Standard
            );
        } else if (choice == 6) {
            inventory.processNextOrder();
        } else if (choice == 7) {
            inventory.showCacheStats();
        } else {
            cout << "Invalid option.\n";
        }
    }

    return 0;
}