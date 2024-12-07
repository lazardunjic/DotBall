#ifndef MODE_HPP
#define MODE_HPP

#include <QString>

class Mode
{
public:
    Mode();
    virtual bool isGameOver() const = 0;
    virtual QString getModeInfo() const = 0;
    virtual ~Mode();
};


#endif
