#include <iostream>
#include <string>

class Account {
    std::string nameScore;
    int saldo = 0;
    int wasted = 0;
    int earned = 0;
    int remains = 0;
    static int AllMoney;;

public:
    Account(int _saldo) : saldo(_saldo) {
        AllMoney = _saldo;
    }


    void expendes(int _wasted) {
        wasted += _wasted;
        AllMoney -= _wasted;
    }

    void earn(int _earned) {
        earned += _earned;
        AllMoney += _earned;
    }

    static std::string hello() {
        return "Hello from us bank !!";
    }



};


class Bank {
    double bankPercent = 5;
public:

    double getBankPercent() {
        return bankPercent;
    }

    virtual void getProcent(double sum) {
        std::cout << "your Procents on stavka 5%: " << sum * (bankPercent / 100) << std::endl;
    }
};

class microBank : Bank {
    double microPercent = 10;
    double allPercent = microPercent + Bank::getBankPercent();
 

public:
    microBank(double _microPercent) : microPercent(_microPercent){}

    void getProcent(double sum) override {
        std::cout << "your Procents on stavka " << allPercent<<"%: " << sum * ((microPercent + Bank::getBankPercent() ) / 100) << std::endl;
    }
};

int main()
{
    Bank b;
    b.getProcent(25);

    microBank microb(15);
    microb.getProcent(100);
}
