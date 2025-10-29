#include <iostream>
#include <string>

class Car {
private:
    std::string name;
    int speed;

public:
    Car(std::string _name, int _speed) : name(_name), speed(_speed){}

    int getSpeed() const {
        return speed;
    }

    bool operator==(const Car& rhs)const {
        return this->speed == rhs.speed;
    }

    bool operator>(const Car& rhs)const {
        return this->speed > rhs.speed;
    }

    bool operator<(const Car& rhs)const {
        return this->speed < rhs.speed;
    }

};



class Account {
private:
    std::string name;
    int remainder = 0; // - Остаток
    int wasting = 0; // - Расход
    int earnings = 0; // - Доход

public:

    Account(int _remainder, int _wasting, int _earnings) : remainder(_remainder), wasting(_wasting), earnings(_earnings) {

    }
    
    int getReamainder() const {
        return remainder;
    }

    int getWasting() const {
        return wasting;
    }

    int getEarnings() const {
        return earnings;
    }

    int getReamainder() {
        return remainder;
    }

    int getWasting() {
        return wasting;
    }

    int getEarnings() {
        return earnings;
    }

    Account& operator++() {
        earnings += 1; return *this;
    }

    Account operator++(int) {
        Account ac{ *this };
        ++(*this);
        return ac;
    }

    Account& operator--() {
        wasting += 1; return *this;
    }

    Account operator--(int) {
        Account ac(*this);
        --(*this);
        return ac;
    }


    Account& operator+(int numb) {
        if (numb >= 0) {
            this->earnings += numb;
        }
        else {
            this->wasting += numb * -1;
        }

        return *this;
    }


};


std::ostream& operator <<(std::ostream& os, const Account& ac) {
    os << "remainder: " << ac.getReamainder() << " \n" <<
        "wasting: " << ac.getWasting() << " \n" <<
        "earnings: " << ac.getEarnings() << "\n";
    return os;
}


int main()
{
    Car lamgorgini("lamborgini", 15);
    Car xiaomi("loveChina", 15);
    Car lada("lada", 115);

    if (lada > lamgorgini) {
        std::cout << " lada > lamborgini" << std::endl;
    }
    if (xiaomi == lamgorgini) {
        std::cout << " LoveChina == lamborgini" << std::endl;
    }
    if (xiaomi < lada) {
        std::cout << " LoveChina < lada" << std::endl;
    }

    Account ac(4, 54,44);
    std::cout << --ac + -10 << std::endl;
}

