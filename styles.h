#ifndef STYLES_H
#define STYLES_H

#include <QString>

class Styles {
public:
    static QString getMainStylesheet();
    static QString getWelcomeScreenStylesheet();
    static QString getFormStylesheet();
    static QString getButtonStylesheet();
    static QString getTableStylesheet();
    
private:
    static const QString PRIMARY_COLOR;
    static const QString SECONDARY_COLOR;
    static const QString ACCENT_COLOR;
    static const QString BACKGROUND_COLOR;
    static const QString TEXT_COLOR;
    static const QString BORDER_COLOR;
};

#endif // STYLES_H
