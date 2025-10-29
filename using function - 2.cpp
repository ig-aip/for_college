// using function - 2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <cmath>

double func(double number) {
    return -sin(number - 5);
}

void funcConsoleView(double& number) {
    std::cout << "Please input a number: ";
    std::cin >> number;
    std::cout << " -sin(" << number << " - 5) = " << func(number) << std::endl;
    std::cout << "you want restart 1 - yes , 0 - no:";
    std::cin >> number;
    while (true)
    {
        if (number != 1 && number != 0) {
            std::cout << "you want restart 1 - yes , 0 - no:";
            std::cin >> number;
        }
        else {
            break;
        }
    }

}

void consoleFunc() {
    while (true) {
        double number;
        funcConsoleView(number);
        if (number == 0) return;
    }

}

double recursConsoleFuc() {
    double number;
    int choose;
    std::cout << "Please input number: ";
    std::cin >> number;
    double result = func(number);
    std::cout << " -sin(" << number << " - 5) = " << func(number) << std::endl;


    std::cout << "you want restart 1 - yes , 0 - no:";
    std::cin >> choose;

    if (choose) {
        result += recursConsoleFuc();
    }

    return result;
}

int main()
{
    std::cout << "All sums: " << recursConsoleFuc() << std::endl;

}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
