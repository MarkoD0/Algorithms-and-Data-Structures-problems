#include <iostream>
#include <fstream>
#include <iomanip>  //for decimals
using namespace std;


struct Record {
    struct VALUE {
        long long int b_id, c_id;
        string name;
        int tax_st;
        double bal;

        VALUE(long long int b_id = 0, long long int c_id = 0, string name = "", int tax_st = 0, double bal = 0)
            :b_id(b_id), c_id(c_id), name(name), tax_st(tax_st), bal(bal) {}
    };

    long long int id;
    VALUE value;
};


enum {
    T_INTERNAL,
    T_LEAF
};


template<typename T>
class Stack {
    struct Elem {
        T data;
        Elem* next;
        Elem(T data) : data(data), next(nullptr) {}
    };

    Elem* head = nullptr;
public:
    Stack() {}

    ~Stack() {
        while (!empty())
            pop();
    }

    void push(T t) {
        Elem* elem = new Elem(t);
        if (head == nullptr) {
            head = elem;
        }
        else {
            elem->next = head;
            head = elem;
        }
    }

    T pop() {
        if (head == nullptr)
            throw "Stack is empty!";
        Elem* elem = head;
        head = head->next;
        T result = elem->data;
        delete elem;
        return result;
    }

    bool empty() {
        return head == nullptr;
    }
};


class List {
    class Elem {
        Elem* prev;
        Elem* next;
    };
    Elem* head;
    Elem* tail;
};


template<typename K, typename V>
struct Node {

    int type;
    int order;
    int count;
    K* keys;
    void** ptrs;
    Node<K, V>* parent;

    Node(int order, int type)
        : type(type), order(order), count(0), parent(nullptr) {
        keys = new K[order - 1];
        ptrs = new void* [order];
    }

    ~Node() {
        delete[] keys;
        delete[] ptrs;
    }

    void print(ostream& os, int depth = 0) const {
        // Shift 
        for (int i = 0; i < depth; i++) {
            os << "       ";
        }
        // Print
        if (type == T_LEAF) {
            // Print leaf
            //os << "count = " << count << ": ";
            for (int i = 0; i < count; i++) {
                os << "\x1B[32m" << keys[i] << "\033[0m" << ' ';
            }
            os << endl;
        }
        else if (type == T_INTERNAL) {
            // Print internal
            //os << "count = " << count << ": ";
            for (int i = 0; i < count; i++) {
                os << "\x1B[33m" << keys[i] << "\033[0m" << ' ';
            }
            os << endl;

            // Print children
            for (int i = 0; i <= count; i++) {
                Node<K, V>* child = (Node<K, V>*) ptrs[i];
                child->print(os, depth + 1);
            }
        }
    }

    void preorder_print(ostream& os) {
        struct NodeAndDepth {
            Node* node;
            int depth;
        };
        Stack<NodeAndDepth> stack;
        stack.push({ this, 0 });
        while (!stack.empty()) {
            // Pop element
            NodeAndDepth nad = stack.pop();
            int depth = nad.depth;
            Node* node = nad.node;

            if (node == nullptr) {
                cout << "Null node!!" << flush << endl;
                continue;
            }

            // Shift
            for (int i = 0; i < depth; i++) {
                os << "       ";
            }

            // Print node
            if (node->type == T_LEAF) {
                // Print leaf
                //os << count = node->count << ": ";
                for (int i = 0; i < node->count; i++) {
                    os << "\x1B[32m" << node->keys[i] << "\033[0m" << ' ';
                }
                os << endl;
            }
            else if (node->type == T_INTERNAL) {
                // Print internal
                //os << "count = " << node->count << ": ";
                for (int i = 0; i < node->count; i++) {
                    os << "\x1B[33m" << node->keys[i] << "\033[0m" << ' ';
                }
                os << endl;
            }

            // If node is internal print children 
            if (node->type == T_INTERNAL) {
                for (int i = 0; i <= node->count; i++) {
                    Node<K, V>* child = (Node<K, V>*) node->ptrs[i];
                    stack.push({ child, depth + 1 });
                }
            }
        }
    }
    Node* next() {
        return (Node*)ptrs[order];
    }
};


template<typename K, typename V>
class BP_Tree {
public:
    Node<K, V>* root;
    int order;

public:
    // Constructor
    BP_Tree(int order)
        : order(order), root(nullptr) {}

    ~BP_Tree() {
        // Preorder deletion
        Stack<Node<K, V>*> stack;
        stack.push(root);
        while (!stack.empty()) {
            // Pop node
            Node<K, V>* node = stack.pop();

            if (node->type == T_INTERNAL) {
                // Push children to the stack
                for (int i = node->count; i >= 0; i--) {
                    stack.push((Node<K, V>*) node->ptrs[i]);
                }
            }
            else if (node->type == T_LEAF) {
                // Destroy values
                for (int i = 0; i < node->count; i++) {
                    delete (V*)node->ptrs[i];
                }
            }
            delete node;
        }
    }

    /////---------- INSERT ----------/////
    void insert(K key, V val) {
        // First value 
        if (root == nullptr) {
            Node<K, V>* node = new Node<K, V>(order, T_LEAF);
            node->keys[0] = key;
            node->ptrs[0] = new V{ val };
            node->count += 1;
            root = node;
            return;
        }

        // Find leaf
        int i, j, index;
        K middle_key;
        Node<K, V>* leaf = root, * left = nullptr, * right = nullptr;
        while (leaf->type != T_LEAF) {
            for (index = 0; index < leaf->count; index++) {
                if (key <= leaf->keys[index])
                    break;
            }
            leaf = (Node<K, V>*)leaf->ptrs[index];
        }

        // Find index where to insert
        for (index = 0; index < leaf->count; index++) {
            if (key < leaf->keys[index])
                break;
        }

        
        ///*  LEAF INSERT  *///        
        if (leaf->count < order - 1) {
            // Shift keys and values
            for (i = leaf->count - 1; i >= index; i--) {
                leaf->keys[i + 1] = leaf->keys[i];
                leaf->ptrs[i + 1] = leaf->ptrs[i];
            }

            // Insert into position
            leaf->keys[index] = key;
            leaf->ptrs[index] = new V{ val };
            leaf->count += 1;
            leaf->ptrs[order - 1] = nullptr;
        }
        else {
            // Create temporary values
            K* tmp_keys = new K[order];
            void** tmp_ptrs = new void* [order + 1];
            for (i = 0, j = 0; i < order; i++) {
                if (i == index) {
                    tmp_keys[i] = key;
                    tmp_ptrs[i] = new V{ val };
                }
                else {
                    tmp_keys[i] = leaf->keys[j];
                    tmp_ptrs[i] = leaf->ptrs[j];
                    j++;
                }
            }

            // Populate left
            int half = order / 2;
            leaf->count = 0;
            for (i = 0; i < order - 1; i++) {
                if (i < half) {
                    leaf->keys[i] = tmp_keys[i];
                    leaf->ptrs[i] = tmp_ptrs[i];
                    leaf->count += 1;
                }
                else {
                    leaf->keys[i] = 0;
                    leaf->ptrs[i] = nullptr;
                }
            }

            // Populate right
            Node<K, V>* other_leaf = new Node<K, V>(order, T_LEAF);
            other_leaf->parent = leaf->parent;
            for (i = half, j = 0; i < order; i++, j++) {
                other_leaf->keys[j] = tmp_keys[i];
                other_leaf->ptrs[j] = tmp_ptrs[i];
                other_leaf->count += 1;
            }

            // Link left and right
            other_leaf->ptrs[i - 1] = leaf->ptrs[i - 1];
            leaf->ptrs[i - 1] = other_leaf;

            // Tell parent to link us
            middle_key = leaf->keys[leaf->count - 1];
            left = leaf;
            right = other_leaf;

            // Free memory
            delete[] tmp_keys;
            delete[] tmp_ptrs;
        }

        ///*  INTERNAL INSERT  *///
        while (left && right) {
            Node<K, V>* parent = left->parent;
            if (parent == nullptr) {
                parent = new Node<K, V>(order, T_INTERNAL);
                parent->keys[0] = middle_key;
                parent->ptrs[0] = left;
                parent->ptrs[1] = right;
                parent->count += 1;
                left->parent = parent;
                right->parent = parent;
                root = parent;
                return;
            }
            else {
                // Find insert index;
                for (index = 0; index < parent->count; index++) {
                    if (key < parent->keys[index]) {
                        break;
                    }
                }

                // Insert middle_key into parent
                if (parent->count < order - 1) {
                    // Shift values
                    for (i = parent->count - 1; i >= index; i--) {
                        parent->keys[i + 1] = parent->keys[i];
                        parent->ptrs[i + 2] = parent->ptrs[i + 1];
                    }
                    //  Insert into index
                    parent->keys[index] = middle_key;
                    parent->ptrs[index + 1] = right;
                    parent->count += 1;
                    return;
                }
                else {
                    // Create temporary values
                    K* tmp_keys = new K[order];
                    void** tmp_ptrs = new void* [order + 1];

                    // Fill temporary values
                    // Copy keys into temporary
                    for (i = 0, j = 0; i < order; i++) {
                        if (i == index) {
                            tmp_keys[i] = middle_key;
                        }
                        else {
                            tmp_keys[i] = parent->keys[j];
                            j += 1;
                        }
                    }

                    // Copy ptrs into temporary
                    for (i = 0, j = 0; i < order + 1; i++) {
                        if (i == index + 1) {
                            tmp_ptrs[i] = right;
                        }
                        else {
                            tmp_ptrs[i] = parent->ptrs[j];
                            j += 1;
                        }
                    }

                    // Populate left
                    int half = order / 2;
                    parent->count = 0;
                    for (i = 0; i < half; i++) {
                        parent->keys[i] = tmp_keys[i];
                        parent->ptrs[i] = tmp_ptrs[i];
                        parent->count += 1;
                    }
                    parent->ptrs[i] = tmp_ptrs[i];

                    // Send middle key up
                    middle_key = tmp_keys[i];

                    // Populate right
                    Node<K, V>* other_parent = new Node<K, V>(order, T_INTERNAL);
                    other_parent->parent = parent->parent;
                    for (i++, j = 0; i < order; i++, j++) {
                        // Copy values
                        other_parent->keys[j] = tmp_keys[i];
                        other_parent->ptrs[j] = tmp_ptrs[i];
                        other_parent->count += 1;

                        // Fix parent
                        Node<K, V>* child = (Node<K, V>*)other_parent->ptrs[j];
                        child->parent = other_parent;
                    }

                    // Last ptrs and fix parent
                    other_parent->ptrs[j] = tmp_ptrs[i];
                    Node<K, V>* child = (Node<K, V>*)other_parent->ptrs[j];
                    child->parent = other_parent;

                    // Send 
                    left = parent;
                    right = other_parent;

                    // Free memory
                    delete[] tmp_keys;
                    delete[] tmp_ptrs;
                }
            }
        }
    }

    /////---------- REMOVE ----------/////
    void remove(K key) {
        // Exit if no elements
        if (root == nullptr)
            return;
        int i, j, index;

        // Find leaf
        Node<K, V>* leaf = root;
        while (leaf->type != T_LEAF) {
            for (index = 0; index < leaf->count; index++) {
                if (key <= leaf->keys[index])
                    break;
            }
            leaf = (Node<K, V>*)leaf->ptrs[index];
        }

        // Find index to remove
        for (index = 0; index < leaf->count; index++) {
            if (leaf->keys[index] == key)
                break;
        }
        if (index == leaf->count)
            return;

        ///*  LEAF REMOVE  *///      
        // Shift values
        for (i = index; i < leaf->count - 1; i++) {
            leaf->keys[i] = leaf->keys[i + 1];
            leaf->ptrs[i] = leaf->ptrs[i + 1];
        }
        leaf->keys[i] = 0;
        leaf->ptrs[i] = nullptr;
        leaf->count -= 1;

        // If root or no data left in root, destroy root and return
        if (leaf == root) {
            if (leaf->count == 0) {
                delete root;
                root = nullptr;
            }
            return;
        }

        // Distribution or Coalescing
        // Find left, right and aprent index
        bool parent_delete = false; 
        // Tell parent to update key at parent_index
        int parent_index = -1;
        Node<K, V>* left = nullptr, * right = nullptr, * parent = leaf->parent;
        if (parent->ptrs[0] == leaf) {
            index = 0;
            parent_index = 0;
            left = leaf;
            right = (Node<K, V>*)parent->ptrs[1];
        }
        else {
            for (i = 1; i <= parent->count; i++) {
                if (parent->ptrs[i] == leaf) {
                    break;
                }
            }
            index = i - 1;
            parent_index = i;
            left = (Node<K, V>*)parent->ptrs[i - 1];
            right = leaf;
        }

        // Fix leaf structure if necessary (coalesce or distribute)
        if (leaf->count < order / 2) {
            if (left->count + right->count <= order - 1) {
                // Leaf coalescing
                for (i = left->count, j = 0; j < right->count; i++, j++) {
                    // Copy to left
                    left->keys[i] = right->keys[j];
                    left->ptrs[i] = right->ptrs[j];
                    left->count += 1;

                    // Reset right
                    right->keys[j] = 0;
                    right->ptrs[j] = nullptr;
                }

                // Re-link
                left->ptrs[order - 1] = right->ptrs[order - 1];
                right->ptrs[order - 1] = nullptr;

                // Delete right
                delete right;

                // Tell parent to delete the key instead of updating it
                parent_delete = true;
                if (parent_index > 0)
                    parent_index -= 1;
            }
            else {
                // Distribution
                if (left == leaf) {
                    // Leaf distribution first
                    // Append first from right to left 
                    left->keys[left->count] = right->keys[0];
                    left->ptrs[left->count] = right->ptrs[0];
                    left->count += 1;

                    // Remove first from right
                    for (i = 0; i < right->count - 1; i++) {
                        right->keys[i] = right->keys[i + 1];
                        right->ptrs[i] = right->ptrs[i + 1];
                    }
                    right->keys[i] = 0;
                    right->ptrs[i] = nullptr;
                    right->count -= 1;

                    // Update parent key
                    parent->keys[0] = left->keys[left->count - 1];

                    // Tell parent to update its key
                    parent_delete = false;
                }
                else {
                    // Leaf distribution other
                    // Expand right and prepend last from left
                    for (i = right->count; i > 0; i--) {
                        right->keys[i] = right->keys[i - 1];
                        right->ptrs[i] = right->ptrs[i - 1];
                    }
                    right->keys[0] = left->keys[left->count - 1];
                    right->ptrs[0] = left->ptrs[left->count - 1];
                    right->count += 1;

                    // Delete last from left
                    left->keys[left->count - 1] = 0;
                    left->ptrs[left->count - 1] = nullptr;
                    left->count -= 1;

                    // Update parent key
                    parent->keys[index] = left->keys[left->count - 1];

                    // Tell parent to update its key, not delete it
                    parent_delete = false;
                }
            }
        }

        ///*  INTERNAL REMOVE  *///      
        // parent, parent_index, parent_delete
        while (parent) {
            int grand_parent_index = -1;
            Node<K, V>* left_parent = nullptr,
                * right_parent = nullptr,
                * grand_parent = parent->parent;

            // Find left_parent and right_parent and grand_parent_index
            if (grand_parent) {
                if (grand_parent->ptrs[0] == parent) {
                    grand_parent_index = 0;
                    left_parent = parent;
                    right_parent = (Node<K, V>*) grand_parent->ptrs[1];
                }
                else {
                    for (i = 1; i <= grand_parent->count; i++) {
                        if (grand_parent->ptrs[i] == parent)
                            break;
                    }
                    grand_parent_index = i - 1;
                    left_parent = (Node<K, V>*)grand_parent->ptrs[i - 1];
                    right_parent = parent;
                }
            }

            // Check if key at "parent_index" should be updated or deleted
            if (parent_delete) {
                // Delete key on parent_index
                // Parent deletion
                for (i = parent_index; i < parent->count - 1; i++) {
                    parent->keys[i + 0] = parent->keys[i + 1];
                    parent->ptrs[i + 1] = parent->ptrs[i + 2];
                }
                parent->keys[i] = 0;
                parent->ptrs[i + 1] = nullptr;
                parent->count -= 1;
            }
            // Fix key on parent_index by finding the leaf with that key
            // (the most right key when going to the left poitner)
            Node<K, V>* leaf = (Node<K, V>*)parent->ptrs[parent_index];
            while (leaf->type != T_LEAF) {
                leaf = (Node<K, V>*)leaf->ptrs[leaf->count];
            }
            parent->keys[parent_index] = leaf->keys[leaf->count - 1];

            if (!parent_delete) {
                // Continue to next parent above
                parent_delete = false;
                parent = grand_parent;
                parent_index = grand_parent_index;
                continue;
            }

            // If parent is root
            if (parent == root) {
                if (parent->count == 0) {
                    // If no more elements, make the left pointer the new root
                    root = (Node<K, V>*)parent->ptrs[0];
                    root->parent = nullptr;
                    delete parent;
                }
                return;
            }

            if (parent->count >= (order - 1) / 2) {
                // Enough nodes
                parent = grand_parent;
                parent_index = grand_parent_index;
                parent_delete = false;
            }
            else {
                // Fix grandparent_index key before coalescing or distribution redistribution 
                Node<K, V>* leaf = (Node<K, V>*)grand_parent->ptrs[grand_parent_index];
                while (leaf->type != T_LEAF) {
                    leaf = (Node<K, V>*)leaf->ptrs[leaf->count];
                }
                grand_parent->keys[grand_parent_index] = leaf->keys[leaf->count - 1];

                // Check if coalescing
                if (left_parent->count + right_parent->count <= order - 2) {
					
                    // Coalesce
                    // Parent coalescing
                    // Append to left from parent
                    left_parent->keys[left_parent->count] = grand_parent->keys[grand_parent_index];
                    left_parent->count += 1;

                    for (i = left_parent->count, j = 0; j < right_parent->count; i++, j++) {
                        // Copy from right to left
                        left_parent->keys[i] = right_parent->keys[j];
                        left_parent->ptrs[i] = right_parent->ptrs[j];
                        left_parent->count += 1;

                        // Reset right
                        right_parent->keys[j] = 0;
                        right_parent->ptrs[j] = nullptr;

                        // Fix child's parent
                        Node<K, V>* child = (Node<K, V>*)left_parent->ptrs[i];
                        child->parent = left_parent;
                    }
                    left_parent->ptrs[i] = right_parent->ptrs[j];
                    Node<K, V>* child = (Node<K, V>*)left_parent->ptrs[i];
                    child->parent = left_parent;
                    right_parent->keys[j] = 0;
                    right_parent->ptrs[j] = nullptr;

                    // Go up the level
                    parent = grand_parent;
                    parent_index = grand_parent_index;
                    parent_delete = true;

                    // Free memory
                    delete right_parent;
                }
                else {

                    // Distribute
                    if (left_parent == parent) {
                        // Parent distribution first
                        // Append to left
                        left_parent->keys[left_parent->count] = grand_parent->keys[0];
                        left_parent->ptrs[left_parent->count + 1] = right_parent->ptrs[0];
                        left_parent->count += 1;

                        // Fix child's parent
                        Node<K, V>* child = (Node<K, V>*)right_parent->ptrs[0];
                        child->parent = left_parent;

                        // Set grand parent key
                        grand_parent->keys[0] = right_parent->keys[0];

                        // Shift right keys
                        for (i = 0; i < right_parent->count - 1; i++) {
                            right_parent->keys[i] = right_parent->keys[i + 1];
                            right_parent->ptrs[i] = right_parent->ptrs[i + 1];
                        }
                        right_parent->keys[i] = 0;
                        right_parent->ptrs[i] = right_parent->ptrs[i + 1];
                        right_parent->count -= 1;
                    }
                    else {
                        // Parent distribution others
                        // Set last pointer
                        right_parent->ptrs[right_parent->count + 1] =
                            right_parent->ptrs[right_parent->count];

                        // Shift values
                        for (i = right_parent->count; i >= 0; i--) {
                            right_parent->keys[i] = right_parent->keys[i - 1];
                            right_parent->ptrs[i] = right_parent->ptrs[i - 1];
                        }
                        right_parent->keys[0] = grand_parent->keys[grand_parent_index];
                        right_parent->ptrs[0] = left_parent->ptrs[left_parent->count];
                        right_parent->count += 1;

                        // Fix child's parent
                        Node<K, V>* child = (Node<K, V>*)right_parent->ptrs[0];
                        child->parent = right_parent;


                        // Set parent's key
                        grand_parent->keys[grand_parent_index]
                            = left_parent->keys[left_parent->count - 1];

                        // Delete last from left
                        left_parent->keys[left_parent->count - 1] = 0;
                        left_parent->ptrs[left_parent->count] = nullptr;
                        left_parent->count -= 1;
                    }

                    // Go up the level
                    parent = grand_parent;
                    parent_index = grand_parent_index;
                    parent_delete = false;
                }
            }
        }
    }

	// Search for a key
    V* search(K key) {
        int index;
        // Find leaf
        Node<K, V>* leaf = root;
        if (root == nullptr) {
            cout << endl << "Morate napraviti stablo!";
            return nullptr;
        }
        while (leaf->type != T_LEAF) {
            for (index = 0; index < leaf->count; index++) {
                if (key <= leaf->keys[index])
                    break;
            }
            leaf = (Node<K, V>*)leaf->ptrs[index];
        }

        // Find value in leaf
        for (int i = 0; i < leaf->count; i++) {
            if (key == leaf->keys[i]) {
                return (V*)leaf->ptrs[i];
            }
        }
        return nullptr;
    }

    // Count steps
    int step_counter(K key) {
        int index;
        int step_counter = 0;

        // Find leaf
        Node<K, V>* leaf = root;
        while (leaf->type != T_LEAF) {
            step_counter += 1;
            for (index = 0; index < leaf->count; index++) {
                step_counter += 1;
                if (key <= leaf->keys[index])
                    break;
            }
            leaf = (Node<K, V>*)leaf->ptrs[index];
        }

        // Find key in leaf
        for (int i = 0; i < leaf->count; i++) {
            step_counter += 1;
            if (key == leaf->keys[i]) {
                break;
            }
        }
        return step_counter;
    }

    // Count depth
    int depth_counter(K key) {
        int index;
        int depth_counter = 1;

        // Find leaf
        Node<K, V>* leaf = root;
        while (leaf->type != T_LEAF) {
            depth_counter += 1;
            for (index = 0; index < leaf->count; index++) {
                if (key <= leaf->keys[index])
                    break;
            }
            leaf = (Node<K, V>*)leaf->ptrs[index];
        }
        return depth_counter;
    }
    
	// Finds next successive key
    long long int going_through_leaves(long long int key) {
        long long int old_key = key;
        long long int new_key = 0;		

		// Find leaf
		Node<K, V>* leaf = root;
		while (leaf->type != T_LEAF) {
            int index;
			for (index = 0; index < leaf->count; index++) {
				if (old_key <= leaf->keys[index])
					break;
			}
			leaf = (Node<K, V>*)leaf->ptrs[index];
		}
		
        // Find key in leaf and return new_key
        for (int i = 0; i < leaf->count; i++) {
            if (old_key == leaf->keys[i]) {
                if (i == leaf->count - 1) {
                    if (leaf->ptrs[leaf->order - 1] != nullptr) {
                        leaf = (Node<K, V>*)leaf->ptrs[leaf->order - 1];
                        new_key = leaf->keys[0];
                    }
                    else {
                        new_key = -1;
                    }
                }
                else {
                    new_key = leaf->keys[i + 1];
                }
				break;
            }
        }
		return new_key;
    }

	/*
    // Finds next successive key - other version
    // Iteraor
    struct Iterator {
        Node<K, V>* leaf = nullptr;
        int index = 0;
        // Get next value. 
        // Go to next leaf if necessary
        V* next() {
            if (leaf == nullptr)
                return nullptr;
            V* result = (V*)leaf->ptrs[index];
            index += 1;
            if (index == leaf->count) {
                // Move to next leaf
                leaf = (Node<K, V>*)leaf->ptrs[leaf->order - 1];
                index = 0;
            }
            return result;
        }
    };
    // Find successive values
    // Returns an iterator: Getting values is done by calling iter.next()
    Iterator iter_search(int key) {
        Iterator iter;
        int index;
        // Find leaf
        Node<K, V>* leaf = root;
        if (root == nullptr) {
            cout << endl << "Morate napraviti stablo!";
            return iter;
        }
        while (leaf->type != T_LEAF) {
            for (index = 0; index < leaf->count; index++) {
                if (key <= leaf->keys[index])
                    break;
            }
            leaf = (Node<K, V>*)leaf->ptrs[index];
        }
        // Find value in leaf
        for (int i = 0; i < leaf->count; i++) {
            if (key == leaf->keys[i]) {
                iter.leaf = leaf;
                iter.index = i;
            }
        }
        return iter;
    }*/

    // Print B+ tree
    void print(ostream& os) const {
        if (root == nullptr) {
            os << endl << "Stablo je prazno!";
            return;
        }
        root->preorder_print(os);
    }

    // << operator
    friend ostream& operator<<(ostream& os, const BP_Tree& bp) {
        bp.print(os);
        return os;
    }
};


BP_Tree<long long int, Record::VALUE>* Create_BP_Tree(int order) {
    BP_Tree<long long int, Record::VALUE>* bptree = new BP_Tree<long long int, Record::VALUE>(order);

    Record::VALUE value;

    long long int key, a, b;
    char* line = new char[1000];
    int c;
    double d;
    char char_for_while;

    // Read form.txt
    ifstream MyFile("bp.txt");
    if (MyFile.is_open()) {
        while (MyFile >> char_for_while) {
            MyFile >> key;
            MyFile.get();
            MyFile >> a;
            MyFile.get();
            MyFile >> b;
            MyFile.get();
            // Account name
            int i = 0;
            while (MyFile.peek() != '|') {
                MyFile.get(line[i]);
                i++;
            }
            string str_line = "";
            for (int j = 0; j < i; j++) {
                str_line = str_line + line[j];
            }
            MyFile.get();
            MyFile >> c;
            MyFile.get();
            MyFile >> d;

            value = Record::VALUE(a, b, str_line, c, d);
            bptree->insert(key, value);
        }
    }
    else {
        cout << endl << "Nije pronadjen fajl! (Datoteka mora da se zove 'bp'!)";
    }
    return bptree;
}



int main() {
    /*BP_Tree<long long int, int> btree(4);
    btree.insert(10, 1);
    btree.insert(20, 2);
    btree.insert(30, 3);
    btree.insert(40, 4);
    btree.insert(50, 5);
    btree.insert(60, 6);
    btree.insert(65, 6);
    btree.insert(70, 7);
    btree.insert(80, 8);
    btree.insert(90, 9);
    btree.insert(100, 10);
    btree.insert(110, 111);
	btree.remove(90);
    cout << btree << endl << endl;
	//cout << *btree.iter_search(10).next() << endl;
    return 0;*/

    bool end = false;
    BP_Tree<long long int, Record::VALUE>* bptree = nullptr;
    while (!end) {
        cout << "\x1B[36m" << endl << endl <<
            "-----------------------------------------------------------------\n"
            "1. Napravi B+ stablo iz datoteke pod nazivom 'bp'\n"
            "2. Ispisi B+ stablo\n"
            "3. Dodavanje novog rekorda\n"
            "4. Brisanje jednog rekorda\n"
            "5. Pretraga jednog rekorda\n"
            "6. Pretraga niza rekorda (kreira datoteku)\n"
            "7. Pretraga niza sukcesivnih rekorda (kreira datoteku)\n"
            "8. Brisanje B+ stabla iz memorije\n"
            "0. Zavrsetak rada\n"
            "Vas izbor?\n\n" << "\033[34m";

        int choice;
        cin >> choice;
        switch (choice) {
		
        case 1: { //Napravi B+ stablo iz datoteke pod nazivom 'bp'
            delete bptree;
            int order;
            cout << endl << "Unesite red stabla (izmedju 3 i 10): ";
            cin >> order;
            if ((order < 3) || (order > 10)) {
                cout << endl << "Greska u velicini reda stabla!";
                break;
            }
            bptree = Create_BP_Tree(order);
        } break;

        case 2: { //Ispisi B+ stablo
            if (bptree == nullptr) {
                cout << endl << "Stablo mora da se napravi opciom 1 ili 3 !" << endl;
                break;
            }

            cout << endl << *bptree << endl;
        } break;

        case 3: { //Dodavanje novog rekorda
			// If tree is not created, create it
            if (bptree == nullptr) {
                int order;
                cout << endl << "Jos uvek ne postoji kreirano stablo!" << endl << "Unesite red stabla(izmedju 3 i 10) : ";
                cin >> order;
                if ((order < 3) || (order > 10)) {
                    cout << endl << "Greska u velicini reda stabla!";
                    break;
                }
                bptree = new BP_Tree<long long int, Record::VALUE>(order);
            }
			// Add record in created tree
            cout << endl << "Unesite sve podatke o racunu (CA_ID|CA_B_ID|CA_C_ID|CA_NAME|CA_TAX_ST|CA_BAL)\n";
            long long int key, a, b;
            string str_line;
            int c;
            double d;

            cin >> key >> a >> b >> str_line >> c >> d;
			Record::VALUE value(a, b, str_line, c, d);

            bptree->insert(key, value);
        } break;

        case 4: { //Brisanje jednog rekorda
            if (bptree == nullptr) {
                cout << endl << "Stablo mora da se napravi opciom 1 ili 3 !" << endl;
                break;
            }

            cout << endl << "Unesite CA_ID racuna koji zelite da obrisete: ";
            long long int key;
            cin >> key;
			// Check if exists
			if (bptree->search(key) == nullptr) {
				cout << endl << "Ne postoji racun sa CA_ID " << key << " !" << endl;
				break;
			}
            bptree->remove(key);
        } break;

        case 5: { //Pretraga jednog rekorda
            if (bptree == nullptr) {
                cout << endl << "Stablo mora da se napravi opciom 1 ili 3 !" << endl;
                break;
            }

            cout << endl << "Unesite CA_ID racuna koji zelite da pronadjete: ";
            long long int key;
            cin >> key;
            Record::VALUE* value = bptree->search(key);
            if (value) {
                // Print value
                cout << endl << "CA_ID: " << key << endl;
                cout << "CA_B_ID: " << value->b_id << endl;
                cout << "CA_C_ID: " << value->c_id << endl;
                cout << "CA_NAME: " << value->name << endl;
                cout << "CA_TAX_ST: " << value->tax_st << endl;
                cout << "CA_BAL: " << setprecision(13) << value->bal << endl;
                // Print step_caunter and depth_counter
                cout << "Broj koraka za pronalazenje racuna je: " << bptree->step_counter(key) << endl;
                cout << "Dubina na kojoj se nalazi racun je: " << bptree->depth_counter(key) << endl;
            }
            else {
                cout << "Broj koraka za pronalazenje racuna je: " << bptree->step_counter(key) << endl;
                cout << endl << "Nije pronadjen racun!";
            }
        } break;

        case 6: { //Pretraga niza rekorda (kreira datoteku)
            if (bptree == nullptr) {
                cout << endl << "Stablo mora da se napravi opciom 1 ili 3 !" << endl;
                break;
            }

            int total_st_counter = 0;
            cout << endl << "Unesite broj na koliko racuna zelite da pretrazujete: ";
            int k;
            cin >> k;
            cout << endl << "Unesite " << k << " racuna za koje zelite da vrsite pretragu: ";
            long long int* K = new long long int[k];
            for (int i = 0; i < k; i++) {
                cin >> K[i];
            }

            // Input into .txt
            ofstream NewFile;
            NewFile.open("ASP_lab.txt");

            for (int i = 0; i < k; i++) {
                total_st_counter += bptree->step_counter(K[i]);
                Record::VALUE* value = bptree->search(K[i]);

                if (value) {
                    NewFile << K[i] << "|" << value->b_id << "|" << value->c_id << "|" << value->name << "|" << value->tax_st << "|" << setprecision(13) << value->bal << endl;
                }
                else {
                    NewFile << "Nije pronadjen racun ciji je ID: " << K[i];
                }
            }
			cout << endl << "Broj koraka za pronalazenje " << k << " racuna je : " << total_st_counter;
        } break;

        case 7: { //Pretraga niza sukcesivnih rekorda (kreira datoteku)
            if (bptree == nullptr) {
                cout << endl << "Stablo mora da se napravi opciom 1 ili 3 !" << endl;
                break;
            }

            int total_st_counter = 0;
            cout << endl << "Unesite broj na koliko racuna zelite da sukcesivno pretrazujete: ";
            int k;
            cin >> k;
            cout << endl << "Unesite racun od kog pocinje pretraga: ";
            long long int key;
            cin >> key;
            if (bptree->search(key) == nullptr) {
                cout << endl << "Zadati racun ne postoji u stablu!" << endl;
                break;
            }

            // Input into .txt
            ofstream NewFile;
            NewFile.open("ASP_lab.txt");

			// Loop for successive keys
            for (int i = 0; i < k; i++) {
				// If we came to end of tree
                if (key == -1) {
                    NewFile << "Dosli smo do kraja stabla, ne postoji vise vrednosti!";
                    break;
                }
				// If we found key
                total_st_counter += bptree->step_counter(key);
                Record::VALUE* value = bptree->search(key);
                NewFile << key << "|" << value->b_id << "|" << value->c_id << "|" << value->name << "|" << value->tax_st << "|" << setprecision(13) << value->bal << endl;
				key = bptree->going_through_leaves(key);
            }
            cout << endl << "Broj koraka za pronalazenje " << k << " sukcesivnih racuna je : " << total_st_counter;
        } break;
			
        case 8: { //Brisanje B+ stabla iz memorije
            if (bptree == nullptr) {
                cout << endl << "Nije kreirano stablo!" << endl;
                break;
            }
            delete bptree;
            bptree = nullptr;
            cout << endl << "Stablo je obrisano" << endl;
        } break;

        case 0: { //Zavrsetak rada
            delete bptree;
            end = true;
        } break;
			
        default:
            cout << endl << "Greska!\n";
            break;
        }
    }
    return 0;
}