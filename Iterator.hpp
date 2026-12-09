#pragma once
#include "Node.hpp"
#include <stdexcept>

namespace Staccton
{
    // A design pattern that allows traversal to a Linked List.
    template<class Type>
    class Iterator
    {
    private:
        Node<Type>* node;
    public:
        // Initializes a new instance of Iterator.
        Iterator();
        Iterator(Node<Type>* const&);

        Type operator*() const;
        Type* operator->() const;

        Iterator<Type> operator++();
        Iterator<Type> operator++(int);

        bool operator==(Iterator<Type> const&) const;
        bool operator!=(Iterator<Type> const&) const;
    };

    template<class Type>
    Iterator<Type>::Iterator() : node(nullptr)
    {

    }

    template<class Type>
    Iterator<Type>::Iterator(Node<Type>* const& ptr) : node(ptr)
    {

    }

    template<class Type>
    Type Iterator<Type>::operator*() const
    {
        if (node == nullptr)
        {
            throw std::runtime_error("\n # ERROR # There's no container to iterate!\n");
        }

        return node->Value;
    }

    template<class Type>
    Type* Iterator<Type>::operator->() const
    {
        if (node == nullptr)
        {
            throw std::runtime_error("\n # ERROR # There's no container to iterate!\n");
        }

        return &node->Value;
    }

    template<class Type>
    Iterator<Type> Iterator<Type>::operator++()
    {
        node = node->Link;

        return *this;
    }

    template<class Type>
    Iterator<Type> Iterator<Type>::operator++(int)
    {
        Iterator<Type> r(*this);
        ++r;

        return r;
    }

    template<class Type>
    bool Iterator<Type>::operator==(Iterator<Type> const& arg) const
    {
        return node == arg.node;
    }

    template<class Type>
    bool Iterator<Type>::operator!=(Iterator<Type> const& arg) const
    {
        return node != arg.node;
    }
}
