#pragma once
#include "Iterator.hpp"
#include "Queue.hpp"
#include <stdexcept>

namespace Staccton
{
    // A linear data structure that allows user to perform Insert, Search, Delete at a constant time.
    // Size is not limited in this structure.
    template<class Type>
    class LinkedList
    {
    private:
        // Performs a deep copy of a LinkedList.
        // Time Complexity: O(n)
        void clone(LinkedList<Type> const&);

        // Merges two nodes.
        // Time Complexity: O(n)
        template<class Predicate>
        Node<Type>* merge(Node<Type>*, Node<Type>*, Predicate);

        // A sorting algorithm (bottom-up) that uses a divide-and-conquer paradigm to sort the LinkedList.
        // The way this algorithm works is that, all nodes are stored in a queue, and merges the two nodes.
        // Time Complexity: O(n log n ; average case)
        template<class Predicate>
        Node<Type>* sort(Node<Type>*, Predicate);
    protected:
        Node<Type>* head;
        Node<Type>* tail;
        int count;
    public:
        // Initializes a new instance of LinkedList.
        LinkedList();

        //A Copy Constructor that performs deep-copy of a LinkedList.
        // Time Complexity: O(n)
        LinkedList(LinkedList<Type> const&);
        ~LinkedList();

        // Performs a deep-copy of a LinkedList.
        // Time Complexity: O(n)
        LinkedList<Type>& operator=(LinkedList<Type> const&);

        // Inserts an item to a LinkedList.
        // Time Complexity: O(1)
        void Add(Type const&);

        // Inserts an item to a LinkedList at front.
        // Time Complexity: O(1)
        void InsertFront(Type const&);

        // Inserts an item to a LinkedList at back.
        // Time Complexity: O(1)
        void InsertBack(Type const&);

        // Removes an item to a LinkedList.
        // Time Complexity: O(n)
        void Remove(Type const&);

        // Searches an item to a LinkedList
        // Search Algorithm: Linear
        // Time Complexity: O(n)
        bool Contains(Type const&) const;

        // Returns the current count of the LinkedList.
        // Time Complexity: O(1)
        int Count() const;

        // Returns the Value of the first node of the LinkedList.
        // Time Complexity: O(1)
        Type& Head() const;

        // Returns the Value of the last node of the LinkedList.
        // Time Complexity: O(1)
        Type& Tail() const;

        bool IsEmpty() const;
        void Clear();

        // A sorting algorithm (bottom-up) that uses a divide-and-conquer paradigm to sort the LinkedList.
        // The way this algorithm works is that, all nodes are stored in a queue, and merges the two nodes.
        // Time Complexity: O(n log n ; average case)
        LinkedList<Type> Sort();

        // A sorting algorithm (bottom-up) that uses a divide-and-conquer paradigm to sort the LinkedList.
        // The way this algorithm works is that, all nodes are stored in a queue, and merges the two nodes.
        // A Predicate is used to create rules on sorting.
        // Time Complexity: O(n log n ; average case)
        template<class Predicate>
        LinkedList<Type> Sort(Predicate);

        // Returns a new filtered LinkedList.
        // Search Algorithm: Linear
        // A Predicate is used to create rules on filter.
        // Time Complexity: O(n)
        template<class Predicate>
        LinkedList<Type> Where(Predicate);

        // A must-required method in the LinkedList to be used on ranged-based for loop.
        // Provides traversal of items of the LinkedList.
        Iterator<Type> begin();

        // A mist-required method in the LinkedList to be used on ranged-based for loop.
        // Provides traversal of items of the LinkedList.
        Iterator<Type> end();
    };
}

namespace Staccton
{
    template<class Type>
    LinkedList<Type>::LinkedList() : head(nullptr), tail(nullptr), count(0)
    {

    }

    template<class Type>
    LinkedList<Type>::LinkedList(LinkedList<Type> const& list) : LinkedList<Type>()
    {
        operator=(list);
    }

    template<class Type>
    LinkedList<Type>::~LinkedList()
    {
        Clear();
    }
}

namespace Staccton
{
    template<class Type>
    LinkedList<Type>& LinkedList<Type>::operator=(LinkedList<Type> const& list)
    {
        if (this != &list)
        {
            clone(list);
        }

        return *this;
    }
}

namespace Staccton
{
    template<class Type>
    void LinkedList<Type>::clone(LinkedList<Type> const& clist)
    {
        Node<Type>* current;

        if (head != nullptr)
        {
            Clear();
        }

        if (!clist.IsEmpty())
        {
            count = clist.count;
            current = clist.head;

            while (current != nullptr)
            {
                Add(current->Value);
                count--;
                current = current->Link;
            }
        }
    }

    template<class Type>
    void LinkedList<Type>::Add(Type const& item)
    {
        InsertBack(item);
    }

    template<class Type>
    void LinkedList<Type>::InsertFront(Type const& item)
    {
        if (IsEmpty())
        {
            head = tail = new Node<Type>(item, nullptr);
        }
        else
        {
            head = new Node<Type>(item, head);
        }

        count++;
    }

    template<class Type>
    void LinkedList<Type>::InsertBack(Type const& item)
    {
        Node<Type>* newNode = new Node<Type>(item, nullptr);

        if (IsEmpty())
        {
            head = tail = newNode;
        }
        else
        {
            tail->Link = newNode;
            tail = newNode;
        }

        count++;
    }

    template<class Type>
    void LinkedList<Type>::Remove(Type const& item)
    {
        if (IsEmpty())
        {
            throw std::runtime_error("\n # ERROR # Container is Empty! Method failed to execute.\n");
        }

        Node<Type>* current;
        Node<Type>* trail;
        bool found;

        if (head->Value == item)
        {
            current = head;
            head = head->Link;

            if (IsEmpty())
            {
                tail = nullptr;
            }

            delete current;
        }
        else
        {
            current = head->Link;
            trail = head;
            found = false;

            while (current != nullptr && !found)
            {
                if (current->Value == item)
                {
                    found = true;
                }
                else
                {
                    trail = current;
                    current = current->Link;
                }
            }

            if (found)
            {
                trail->Link = current->Link;

                if (tail == current)
                {
                    tail = trail;
                }
            }
            else
            {
                throw std::runtime_error("\n # ERROR # Item to be removed is not on the list!\n");
            }

            delete current;
        }

        count--;
    }

    template<class Type>
    bool LinkedList<Type>::Contains(Type const& item) const
    {
        Node<Type>* current;
        bool found;

        if (head->Value == item || tail->Value == item)
        {
            return true;
        }

        current = head;
        found = false;

        while (current != nullptr && !found)
        {
            if (current->Value == item)
            {
                found = true;
            }
            else
            {
                current = current->Link;
            }
        }

        return found;
    }

    template<class Type>
    int LinkedList<Type>::Count() const
    {
        return count;
    }

    template<class Type>
    Type& LinkedList<Type>::Head() const
    {
        if (IsEmpty())
        {
            throw std::runtime_error("\n # ERROR # Container is empty!\n Method failed to execute.\n");
        }

        return head->Value;
    }

    template<class Type>
    Type& LinkedList<Type>::Tail() const
    {
        if (IsEmpty())
        {
            throw std::runtime_error("\n # ERROR # Container is empty!\n Method failed to execute.\n");
        }

        return tail->Value;
    }

    template<class Type>
    bool LinkedList<Type>::IsEmpty() const
    {
        return head == nullptr;
    }

    template<class Type>
    void LinkedList<Type>::Clear()
    {
        Node<Type>* temp;

        while(!IsEmpty())
        {
            temp = head;
            head = head->Link;

            delete temp;
        }

        tail = nullptr;
        count = 0;
    }
}

namespace Staccton
{
    template<class Type>
    LinkedList<Type> LinkedList<Type>::Sort()
    {
        if (head == nullptr)
        {
            throw std::runtime_error("\n # ERROR # Container is empty!\n Method failed to execute.\n");
        }

        Node<Type>* newList = sort(head, [](Type const& L, Type const& R) -> bool { return L < R; });
        head = newList;

        while (newList != nullptr)
        {
            tail = newList;
            newList = newList->Link;
        }

        return *this;
    }

    template<class Type>
    template<class Predicate>
    LinkedList<Type> LinkedList<Type>::Sort(Predicate pred)
    {
        if (head == nullptr)
        {
            throw std::runtime_error("\n # ERROR # Container is empty!\n Method failed to execute.\n");
        }

        Node<Type>* newList = sort(head, pred);
        head = newList;

        while (newList != nullptr)
        {
            tail = newList;
            newList = newList->Link;
        }

        return *this;
    }

    template<class Type>
    template<class Predicate>
    Node<Type>* LinkedList<Type>::sort(Node<Type>* root, Predicate pred)
    {
        Queue<Node<Type>*> queue;

        for (Node<Type>* current = nullptr; root != nullptr; root = current)
        {
            current = root->Link;
            root->Link = nullptr;
            queue.Enqueue(root);
        }

        root = queue.Dequeue();

        while (!queue.IsEmpty())
        {
            queue.Enqueue(root);
            root = merge(queue.Dequeue(), queue.Dequeue(), pred);
        }

        return root;
    }

    template<class Type>
    template<class Predicate>
    Node<Type>* LinkedList<Type>::merge(Node<Type>* left, Node<Type>* right, Predicate pred)
    {
        Node<Type>* newHead;
        Node<Type>* sortedHead;

        if (bool(pred(left->Value, right->Value)))
        {
            sortedHead = left;
            left = sortedHead->Link;
        }
        else
        {
            sortedHead = right;
            right = sortedHead->Link;
        }

        newHead = sortedHead;

        while (left != nullptr && right != nullptr)
        {
            if (bool(pred(left->Value, right->Value)))
            {
                sortedHead->Link = left;
                sortedHead = left;
                left = sortedHead->Link;
            }
            else
            {
                sortedHead->Link = right;
                sortedHead = right;
                right = sortedHead->Link;
            }
        }

        if (left == nullptr)
        {
            sortedHead->Link = right;
        }
        else
        {
            sortedHead->Link = left;
        }

        return newHead;
    }
}

namespace Staccton
{
    template<class Type>
    Iterator<Type> LinkedList<Type>::begin()
    {
        return Iterator<Type>(head);
    }

    template<class Type>
    Iterator<Type> LinkedList<Type>::end()
    {
        return Iterator<Type>(nullptr);
    }
}

// FILTER
namespace Staccton
{
    template<class Type>
    template<class Predicate>
    LinkedList<Type> LinkedList<Type>::Where(Predicate pred)
    {
        LinkedList<Type> returnVal;

        Node<Type>* current = head;

        while (current != nullptr)
        {
            if (bool(pred(current->Value)))
            {
                returnVal.Add(current->Value);
            }

            current = current->Link;
        }

        return returnVal;
    }
}
