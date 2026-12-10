#include "forward_list_impl.h"

ForwardList::Iterator ForwardList::begin() {
    return Iterator(before_head_->next_);
}
ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}
ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(before_head_->next_);
}
ForwardList::ConstIterator ForwardList::end() const{
    return ConstIterator(nullptr);
}
ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(before_head_->next_);
}
ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}
ForwardList::Iterator ForwardList::before_begin() noexcept {
    return Iterator(before_head_);
}
ForwardList::ConstIterator ForwardList::before_begin() const noexcept {
    return ConstIterator(before_head_);
}
ForwardList::ConstIterator ForwardList::cbefore_begin() const noexcept{
    return ConstIterator(before_head_);
}
ForwardList::ForwardList() {};
ForwardList::ForwardList(const ForwardList& other) {
    Node* current = other.before_head_->next_;
    Node* tail = before_head_;
    while (current != nullptr) {
        tail->next_ = new Node(current->value_);
        tail = tail->next_;
        current = current->next_;
        ++size_;
    }
}
ForwardList::ForwardList(size_t count, int32_t value) {
    for (size_t i = 0; i < count; i++) {
        PushFront(value);
    }
}
ForwardList::ForwardList(std::initializer_list<int32_t> list) {
    Node* tail = before_head_;
    for (int32_t value : list) {
        Node* new_node = new Node(value);
        tail->next_ = new_node;
        tail = new_node;
        ++size_;
    }
}
ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        ForwardList temp(other);
        std::swap(before_head_, temp.before_head_);
        std::swap(size_, temp.size_);
    }
    return *this;
}
ForwardList::~ForwardList() {
    Clear();
    delete before_head_;
}
void ForwardList::PushFront(int32_t value) {
    Node* new_node = new Node(value);
    new_node->next_ = before_head_->next_;
    before_head_->next_ = new_node;
    ++size_;
}
void ForwardList::PopFront() {
    if (before_head_->next_ == nullptr)
        return;
    Node* temp = before_head_->next_;
    before_head_->next_ = temp->next_;
    delete temp;
    --size_;
}
void ForwardList::Remove(int32_t value) {
    Node* prev = before_head_;
    while (prev->next_ != nullptr) {
        if (prev->next_->value_ == value) {
            Node* to_delete = prev->next_;
            prev->next_ = to_delete->next_;
            delete to_delete;
            --size_;
        } else {
            prev = prev->next_;
        }
    }
}
void ForwardList::Clear() {
    while (before_head_->next_ != nullptr) {
        Node* temp = before_head_->next_;
        before_head_->next_ = temp->next_;
        delete temp;
    }
    size_ = 0;
}
bool ForwardList::FindByValue(int32_t value) {
    Node* current = before_head_->next_;
    while (current != nullptr) {
        if (current->value_ == value)
            return true;
        current = current->next_;
    }
    return false;
}
void ForwardList::Print(std::ostream& out) {
    Node* current = before_head_->next_;
    while (current != nullptr) {
        out << current->value_;
        if (current->next_ != nullptr) {
            out << ' ';
        }
        current = current->next_;
    }
}
int32_t ForwardList::Front() const {
    return before_head_->next_->value_;
}
size_t ForwardList::Size() const {
    return size_;
}
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.before_head_->next_ == nullptr)
        return;
    Node* other_last = other.before_head_->next_;
    while (other_last->next_ != nullptr) {
        other_last = other_last->next_;
    }
    Node* target = pos.position_; // [10]-[20]-[30]   [40]-[50]-[90]  [10] - pos
    other_last->next_ = target->next_; // [90]-[20]-[30]
    target->next_ = other.before_head_->next_;  // [10] + [40]-[50]-[90]-[20]-[30]

    other.before_head_->next_ = nullptr;
    size_ += other.size_;
    other.size_ = 0;
}
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* target = pos.position_; //[10]-[20]-[30]   [10] - pos  other: [40]-[50]-[90]
    Node* prev = it.position_; //[40]
    Node* moved_mode = prev->next_; //[50]

    if (moved_mode == nullptr || target == moved_mode || target == prev)
        return;
    prev->next_ = moved_mode->next_; //[40]-[90]
    moved_mode->next_ = target->next_;
    target->next_ = moved_mode;//[10]-[50]-[20]-[30] 
    ++size_;
    --other.size_;
}
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first, ConstIterator last) {
    if (first == last || first.position_->next_ == last.position_ || pos == first)
        return;
    Node* range_head = first.position_->next_;
    Node* range_tail = range_head;
    size_t count = 1;
    while (range_tail->next_ != last.position_) {
        range_tail = range_tail->next_;
        ++count;
    }
    first.position_->next_ = last.position_;
    range_tail->next_ = pos.position_->next_;
    pos.position_->next_ = range_head;
    size_ += count;
    other.size_ -= count;
}