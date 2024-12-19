#include "mode.h"

Mode::Mode(QObject* parent)
    : QObject(parent) // Poziv konstruktora QObject-a
{}

Mode::~Mode() {}

Mode &Mode::operator=(const Mode &other)
{
    if (this == &other) {
        return *this;
    }

    QObject::setParent(other.parent());
    return *this;
}
