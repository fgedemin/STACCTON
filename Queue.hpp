#pragma once
#include "Node.hpp"
#include <stdexcept>

namespace Staccton
{
    // A linear data structure with a strict FILO rule (first in, last out)
    // that performs enqueue and dequeue to any data types.
    template<class Type>
    class Queue
    {
    private:
        Node<Type>* head;
        Node<Type>* tail;
        int count;
    public:
        // Initializes a new instance of Queue<Type>.
        Queue();
        ~Queue();

        // Enqueues an item on the queue.
        // Time Complexity: O(1)
        void Enqueue(Type const&);

        // Dequeues an item on the queue.
        // Time Complexity: O(1)
        Type Dequeue();

        // Returns a Queue item count;
        // Time Complexity: O(1)
        int Count() const;

        // Checks if Queue is empty.
        // Time Complexity: O(1)
        bool IsEmpty() const;

        // Clears the Queue.
        // Time Complexity: O(n)
        void Clear();
    };
}

namespace Staccton
{
    template<class Type>
    Queue<Type>::Queue() : head(nullptr), tail(nullptr), count(0)
    {

    }

    template<class Type>
    Queue<Type>::~Queue()
    {
        Clear();
    }
}

namespace Staccton
{
    template<class Type>
    void Queue<Type>::Enqueue(Type const& item)
    {
        Node<Type>* temp = new Node<Type>(item, nullptr);

        if (head == nullptr)
        {
            head = temp;
            tail = head;
        }
        else
        {
            tail->Link = temp;
            tail = temp;
        }

        count++;
    }

    template<class Type>
    Type Queue<Type>::Dequeue()
    {
        if (IsEmpty())
        {
            throw std::runtime_error("\n # ERROR # No items found in queue. 'Dequeue' failed to execute.\n");
        }

        Type returnVal = head->Value;

        Node<Type>* temp = head;
        head = head->Link;
        delete temp;

        if (head == nullptr)
        {
            tail = nullptr;
        }

        count--;

        return returnVal;
    }

    template<class Type>
    int Queue<Type>::Count() const
    {
        return count;
    }

    template<class Type>
    bool Queue<Type>::IsEmpty() const
    {
        return head == nullptr;
    }

    template<class Type>
    void Queue<Type>::Clear()
    {
        Node<Type>* temp;

        while (!IsEmpty())
        {
            temp = head;
            head = head->Link;

            delete temp;
        }

        tail = nullptr;
        count = 0;
    }
}
