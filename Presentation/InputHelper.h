#ifndef PDKPROJECT_INPUTHELPER_H
#define PDKPROJECT_INPUTHELPER_H

#include <string>

// Kullanıcıdan güvenli giriş okuma. Hatalı girişte tekrar sorar.
class InputHelper {
private:
    static void exitIfInputClosed();

public:
    static int readInt(const std::string& prompt, int min, int max);
    static double readDouble(const std::string& prompt, double min);
    static std::string readString(const std::string& prompt);   // boş olamaz, '|' içeremez
    static bool readYesNo(const std::string& prompt);
};

#endif //PDKPROJECT_INPUTHELPER_H
