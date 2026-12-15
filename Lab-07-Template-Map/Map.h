#pragma once
#include <iostream>

template <typename Key, typename Value>
class Map
{
private:
    struct Node
    {
        Key key;
        Value value;
        Node *next;

        Node(const Key &key, const Value &value) : key(key), value(value), next(nullptr) {}
    };

    Node *head;

public:
    Map() : head(nullptr) {}

    Map(const Map &other) : head(nullptr)
    {
        copyFrom(other);
    }

    ~Map()
    {
        clear();
    }

    Map &operator=(const Map &other)
    {
        if (this != &other)
        {
            Map temporary(other);
            Node *oldHead = head;
            head = temporary.head;
            temporary.head = oldHead;
        }
        return *this;
    }

    bool add(const Key &key, const Value &value)
    {
        if (find(key) != nullptr)
        {
            return false;
        }
        Node *newNode = new Node(key, value);
        Node *last = findLastNode();
        if (last == nullptr)
        {
            head = newNode;
        }
        else
        {
            last->next = newNode;
        }
        return true;
    }

    Value *find(const Key &key)
    {
        for (Node *current = head; current != nullptr; current = current->next)
        {
            if (current->key == key)
            {
                return &current->value;
            }
        }
        return nullptr;
    }

    friend std::ostream &operator<<(std::ostream &out, const Map &map)
    {
        for (const Node *current = map.head; current != nullptr; current = current->next)
        {
            out << current->key << " : " << current->value << std::endl;
        }
        return out;
    }

private:
    Node *findLastNode() const
    {
        Node *current = head;
        while (current != nullptr && current->next != nullptr)
        {
            current = current->next;
        }
        return current;
    }

    void copyFrom(const Map &other)
    {
        for (const Node *current = other.head; current != nullptr; current = current->next)
        {
            add(current->key, current->value);
        }
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node *next = head->next;
            delete head;
            head = next;
        }
    }
};