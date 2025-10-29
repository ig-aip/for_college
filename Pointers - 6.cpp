#include <iostream>
#include <sstream>
#include <string>

template <typename T>
void viewArr(T* ptr, int size) {
    std::cout << "arr: ";
    for (int i = 0; i < 6; ++i) {
        std::cout << ptr[i] << " ";
    }
    std::cout << std::endl;
}


void inputArr(int*ptr, int size) {
    int element;
    for (int i = 0; i < size; ++i) {
        std::cout << "please input number: ";
        std::cin >> element;
        ptr[i] = element;
    }
}

void evenOddSwap(int* ptr, int size) {
    viewArr(ptr, size);

    for (int i = 0; i < size; i += 2) {
        std::swap(ptr[i], ptr[i + 1]);
    }

    viewArr(ptr, size);
}

void decrement(int x) {
    --x;
}

void decrement(int* x) {
    --*x;
}


struct Xiomi {
private:
    int diagonal;
    int procFreq;

public:

    Xiomi(int _diagonal, int _procFreq) : diagonal(_diagonal), procFreq(_procFreq) {

    }

    std::string showXiomi() {
        std::ostringstream os;
        os << "Xiomi with diagonal: " << diagonal << "With processor frequency: " << procFreq << "Ghz.";
        return os.str();
    }
};

struct Iphone {
private:
    int diagonal;
    int procFreq;

public:

    Iphone(int _diagonal, int _procFreq) : diagonal(_diagonal), procFreq(_procFreq) {

    }

    std::string showIphone() {
        std::ostringstream os;
        os << "Iphone with diagonal: " << diagonal << " With processor frequency: " << procFreq << "Ghz.";
        return os.str();
    }
};


int main()
{
    /*
    int* ptr = new int[6] {};
    inputArr(ptr, 6);
    evenOddSwap(ptr, 6);

    int x = 156;
    decrement(x);
    std::cout << x << std::endl;

    decrement(&x);
    std::cout << x << std::endl;
    */


    std::string(Xiomi:: * showX)() = &Xiomi::showXiomi;
    std::string(Iphone:: * showI)() = &Iphone::showIphone;

    std::cout << (Xiomi{ 44, 102 }.*showX)() << std::endl;
    std::cout << (Iphone{ 1, 1 }.*showI)() << std::endl;


}

