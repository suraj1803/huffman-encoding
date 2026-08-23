#include <iostream>
#include <queue>
#include <unordered_map>

using namespace std;

template <typename T>
class Node{
public:
    T data;
    int frequency;

    Node* left;
    Node* right;

    Node(const T &data) {
        this->data = data;
        left = nullptr;
        right = nullptr;
    }


    Node(const int &frequency) {
        left = nullptr;
        right = nullptr;
        this->frequency = frequency;
    }

    bool operator<(const Node& other) const {
        return this->frequency > other.frequency;
    }

    void print() {
        if (!this->left && !this-> right) {
            cout << this->data << " ";
            return;
        }
        this->left->print();
        this->right->print();

    }

    static void freeMemory(Node<T>* node) {
        if (!node) {
            return;
        }
        freeMemory(node->left);
        freeMemory(node->right);
        delete node;
    }

};

template <typename T>
class Compare {
    public:
        bool operator()(const Node<T>* a, const Node<T>* b) const {
            return a->frequency> b->frequency;   // smallest freq gets highest priority
        }
};



int main(int argc,char* argv[]) {
    string input = "" ;

    if (argc == 2) 
        input = string(argv[1]);
    else 
        input = "bbbaabbcccdddd";

    unordered_map<char, int> frequencies;

    for (auto &c: input) {
        frequencies[c]++;
    }

    cout << "input: " << input << endl;

    // DEBUG
    // for (auto &item: frequencies) {
    //     cout << item.first << " " << item.second << endl;
    // }

    std::priority_queue<Node<char>*,std::vector<Node<char>*>,Compare<char>> pq;

    for (auto& item : frequencies) {
        auto node = new Node<char>(item.first);
        node->frequency = item.second;

        pq.push(node);
    }

    // DEBUG
    auto temp = pq;
    while(!temp.empty()) {
        auto item = temp.top();
        cout <<  item->data << " " << item->frequency << "\n";
        temp.pop();
    }

    // building the huffman tree

    // saving the priority_queue for later
    temp = pq;

    Node<char>* root = nullptr;
    while (temp.size() > 1) {
        auto item1 = temp.top();
        temp.pop();
        auto item2 = temp.top();
        temp.pop();
        cout << item1->frequency << "  " << item2->frequency << endl;
        root = new Node<char>(item1->frequency + item2->frequency);
        cout << root->frequency << endl;
        root->left = item1;
        root->right = item2;

        temp.push(root);
    }

    temp.pop();

    root->print();
    cout << "\n" << root->frequency << "\n";

    Node<char>::freeMemory(root);

    return 0;
}
