#ifndef DATA_STRUCTURES_HPP
#define DATA_STRUCTURES_HPP

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

// ---------------------------------- Tree node
struct TreeNode {
    int version_id;     
    string content;  
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp;   
    TreeNode* parent;
    vector<TreeNode*> children;

    TreeNode(int id, string text = "", string msg = ""){ //: version_id(id), content(text), message(msg), parent(nullptr) 
        created_timestamp = time(nullptr);
        version_id = id;  
        content = text;                 
        message = msg;
        parent = nullptr;       
        snapshot_timestamp = 0;
    }
};      



// ----------------------------------HashMap

struct HashMapEntry {
    int key;    
    TreeNode* value;
    HashMapEntry* next;
    HashMapEntry(int k, TreeNode* v) { key = k; value = v; next = nullptr;}     
};

class HashMap {
private:
    vector<HashMapEntry*> table;
    int capacity;
    int hash(int key) { return key % capacity; }

public:
    HashMap(int cap = 200) : capacity(cap) {
        table.resize(capacity, nullptr);
    }

    void put(int key, TreeNode* node);
    TreeNode* get(int key);
};

// ----------------------------------  Heap (analytics one) 
struct HeapNode {
    string filename;
    int metric;     
};

class MaxHeap {
private:    
    vector<HeapNode> arr;
    void heapifyUp(int i);
    void heapifyDown(int i);

public: 
    void insert(HeapNode node);
    vector<HeapNode> topK(int k);
        
};

#endif
