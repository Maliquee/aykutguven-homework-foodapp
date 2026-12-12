#ifndef PDKPROJECT_FILEHELPER_H
#define PDKPROJECT_FILEHELPER_H

#include <string>
#include <vector>

// Dosya satırlarını ayırmak için küçük yardımcı sınıf
class FileHelper {
public:
    // "a|b|c" -> {"a", "b", "c"}
    static std::vector<std::string> split(const std::string& line, char delimiter);
};

#endif //PDKPROJECT_FILEHELPER_H
