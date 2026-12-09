#pragma once
#include <cassert>

namespace Staccton
{
    // A generic block that holds a value and the next generic block.
    template<class Type>
    struct Node
    {
        Type Value;
        Node<Type>* Link;

        // Creates a new instance of Node.
        Node();
        // Creates a new instance of Node.
        Node(Type const&, Node<Type>* const&);

        bool operator==(Node<Type> const&) const;
        bool operator!=(Node<Type> const&) const;
    };

    template<class Type>
    Node<Type>::Node() : Value(Type()), Link(nullptr)
    {

    }

    template<class Type>
    Node<Type>::Node(Type const& value, Node<Type>* const& link) : Value(value), Link(link)
    {

    }

    template<class Type>
    bool Node<Type>::operator==(Node<Type> const& arg) const
    {
        return Value == arg.Value && Link == arg.Link;
    }

    template<class Type>
    bool Node<Type>::operator!=(Node<Type> const& arg) const
    {
        return Value != arg.Value || Link != arg.Link;
    }
}
