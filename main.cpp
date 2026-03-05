#include <ctime>
#include <iostream>
#include <ostream>
#include <string>
#include <unordered_map>

template <typename K, typename V> struct Node {
    Node *next = nullptr;
    Node *prev = nullptr;
    K key;
    V value;

    Node(K key, V value) : key(key), value(value) {}
};

template <typename K, typename V> class LRUCache {
  private:
    int capacity;
    int count;
    Node<K, V> *left, *right;
    std::unordered_map<K, Node<K, V> *> cache;

    void remove(Node<K, V> *node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insert(Node<K, V> *node) {
        right->prev->next = node;
        node->prev = right->prev;
        node->next = right;
        right->prev = node;
    }

  public:
    LRUCache<K, V>(int cap) : capacity(cap) {
        left = new Node<K, V>(K(), V());
        right = new Node<K, V>(K(), V());
        left->next = right;
        right->prev = left;
    }

    ~LRUCache() {
        Node<K, V> *curr = left->next;
        while (curr != right) {
            Node<K, V> *next = curr->next;
            delete curr;
            curr = next;
        }

        delete left;
        delete right;
    }

    V get(K key) {
        if (cache.find(key) == cache.end()) {
            return NULL;
        }
        Node<K, V> *node = cache[key];
        remove(node);
        insert(node);
        return node->value;
    }

    V put(K key, V value) {
        if (cache.find(key) != cache.end()) {
            remove(cache[key]);
            delete cache[key];
        }
        if (cache.size() >= capacity) {
            Node<K, V> *lru = left->next;
            remove(lru);
            cache.erase(lru->key);
            delete lru;
        }
        Node<K, V> *newNode = new Node<K, V>(key, value);
        insert(newNode);
        cache[key] = newNode;

        return newNode->value;
    }

    void print() {
        for (auto it = cache.begin(); it != cache.end(); it++) {
            std::cout << "k: " << it->first << " v: " << it->second->value
                      << std::endl;
        }
    }
};

int main() {
    LRUCache<int, std::string> cache = LRUCache<int, std::string>(5);
    cache.put(1, "hello");
    cache.put(2, "hi");
    cache.put(3, "my man");
    cache.put(4, "sup");
    cache.put(5, "const");
    cache.put(6, "static");
    cache.put(7, "lll");

    cache.print();
}
