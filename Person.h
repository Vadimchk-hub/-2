#ifndef PERSON_H
#define PERSON_H

class PERSON {
protected:
    char* fullName;
public:
    PERSON();
    PERSON(const char* name);
    PERSON(const PERSON& other);
    virtual ~PERSON();

    // Перегруженный оператор присваивания (глубокая копия)
    PERSON& operator=(const PERSON& other);

    void setFullName(const char* name);
    const char* getFullName() const;
};
#endif
