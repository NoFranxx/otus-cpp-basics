#include <iostream>

template<typename T>
class MyVector {
public:
    MyVector() : m_data(nullptr), m_size(0) {}
    ~MyVector() { delete[] m_data; }

    void push_back(const T& value) {
        insert(m_size, value);
    }

    void insert(size_t index, const T& value) {
        if (index > m_size) index = m_size;
        T* new_data = new T[m_size + 1];
        for (size_t i = 0; i < index; ++i) new_data[i] = m_data[i];
        new_data[index] = value;
        for (size_t i = index; i < m_size; ++i) new_data[i + 1] = m_data[i];
        delete[] m_data;
        m_data = new_data;
        ++m_size;
    }

    void erase(size_t index) {
        if (index >= m_size) return;
        T* new_data = new T[m_size - 1];
        for (size_t i = 0; i < index; ++i) new_data[i] = m_data[i];
        for (size_t i = index + 1; i < m_size; ++i) new_data[i - 1] = m_data[i];
        delete[] m_data;
        m_data = new_data;
        --m_size;
    }

    size_t size() const { return m_size; }

    T& operator[](size_t index) { return m_data[index]; }
    const T& operator[](size_t index) const { return m_data[index]; }

    void print() const {
        for (size_t i = 0; i < m_size; ++i)
            std::cout << m_data[i] << (i + 1 == m_size ? "" : ", ");
        std::cout << std::endl;
    }

private:
    T* m_data;
    size_t m_size;
};

template<typename T>
class MyList {
    struct Node {
        Node* prev;
        Node* next;
        T data;
        Node(const T& d) : prev(nullptr), next(nullptr), data(d) {}
    };

public:
    MyList() : m_head(nullptr), m_tail(nullptr), m_size(0) {}
    ~MyList() {
        Node* cur = m_head;
        while (cur) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }

    void push_back(const T& value) {
        Node* node = new Node(value);
        if (!m_tail) {
            m_head = m_tail = node;
        }
        else {
            m_tail->next = node;
            node->prev = m_tail;
            m_tail = node;
        }
        ++m_size;
    }

    void insert(size_t index, const T& value) {
        if (index >= m_size) { push_back(value); return; }
        Node* cur = m_head;
        for (size_t i = 0; i < index; ++i) cur = cur->next;
        Node* node = new Node(value);
        node->next = cur;
        node->prev = cur->prev;
        if (cur->prev) cur->prev->next = node;
        else m_head = node;
        cur->prev = node;
        ++m_size;
    }

    void erase(size_t index) {
        if (index >= m_size) return;
        Node* cur = m_head;
        for (size_t i = 0; i < index; ++i) cur = cur->next;
        if (cur->prev) cur->prev->next = cur->next;
        else m_head = cur->next;
        if (cur->next) cur->next->prev = cur->prev;
        else m_tail = cur->prev;
        delete cur;
        --m_size;
    }

    size_t size() const { return m_size; }

    T& operator[](size_t index) {
        Node* cur = m_head;
        for (size_t i = 0; i < index && cur; ++i)
            cur = cur->next;
        return cur->data;
    }

    const T& operator[](size_t index) const {
        Node* cur = m_head;
        for (size_t i = 0; i < index && cur; ++i)
            cur = cur->next;
        return cur->data;
    }

    void print() const {
        Node* cur = m_head;
        while (cur) {
            std::cout << cur->data;
            if (cur->next) std::cout << ", ";
            cur = cur->next;
        }
        std::cout << std::endl;
    }

private:
    Node* m_head;
    Node* m_tail;
    size_t m_size;
};

template<typename Container>
void demo(const std::string& name) {
    std::cout << "   " << name << "   " << std::endl;
    Container c;

    for (int i = 0; i < 10; ++i) c.push_back(i);
    c.print();

    std::cout << "size = " << c.size() << std::endl;

    c.erase(2);
    c.erase(3);
    c.erase(4);
    c.print();

    c.insert(0, 10);
    c.print();

    c.insert(4, 20);
    c.print();

    c.push_back(30);
    c.print();
}

int main() {
    demo<MyVector<int>>("MyVector");
    demo<MyList<int>>("MyList");
    return 0;
}
