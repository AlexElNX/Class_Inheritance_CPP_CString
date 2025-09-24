#include <iostream>
#include <string>
#include <cstring>
#include <cmath>

class Pet
{
protected:
    std::string name_;
    int age_;
    float weight_;
    std::string color_;
    Pet(std::string name, int age, float weight, std::string color) : name_{ name }, age_{ age }, weight_{ weight }, color_{ color } {}
    friend std::ostream& operator<<(std::ostream& os, const Pet& pet)
    {
        os << "Pet info:\n"
            << "Name: " << pet.name_ << std::endl
            << "Age: " << pet.age_ << std::endl
            << "Weight: " << pet.weight_ << std::endl
            << "Color: " << pet.color_ << std::endl;
        return os;
    }
};

class Dog : public Pet
{
    std::string breed_;
public:
    Dog(std::string name, int age, float weight, std::string color, std::string breed) : Pet(name, age, weight, color), breed_{ breed } {}
    friend std::ostream& operator<<(std::ostream& os, const Dog& dog)
    {
        os << (Pet)dog << "Breed: " << dog.breed_ << std::endl;

        return os;
    }
};

class Cat : public Pet
{
    bool isIndoor_;
public:
    Cat(std::string name, int age, float weight, std::string color, bool isIndoor) : Pet(name, age, weight, color), isIndoor_{ isIndoor } {}
    friend std::ostream& operator<<(std::ostream& os, const Cat& cat)
    {
        os << (Pet)cat << "Indor: " << cat.isIndoor_ << std::endl;

        return os;
    }
};

class Parrot : public Pet
{
    std::string species_;
public:
    Parrot(std::string name, int age, float weight, std::string color, std::string species) : Pet(name, age, weight, color), species_{ species } {}
    friend std::ostream& operator<<(std::ostream& os, const Parrot& parrot)
    {
        os << (Pet)parrot << "Species: " << parrot.species_ << std::endl;

        return os;
    }
};




class Line
{
protected:
    char line_[1000]{};
    size_t lSize;
public:
    Line() : lSize{1000}
    {
        strcpy_s(line_, lSize, " ");
    }

    Line(const char line[]) : lSize{ 1000 }
    {
        strcpy_s(line_, lSize, line);
    }

    Line(const Line& rhs)
    {
        strcpy_s(line_, lSize, rhs.line_);
    }
    Line& operator=(const Line& rhs)
    {
        if (this == &rhs) return *this;
        strcpy_s(line_, lSize, rhs.line_);
        return *this;
    }

    size_t size()
    { 
        return strlen(line_);
    }

    void clear()
    {
        strcpy_s(line_, 1, "\0");
    }
    friend std::ostream& operator<<(std::ostream& os, const Line& line)
    {
        os << "Line: " << line.line_ << std::endl;
        return os;
    }
    Line operator+(const Line& rhs)
    {
        Line lhs;
        strcpy_s(lhs.line_, lSize, line_);
        strcat_s(lhs.line_, lSize, rhs.line_);
        return lhs;
    }
    Line& operator+=(Line& rhs)
    {
        strcat_s(this->line_, lSize, rhs.line_);
        return *this;
    }
    bool operator==(Line& rhs)
    {
        return strcmp(line_, rhs.line_);
    }
    bool operator!=(Line& rhs)
    {
        return !(*this == rhs);
    }


    ~Line()
    {
        "Line destructor";
    }
};

class BitLine : public Line
{
public:
    BitLine() : Line() 
    {
        lSize = 1000;
    }
    BitLine(const char line[])
    {
        lSize = 1000;
        bool contains = false;
        for (int i{}; i < strlen(line); ++i)
        {
            if(line[i] < 48 || line[i] > 49) contains = true;
        }
        if (contains)
        {
            strcpy_s(line_, lSize, "");
        }
        else
        {
            strcpy_s(line_, lSize, line);
        }
    }
    BitLine(const BitLine& rhs)
    {
        strcpy_s(line_, lSize, rhs.line_);
    }

    BitLine& operator=(const BitLine& rhs)
    {
        if (this == &rhs) return *this;
        strcpy_s(line_, lSize, rhs.line_);
        return *this;
    }

    BitLine operator+(BitLine& rhs)
    {
        BitLine lhs;
        strcpy_s(lhs.line_, lSize, line_);
        strcat_s(lhs.line_, lSize, rhs.line_);
        return lhs;
    }
    BitLine& operator+=(BitLine& rhs)
    {
        strcat_s(this->line_, lSize, rhs.line_);
        return *this;
    }
    friend std::ostream& operator<<(std::ostream& os, const BitLine& line)
    {
        os << (Line)line.line_;
        return os;
    }
    bool operator==(BitLine& rhs)
    {
        return strcmp(line_, rhs.line_);
    }
    bool operator!=(BitLine& rhs)
    {
        return !(*this == rhs);
    }


    ~BitLine()
    {
        "BitLine destructor";
    }
};
int main()
{
    Dog dog("Bobik", 3, 25, "white", "husky");
    std::cout << dog;



    BitLine bit("10110");
    BitLine bit2("sdfsfdf");
    BitLine bit3 = bit + bit2;


    Line line("Line");
    Line line2("Line2");
    std::cout << line;
    std::cout << "Size: " << line.size() << std::endl;

    std::cout << bit;
    std::cout << bit2;
    std::cout << bit3;

    bit += bit3;
    std::cout << bit;

    std::cout << (bit != bit2) << "\n";

    std::cout << (line != line2);

    
}
