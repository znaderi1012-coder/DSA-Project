#ifndef DYNAMIC_LIST_HPP
#define DYNAMIC_LIST_HPP

// Project-owned singly linked list. STL containers are not allowed.
template <typename T>
class DynamicList {
public:
    struct Item {
        T value;
        Item* next;
    };

    DynamicList() = default;
    ~DynamicList();

    DynamicList(const DynamicList&) = delete;
    DynamicList& operator=(const DynamicList&) = delete;

    void pushBack(const T& value);
    int size() const;
    bool isEmpty() const;
    Item* head() const; 
    void clear();

    template <typename Pred>
    bool removeFirstIf(Pred pred);

private:
    Item* head_ = nullptr;
    Item* tail_ = nullptr;
    int size_ = 0;
};

template <typename T>
DynamicList<T>::~DynamicList() {
    clear();
}

template <typename T>
void DynamicList<T>::pushBack(const T& value) {
    Item* newItem = new Item{value, nullptr};
    if (head_ == nullptr){
        head_ = newItem;
        tail_ = newItem;
    }
    else{
        tail_ ->next = newItem;
        tail_ = newItem;
    }
    size_++;
}

template <typename T>
int DynamicList<T>::size() const {
    return size_;
}

template <typename T>
bool DynamicList<T>::isEmpty() const {
    return size_ == 0;
}

template <typename T>
typename DynamicList<T>::Item* DynamicList<T>::head() const {
    return head_;
}

template <typename T>
void DynamicList<T>::clear() {
    while (head_ != nullptr) {
        Item* temp = head_;
        head_ = head_->next;
        delete temp;
    }

    tail_ = nullptr;
    size_ = 0;
}

template <typename T>
template <typename Pred>
bool DynamicList<T>::removeFirstIf(Pred pred) {
    Item* current = head_;
    Item* previous = nullptr;

    while (current != nullptr) {

        if (pred(current->value)) {

            if (previous == nullptr) {
                head_ = current->next;
            }
            else {
                previous->next = current->next;
            }

            if (current == tail_) {
                tail_ = previous;
            }

            delete current;
            size_--;

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

#endif