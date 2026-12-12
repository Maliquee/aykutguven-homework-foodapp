#ifndef PDKPROJECT_IREPOSITORY_H
#define PDKPROJECT_IREPOSITORY_H

// SOYUTLAMA: Tüm repository'lerin uyması gereken ortak arayüz.
// Şablon (template) sayesinde aynı arayüz User, Shop ve Order için kullanılır.
template <typename T>
class IRepository {
public:
    virtual ~IRepository() = default;

    virtual T* findById(int id) = 0;       // bulunamazsa nullptr
    virtual bool remove(int id) = 0;       // silindiyse true
    virtual void loadFromFile() = 0;
    virtual void saveToFile() const = 0;
};

#endif //PDKPROJECT_IREPOSITORY_H
