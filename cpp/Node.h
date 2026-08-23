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
        frequency = 1;
    }


    bool operator<(const Node& other) const {
        return this->frequency > other.frequency;
    }
};

template <typename T>
class Compare {
    bool operator()(const Node<T>* a, const Node<T>* b) const {
        return a->frequency> b->frequency;   // smallest freq gets highest priority
    }
};
