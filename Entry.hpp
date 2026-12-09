#pragma once
#include <cassert>

namespace Staccton
{
    // A type of block usually used for Hashtable, that holds a generic key and a generic value.
    template<class TKey, class TVal>
    struct Entry
    {
        TKey Key;
        TVal Value;

        // Initializes a new instance of Entry.
        Entry(TKey const& = TKey(), TVal const& = TVal());

        bool operator==(Entry<TKey, TVal> const&) const;
        bool operator!=(Entry<TKey, TVal> const&) const;
        bool operator <(Entry<TKey, TVal> const&) const;
        bool operator >(Entry<TKey, TVal> const&) const;
    };
}

namespace Staccton
{
    template<class TKey, class TVal>
    Entry<TKey, TVal>::Entry(TKey const& key, TVal const& val) : Key(key), Value(val)
    {

    }
}

namespace Staccton
{
    template<class TKey, class TVal>
    bool Entry<TKey, TVal>::operator==(Entry<TKey, TVal> const& arg) const
    {
        return Key == arg.Key && Value == arg.Value;
    }

    template<class TKey, class TVal>
    bool Entry<TKey, TVal>::operator!=(Entry<TKey, TVal> const& arg) const
    {
        return Key != arg.Key || Value != arg.Value;
    }

    template<class TKey, class TVal>
    bool Entry<TKey, TVal>::operator<(Entry<TKey, TVal> const& arg) const
    {
        return Key < arg.Key;
    }

    template<class TKey, class TVal>
    bool Entry<TKey, TVal>::operator>(Entry<TKey, TVal> const& arg) const
    {
        return Key > arg.Key;
    }
}
