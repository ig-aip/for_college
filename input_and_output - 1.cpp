
#include <iostream>
#include <cmath>

double func() {
    double number1;
    double number2;
    double number;

    std::cout << "please input first number: ";
    std::cin >> number1;

    std::cout << "please input second number: ";
    std::cin >> number2;

    if (number1 > number2) number = number1;
    else  number = number2; 
    double result = -sin(number - 5);

    std::cout << "result: " <<  result<< std::endl;
    return result;
}

int main()
{
    func();
}
