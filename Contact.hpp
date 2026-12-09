#pragma once
#include <string>

namespace Staccton
{
    struct Contact
    {
        std::string Name;
        std::string Number;
        bool Type;

        Contact();
        Contact(std::string, std::string, bool);

        bool operator==(Contact const&) const;
        bool operator!=(Contact const&) const;
    };

    Contact::Contact() : Name(""), Number(""), Type(false)
    {

    }

    Contact::Contact(std::string name, std::string number, bool e) : Name(name), Number(number), Type(e)
    {

    }

    bool Contact::operator==(Contact const& arg) const
    {
        return Name == arg.Name && Number == arg.Number && Type == arg.Type;
    }

    bool Contact::operator!=(Contact const& arg) const
    {
        return Name != arg.Name || Number != arg.Number || Type != arg.Type;
    }
}
