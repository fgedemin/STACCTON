#pragma once
#include <string>

namespace Staccton
{
    namespace Hasher
    {
        // A simple algorithm that computes a hash of a certain object.
        // This is a must-have for Hashtable.
        template<class Key>
        struct Hash
        {
        private:
            size_t hashCode;
        public:
            Hash(Key const&);

            operator size_t() const;
        };
    }

    namespace Hasher
    {
        template<class Key>
        Hash<Key>::operator size_t() const
        {
            return hashCode;
        }

        template<>
        Hash<int>::Hash(int const& key)
        {
            hashCode = key;
        }

        template<>
        Hash<std::string>::Hash(std::string const& key)
        {
            hashCode = 0;

            for (auto ch : key)
            {
                hashCode += (31 * ch);
            }
        }

        template<>
        Hash<bool>::Hash(bool const& key)
        {
            hashCode = key ? 1231 : 1237;
        }
    }
}
