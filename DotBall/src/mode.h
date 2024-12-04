#ifndef MODE_HPP
#define MODE_HPP

class Mode
{
public:
    Mode();
    virtual bool isGameOver() const = 0;

    virtual ~Mode();
};


#endif
