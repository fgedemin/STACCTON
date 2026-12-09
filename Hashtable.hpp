#pragma once
#include "LinkedList.hpp"
#include "Entry.hpp"
#include "Hasher.hpp"
#include <cmath>
#include <stdexcept>

namespace Staccton
{
    // A data structure that provides entries of key-value pair, to be stored in a bucket. The way
    // of storing entries in a bucket is computed with a hashcode.
    template<class TKey, class TVal, class Hash = Hasher::Hash<TKey>>
    class Hashtable
    {
    private:
        const size_t minimumCapacity = 4;

        // provides a deep-copy of a Hashtable.
        // Time Complexity: O(n)
        void clone(Hashtable<TKey, TVal, Hash> const&);

        // Resizes and Rehashes the Hashtable.
        // Time Complexity O(n : average case), O(n^2 : worse case)
        void resize(size_t);

        // Returns the next prime of a current number.
        // Time Complexity: O(n)
        size_t nextPrime(size_t);

        // Determines if a number is a prime.
        // Time Complexity: O(n)
        bool isPrime(size_t);

    protected:
        LinkedList<Entry<TKey, TVal>>* buckets;
        size_t count;
        size_t capacity;

        // Minimum threshold value to decrease the Hashtable size
        float minLoadFactor;

        // Maximum threshold value to increase the Hashtable size
        float maxLoadFactor;

    public:
        // Initializes a new instance of Hashtable.
        Hashtable(size_t = 3, float = 2, float = 8);

        // A Copy Constructor that performs deep copy of a Hashtable.
        // Time Complexity: O(n : average case), O(n^2 : worst case)
        Hashtable(Hashtable<TKey, TVal, Hash> const&);
        ~Hashtable();

        // Performs deep-copy of a Hashtable.
        // Time Complexity: O(n : average case), O(n^2 : worst case)
        Hashtable<TKey, TVal, Hash>& operator=(Hashtable<TKey, TVal, Hash> const&);

        // Returns a value stored in the Hashtable.
        // Searching Algorithm: Hashing (Bucket access), Linear (Bucket traversal)
        // Time Complexity: O(1 : average case), O(n : worst case)
        TVal operator[](TKey const&) const;

        // Inserts an entry to a Hashtable.
        // Searching Algorithm: Hashing (Bucket access)
        // Time Complexity: O(1 : average case), O(n : worst case)
        void Add(TKey const&, TVal const&);

        // Replaces an existing entry to a Hashtable.
        // Searching Algorithm: Hashing (Bucket access)
        // Time Complexity: O(1 : average case), O(n : worst case)
        void Replace(TKey const&, TKey const&, TVal const&);

        // Removes an existing entry to a Hashtable.
        // Time Complexity: O(1 : average case), O(n : worst case)
        void Remove(TKey const&);

        // Checks if a Key exist in a Hashtable.
        // Searching Algorithm: Hashing (Bucket access), Linear (Bucket traversal)
        // Time Complexity: O(1 : average case), O(n : worst case)
        bool ContainsKey(TKey const&) const;

        // Checks if a Hashtable is empty.
        // Time Complexity: O(1)
        bool IsEmpty() const;

        // Returns the current count of a Hashtable.
        // Time Complexity: O(1)
        size_t Count() const;

        // Returns the capacity of a Hashtable.
        // Time Complexity: O(1)
        size_t Capacity() const;

        // Returns the load factor value of a Hashtable. (count * (maxLoadFactor * capacity))
        // Time Complexity: O(1)
        float LoadFactor() const;

        // Clears the Hashtable.
        // Time Complexity: O(n : average case), O(n^2 : worst case)
        void Clear();

        // Converts this Hashtable to a LinkedList.
        // Time Complexity: O(n : average case), O(n^2 : worst case)
        LinkedList<Entry<TKey, TVal>> ToLinkedList();
    };
}

namespace Staccton
{
    template<class TKey, class TVal, class Hash>
    void Hashtable<TKey, TVal, Hash>::resize(size_t size)
    {
        size_t prevSize = capacity;
        capacity = nextPrime(size);

        LinkedList<Entry<TKey, TVal>>* temp = buckets;
        buckets = new LinkedList<Entry<TKey, TVal>>[capacity]();

        for (size_t i = 0; i < prevSize; i++)
        {
            for (auto entry : temp[i])
            {
                buckets[Hash(entry.Key) % capacity].Add(entry);
            }
        }

        delete[] temp;
    }

    template<class TKey, class TVal, class Hash>
    size_t Hashtable<TKey, TVal, Hash>::nextPrime(size_t num)
    {
        for (num; !isPrime(num); num++);

        return num;
    }

    template<class TKey, class TVal, class Hash>
    bool Hashtable<TKey, TVal, Hash>::isPrime(size_t num)
    {
        for (size_t i = 2; i <= (size_t)sqrt(num); i++)
        {
            if (num % i == 0)
            {
                return false;
            }
        }

        return true;
    }
}

namespace Staccton
{
    template<class TKey, class TVal, class Hash>
    Hashtable<TKey, TVal, Hash>::Hashtable(size_t size, float minLoad, float maxLoad)
    {
        capacity = nextPrime(size);
        minLoadFactor = minLoad;
        maxLoadFactor = maxLoad;
        count = 0;

        buckets = new LinkedList<Entry<TKey, TVal>>[capacity]();
    }

    template<class TKey, class TVal, class Hash>
    Hashtable<TKey, TVal, Hash>::Hashtable(Hashtable<TKey, TVal, Hash> const& table)
    {
        operator=(table);
    }

    template<class TKey, class TVal, class Hash>
    Hashtable<TKey, TVal, Hash>::~Hashtable()
    {
        delete[] buckets;
    }
}

namespace Staccton
{
    template<class TKey, class TVal, class Hash>
    Hashtable<TKey, TVal, Hash>& Hashtable<TKey, TVal, Hash>::operator=(Hashtable<TKey, TVal, Hash> const& table)
    {
        if (this != &table)
        {
            clone(table);
        }

        return *this;
    }

    template<class TKey, class TVal, class Hash>
    TVal Hashtable<TKey, TVal, Hash>::operator[](TKey const& key) const
    {
        size_t index = Hash(key) % capacity;

        for (auto entry : buckets[index])
        {
            if (key == entry.Key)
            {
                return entry.Value;
            }
        }

        throw std::runtime_error("\n # ERROR # Key does not exist! Method failed to execute.\n");
    }
}

namespace Staccton
{
    template<class TKey, class TVal, class Hash>
    void Hashtable<TKey, TVal, Hash>::clone(Hashtable<TKey, TVal, Hash> const& table)
    {
        if (!IsEmpty())
        {
            Clear();
        }

        delete[] buckets;
        capacity = table.capacity;
        count = table.count;
        minLoadFactor = table.minLoadFactor;
        maxLoadFactor = table.maxLoadFactor;
        buckets = new LinkedList<Entry<TKey, TVal>>[capacity]();

        if (!table.IsEmpty())
        {
            for (size_t i = 0; i < capacity; i++)
            {
                if (table.buckets[i].IsEmpty())
                {
                    continue;
                }

                buckets[i] = table.buckets[i];
            }
        }
    }

    template<class TKey, class TVal, class Hash>
    void Hashtable<TKey, TVal, Hash>::Add(TKey const& key, TVal const& val)
    {
        size_t index = Hash(key) % capacity;

        if (!buckets[index].IsEmpty())
        {
            if (ContainsKey(key))
            {
                throw std::runtime_error("\n # ERROR # Key already exist! Method failed to execute.\n");
            }
        }

        buckets[index].Add(Entry<TKey, TVal>(key, val));
        count++;

        if (count >= maxLoadFactor * capacity)
        {
            resize(capacity * 2);
        }
    }

    template<class TKey, class TVal, class Hash>
    void Hashtable<TKey, TVal, Hash>::Replace(TKey const& oldKey, TKey const& newKey, TVal const& val)
    {
        size_t oIndex = Hash(oldKey) % capacity;
        size_t nIndex = Hash(newKey) % capacity;

        Remove(oldKey);
        Add(newKey, val);
    }

    template<class TKey, class TVal, class Hash>
    void Hashtable<TKey, TVal, Hash>::Remove(TKey const& key)
    {
        if (IsEmpty())
        {
            throw std::runtime_error("\n # ERROR # Container is empty! Method failed to execute.\n");
        }

        size_t index = Hash(key) % capacity;
        Entry<TKey, TVal> foundVal;

        for (auto entry : buckets[index])
        {
            if (key == entry.Key)
            {
                foundVal = entry;
                break;
            }
        }

        if (foundVal != Entry<TKey, TVal>())
        {
            buckets[index].Remove(foundVal);
            count--;

            if (capacity > minimumCapacity && count <= minLoadFactor * capacity)
            {
                resize(capacity / 2);
            }
        }
        else
        {
            throw std::runtime_error("\n # ERROR # Key does not exist! Method failed to execute.\n");
        }
    }

    template<class TKey, class TVal, class Hash>
    bool Hashtable<TKey, TVal, Hash>::ContainsKey(TKey const& key) const
    {
        if (IsEmpty())
        {
            throw std::runtime_error("\n # ERROR # You don't have items to be compared in the table!\n");
        }

        size_t index = Hash(key) % capacity;

        for (auto entry : buckets[index])
        {
            if (entry.Key == key)
            {
                return true;
            }
        }

        return false;
    }

    template<class TKey, class TVal, class Hash>
    bool Hashtable<TKey, TVal, Hash>::IsEmpty() const
    {
        return count == 0;
    }

    template<class TKey, class TVal, class Hash>
    size_t Hashtable<TKey, TVal, Hash>::Count() const
    {
        return count;
    }

    template<class TKey, class TVal, class Hash>
    size_t Hashtable<TKey, TVal, Hash>::Capacity() const
    {
        return capacity;
    }

    template<class TKey, class TVal, class Hash>
    float Hashtable<TKey, TVal, Hash>::LoadFactor() const
    {
        return (float)count / (maxLoadFactor * (float) capacity);
    }

    template<class TKey, class TVal, class Hash>
    void Hashtable<TKey, TVal, Hash>::Clear()
    {
        delete[] buckets;

        count = 0;
        capacity = 3;

        buckets = new LinkedList<Entry<TKey, TVal>>[capacity]();
    }
}

namespace Staccton
{
    template<class TKey, class TVal, class Hash>
    LinkedList<Entry<TKey, TVal>> Hashtable<TKey, TVal, Hash>::ToLinkedList()
    {
        LinkedList<Entry<TKey, TVal>> returnVal;

        for (size_t i = 0; i < capacity; i++)
        {
            for (auto entry : buckets[i])
            {
                returnVal.Add(entry);
            }
        }

        return returnVal;
    }
}
