#ifndef MODE_HPP
#define MODE_HPP

#include <QObject>
#include <QString>

class Mode : public QObject
{
    Q_OBJECT // Obavezno za rad sa metaobjektnim sistemom

public:
    Mode(QObject* parent = nullptr);
    virtual bool isGameOver() const = 0;
    virtual QString getModeInfo() const = 0;
    virtual void setParameters(int param) = 0; // Apstraktna metoda za podešavanje parametara
    virtual ~Mode();

protected:
        Mode& operator=(const Mode& other);
};

#endif // MODE_HPP
