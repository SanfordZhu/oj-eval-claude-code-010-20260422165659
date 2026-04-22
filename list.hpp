#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        T *data;
        node *prev;
        node *next;

        node() : data(nullptr), prev(nullptr), next(nullptr) {}

        node(const T &val) : data(new T(val)), prev(nullptr), next(nullptr) {}

        ~node() {
            delete data;
        }
    };

protected:
    node *head;
    node *tail;
    size_t len;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node *pos, node *cur) {
        cur->prev = pos->prev;
        cur->next = pos;
        pos->prev->next = cur;
        pos->prev = cur;
        len++;
        return cur;
    }

    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node *erase(node *pos) {
        node *ret = pos->next;
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        len--;
        return ret;
    }

public:
    class const_iterator;
    class iterator {
    private:
        node *current;
        const list *container;

        friend class list;
        friend class const_iterator;

    public:
        iterator() : current(nullptr), container(nullptr) {}

        iterator(node *p, const list *c) : current(p), container(c) {}

        /**
         * iter++
         */
        iterator operator++(int) {
            if (current == nullptr || current == container->tail) {
                throw invalid_iterator();
            }
            iterator tmp = *this;
            current = current->next;
            return tmp;
        }

        /**
         * ++iter
         */
        iterator & operator++() {
            if (current == nullptr || current == container->tail) {
                throw invalid_iterator();
            }
            current = current->next;
            return *this;
        }

        /**
         * iter--
         */
        iterator operator--(int) {
            if (current == nullptr || current == container->head->next) {
                throw invalid_iterator();
            }
            iterator tmp = *this;
            current = current->prev;
            return tmp;
        }

        /**
         * --iter
         */
        iterator & operator--() {
            if (current == nullptr || current == container->head->next) {
                throw invalid_iterator();
            }
            current = current->prev;
            return *this;
        }

        /**
         * *it
         */
        T & operator *() const {
            if (current == nullptr || current == container->head || current == container->tail) {
                throw invalid_iterator();
            }
            return *(current->data);
        }

        /**
         * it->field
         */
        T * operator ->() const {
            if (current == nullptr || current == container->head || current == container->tail) {
                throw invalid_iterator();
            }
            return current->data;
        }

        bool operator==(const iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }

        bool operator==(const const_iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }

        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }

        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
    };

    class const_iterator {
    private:
        node *current;
        const list *container;

        friend class list;
        friend class iterator;

    public:
        const_iterator() : current(nullptr), container(nullptr) {}

        const_iterator(node *p, const list *c) : current(p), container(c) {}

        const_iterator(const iterator &other) : current(other.current), container(other.container) {}

        /**
         * iter++
         */
        const_iterator operator++(int) {
            if (current == nullptr || current == container->tail) {
                throw invalid_iterator();
            }
            const_iterator tmp = *this;
            current = current->next;
            return tmp;
        }

        /**
         * ++iter
         */
        const_iterator & operator++() {
            if (current == nullptr || current == container->tail) {
                throw invalid_iterator();
            }
            current = current->next;
            return *this;
        }

        /**
         * iter--
         */
        const_iterator operator--(int) {
            if (current == nullptr || current == container->head->next) {
                throw invalid_iterator();
            }
            const_iterator tmp = *this;
            current = current->prev;
            return tmp;
        }

        /**
         * --iter
         */
        const_iterator & operator--() {
            if (current == nullptr || current == container->head->next) {
                throw invalid_iterator();
            }
            current = current->prev;
            return *this;
        }

        const T & operator *() const {
            if (current == nullptr || current == container->head || current == container->tail) {
                throw invalid_iterator();
            }
            return *(current->data);
        }

        const T * operator ->() const {
            if (current == nullptr || current == container->head || current == container->tail) {
                throw invalid_iterator();
            }
            return current->data;
        }

        bool operator==(const iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }

        bool operator==(const const_iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }

        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }

        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
    };

    list() : head(new node()), tail(new node()), len(0) {
        head->next = tail;
        tail->prev = head;
    }

    list(const list &other) : head(new node()), tail(new node()), len(0) {
        head->next = tail;
        tail->prev = head;
        for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
            push_back(*it);
        }
    }

    virtual ~list() {
        clear();
        delete head;
        delete tail;
    }

    list &operator=(const list &other) {
        if (this != &other) {
            clear();
            for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
                push_back(*it);
            }
        }
        return *this;
    }

    const T & front() const {
        if (empty()) {
            throw container_is_empty();
        }
        return *(head->next->data);
    }

    const T & back() const {
        if (empty()) {
            throw container_is_empty();
        }
        return *(tail->prev->data);
    }

    iterator begin() {
        return iterator(head->next, this);
    }

    const_iterator cbegin() const {
        return const_iterator(head->next, this);
    }

    iterator end() {
        return iterator(tail, this);
    }

    const_iterator cend() const {
        return const_iterator(tail, this);
    }

    virtual bool empty() const {
        return len == 0;
    }

    virtual size_t size() const {
        return len;
    }

    virtual void clear() {
        while (!empty()) {
            pop_back();
        }
    }

    virtual iterator insert(iterator pos, const T &value) {
        if (pos.container != this || pos.current == nullptr) {
            throw invalid_iterator();
        }
        node *new_node = new node(value);
        insert(pos.current, new_node);
        return iterator(new_node, this);
    }

    virtual iterator erase(iterator pos) {
        if (pos.container != this || pos.current == nullptr ||
            pos.current == head || pos.current == tail) {
            throw invalid_iterator();
        }
        if (empty()) {
            throw container_is_empty();
        }
        node *next_node = erase(pos.current);
        delete pos.current;
        return iterator(next_node, this);
    }

    void push_back(const T &value) {
        insert(end(), value);
    }

    void pop_back() {
        if (empty()) {
            throw container_is_empty();
        }
        iterator it = end();
        --it;
        erase(it);
    }

    void push_front(const T &value) {
        insert(begin(), value);
    }

    void pop_front() {
        if (empty()) {
            throw container_is_empty();
        }
        erase(begin());
    }

    void sort() {
        if (len <= 1) return;

        T **arr = new T*[len];
        node *p = head->next;
        for (size_t i = 0; i < len; ++i) {
            arr[i] = p->data;
            p = p->next;
        }

        sjtu::sort<T*>(arr, arr + len, [](const T *a, const T *b) {
            return *a < *b;
        });

        p = head->next;
        for (size_t i = 0; i < len; ++i) {
            p->data = arr[i];
            p = p->next;
        }

        delete[] arr;
    }

    void merge(list &other) {
        if (this == &other) return;

        node *p1 = head->next;
        node *p2 = other.head->next;

        while (p1 != tail && p2 != other.tail) {
            if (!(*(p2->data) < *(p1->data))) {
                p1 = p1->next;
            } else {
                node *tmp = p2;
                p2 = p2->next;
                other.erase(tmp);
                insert(p1, tmp);
            }
        }

        while (p2 != other.tail) {
            node *tmp = p2;
            p2 = p2->next;
            other.erase(tmp);
            insert(p1, tmp);
        }
    }

    void reverse() {
        node *p = head;
        while (p != nullptr) {
            node *tmp = p->next;
            p->next = p->prev;
            p->prev = tmp;
            p = tmp;
        }
        std::swap(head, tail);
    }

    void unique() {
        if (len <= 1) return;

        node *p = head->next;
        while (p->next != tail) {
            if (*(p->data) == *(p->next->data)) {
                node *to_delete = p->next;
                erase(to_delete);
                delete to_delete;
            } else {
                p = p->next;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP
