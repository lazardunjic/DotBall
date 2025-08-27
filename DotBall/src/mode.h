#ifndef MODE_HPP
#define MODE_HPP

#include <QObject>
#include <QString>

class Game;

class Mode : public QObject
{
    Q_OBJECT // Obavezno za rad sa metaobjektnim sistemom

public:
    Mode(QObject* parent = nullptr);
    virtual bool isGameOver(const Game& game) const = 0;
    virtual const char* name() const = 0;
    virtual ~Mode();

protected:
    Mode& operator=(const Mode& other);
};

#endif // MODE_HPP
