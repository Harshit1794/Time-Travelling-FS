#include "DataStructures.hpp"
    

void HashMap::put(int key, TreeNode* node) {
    int idx = hash(key);  
    HashMapEntry* entry = new HashMapEntry(key, node);
    entry->next = table[idx];           
    table[idx] = entry;   
}

TreeNode* HashMap::get(int key) {       
    int idx = hash(key);
    HashMapEntry* curr = table[idx];
    while (curr) {  
        if (curr->key == key) return curr->value;
        curr = curr->next;
    }        
    return nullptr;     
}

  


void MaxHeap::heapifyUp(int i) {
    while (i > 0 && arr[(i - 1) / 2].metric < arr[i].metric) {
        swap(arr[i], arr[(i - 1) / 2]);     
        i = (i - 1) / 2;                
        }
}   

void MaxHeap::heapifyDown(int i) {
    int largest = i;    
    int l = 2 * i + 1, r = 2 * i + 2;
    if (l < arr.size() && arr[l].metric > arr[largest].metric) largest = l;     
    if (r < arr.size() && arr[r].metric > arr[largest].metric) largest = r;     
    if (largest != i) {     
        swap(arr[i], arr[largest]);
        heapifyDown(largest);
    }
}








void MaxHeap::insert(HeapNode node) {
    arr.push_back(node);
    heapifyUp(arr.size() - 1);      
}

vector<HeapNode> MaxHeap::topK(int k) {
    vector<HeapNode> result;
    for (int i = 0; i < min(k, (int)arr.size()); i++) {
        result.push_back(arr[i]);       
    }   
    return result;
}
