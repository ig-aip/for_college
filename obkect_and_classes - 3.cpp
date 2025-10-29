#include <iostream>
#include <chrono>
#include <string>
#include <locale>
#include <vector>
#include <thread>
#include <Windows.h>




class thingsGroup {
protected:
    class operation {
        std::string name_operation;
        int value_operation;
        std::chrono::system_clock::time_point time_stamp;
        bool success;
    public:
        operation(std:: string _name_operation, int _value_operation, bool _success) :
            name_operation(_name_operation), value_operation(_value_operation), time_stamp(std::chrono::system_clock::now() + std::chrono::hours{3}), success(_success) {}

        std::string getName() {
            return name_operation;
        }

        int getValue() {
            return value_operation;
        }

        std::chrono::system_clock::time_point getTime() {
            return time_stamp;
        }

        bool isSuccess() {
            return success;
        }
    };

    std::vector<operation> logs;
    std::string name;
    int count = 1;
    std::chrono::year_month_day time_getted;
    int selledCount;
    int writeOffCount = 1;
    int balance;
    


public:

    thingsGroup() {}

    thingsGroup(std::string _name, int _count, int _selledCount, int _writeOffCount) :
        name(_name), count(_count), time_getted(std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now() + std::chrono::hours{ 3 })),
        selledCount(_selledCount), writeOffCount(_writeOffCount), balance(count - selledCount - writeOffCount)
    {
        try
        {
            if (writeOffCount + selledCount > count) throw std::exception{ "Ошибка ввода проданных или списанных товаров" };
            std::cout << dateString() << " Создана партия \"" << name << "\" всего товаров: " << count << ", проданных: " << selledCount << ", списанных: " << writeOffCount << ", остаток: " << balance << '\n' << std::endl;;
        }
        catch (const std::exception& ex)
        {
            std::cerr << ex.what() << std::endl;
            std::terminate();
        }
    }

    void afterOperation(std::string op_name, int op_value, bool success) {
        std::cout<< "Товаров после операции осталось : " << balance << std::endl;
        logs.emplace_back(operation{ op_name, op_value, success });
    }

    void afterFailOperation(std::string op_name, int op_value, bool success) {
        logs.emplace_back(operation{ op_name, op_value, success });
    }

    void formatedLogOperationView() { //  красивенько выводит логи
        for (int i = 0; i < logs.size(); ++i) {
            std::chrono::hh_mm_ss microTime{ std::chrono::floor<std::chrono::seconds>(logs[i].getTime() - std::chrono::floor<std::chrono::days>(logs[i].getTime()) )};
            std::chrono::year_month_day macroTime{ std::chrono::floor<std::chrono::days>(logs[i].getTime()) };

            std::cout << "[" << macroTime.year() << "-" << macroTime.month() << "-" << macroTime.day() << " " <<
                microTime.hours() << ":" << microTime.minutes() << ":" << microTime.seconds() << "] - операция:" <<
                logs[i].getName() << ", количество товаров: " << logs[i].getValue() <<
                ", результат: " << ((logs[i].isSuccess() == 1) ? "успех" : "провал") << std::endl;
        }
    }

    void formatedLogOperationView(int indx) {

        std::chrono::hh_mm_ss microTime{ std::chrono::floor<std::chrono::seconds>(logs[indx].getTime()) - std::chrono::floor<std::chrono::days>(logs[indx].getTime()) };
        std::chrono::year_month_day macroTime{ std::chrono::floor<std::chrono::days>(logs[indx].getTime()) };

        std::cout << "[" << macroTime.year() << "-" << macroTime.month() << "-" << macroTime.day() << " " <<
            microTime.hours() << ":" << microTime.minutes() << ":" << microTime.seconds() << "] - операция:" <<
            logs[indx].getName() << ", количество товаров: " << logs[indx].getValue() <<
            ", резудьтат: " <<logs[indx].isSuccess() << std::endl;
       
    }


    virtual std::string getName() {
        return name;
    }



    void getAllLogs() {
        std::cout << "-----Полный отчет по операциям----- " << std::endl;

        formatedLogOperationView();

        getCount();
        getBalance();
        std::cout << "-----Конец полного отчета-----" << std::endl;
    }

    int getLogsSize() {
        return logs.size();
    }

    operation getLog(int indx) {
        return logs[indx];
    }

    std::vector<operation> getLogs() {
        return logs;
    }

    int getWriteOffCount() {
        std::cout << "Количество списанного товара: " << writeOffCount << std::endl;
        return writeOffCount;
    }

    int getCount() {
        std::cout << "Количество всего товара: " << count <<std::endl;
        return count;
    }

    int getBalance() {
        std::cout << "Количество оставшегося товара: " << balance << std::endl;
        return balance;
    }

    int getBalanceValue() {
        return balance;
    }

    int getSelledCount() {
        std::cout << "Количество проданного товара: " << selledCount << std::endl;
        return selledCount;
    }

    bool saled(int saled = 1) {
        if (saled <= balance) {
            writeOffCount += saled;
            balance -= saled;
            std::cout << "\n-продажа \"" << name << "\"- было продано " << saled << ((saled > 1) ? " товаров. " : " товар. ")<< std::endl;
            afterOperation("saled", saled, true);
            return true;
        }
        else {
            std::cout << "Нету нужного количетсва товаров для продажи." << "\nТребуете продать: " << saled << ".  Товаров в наличии: " << balance << std::endl;
            afterFailOperation("saled", saled, false);
            return false;
        }
    }



    bool writeOff(int writeOff = 1) {
        if (writeOff <= balance) {
            writeOffCount += writeOff;
            balance -= writeOff;
            std::cout << "\n-списание \""  << name << "\"- было списано " << writeOff << ((writeOff > 1) ? " товаров. " : " товар. ") << std::endl;
            afterOperation("writeOff", writeOff, true);
            return true;
        }
        else {
            std::cout << "Нету нужного количетсва товаров для списывания." << "\nТребуете списать: " << writeOff << ".  Товаров в наличии: " << balance << std::endl;
            return false;
        }
        
    }

    bool operationDo(std::string name, int value = 1) {
        if (name == "saled") { return saled(value); }
        else if (name == "writeOff") { return writeOff(value); }
        else {
            std::cout << "Не найдено подходящей операции." << std::endl;
        }
    }

    std::chrono::year_month_day date() {
        return time_getted;
    }

    std::chrono::year_month_day dateView() {
        std::cout << "[День: " << time_getted.day() << ", месяц: " << time_getted.month() << ", год: " << time_getted.year() << "]" << std::endl;
        return time_getted;
    }

    std::string dateString() {
        std::ostringstream os;
        os << "[День: " << time_getted.day() << ", месяц: " << time_getted.month() << ", год: " << time_getted.year() << "]";
        return os.str();
    }
};


class customThingsGroup : public thingsGroup{
public:
    customThingsGroup() {
        std::cout << "Ручная инициализация партии: " << std::endl;

        std::cout << "Имя: ";
        std::cin >> std::ws;
        std::getline(std::cin, name);

        std::cout << "Количество всего товаров: ";
        std::cin >> count;
          
        std::cout << "Количество проданного товара: ";
        std::cin >> selledCount;

        std::cout << "Количество списанного товара: ";
        std::cin >> writeOffCount;

        time_getted = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now() + std::chrono::hours{ 3 });

        try
        {
            if (writeOffCount + selledCount > count) throw std::exception{ "Ошибка ввода проданных или списанных товаров" };
            else { balance = count - writeOffCount - selledCount;  }
            std::cout << dateString() << " Создана партия \"" << name << "\" всего товаров: " << count << ", проданных: " << selledCount << ", списанных: " << writeOffCount << ", остаток: " << balance << '\n';;
        }
        catch (const std::exception& ex)
        {
            std::cerr << ex.what() << std::endl;
            std::terminate();
        }
    }
};

class Test {
    void failedTest() {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12);
        std::cout << "\tВывод Теста: Тест НЕ пройден" << std::endl;
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
    }

    void failedTest(std::string msg) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12);
        std::cout << "\tВывод Теста: Тест НЕ пройден - " << msg <<std::endl;
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
    }

    void completeTest() {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);
        std::cout << "\tВывод Теста: Тест пройден" << std::endl;
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
    }

    void viewTestBegin(std::string msg) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 3);
        std::cout << "\t"<< msg << std::endl;
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
    }
    template <typename T>
    void viewTestBegin(std::string msg, T arg1) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 3);
        std::cout << "\t"<< msg << arg1 << std::endl;
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
    }

    void waitingFor(int waiting) {
        std::cout << "Ждем: ";
        for (int i = 1; i <= waiting; ++i)
        {
            std::this_thread::sleep_for(std::chrono::seconds{ 1 });
            std::cout << i << "sec.. ";
        }
        std::cout << std::endl;
    }

public:




    bool timeTest(thingsGroup& group, int waiting = 3) { // тест на то что операции берут корректное время;
        viewTestBegin("--Тест на время с ожиданем: ", waiting);

        thingsGroup testGroup("test", 100, 10, 10);
        if (!(testGroup.date() == std::chrono::year_month_day(std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now() ) ) ) ) 
        {
            failedTest("Провален тест на совпадение даты дней");
            return false;
        }

        std::cout << "замеряем время у первой операции" << std::endl;
        if (group.saled()) 
        {
            waitingFor(waiting);
        }
        else
        {
            failedTest("не хватает товаров для первой операции");
            return false;
        }

        if (group.writeOff()) 
        {
            auto start = std::chrono::floor<std::chrono::seconds>(group.getLog(group.getLogsSize() - 2).getTime());
            auto end = std::chrono::floor<std::chrono::seconds>(group.getLog(group.getLogsSize() - 1).getTime() - std::chrono::seconds{ waiting });
            auto soSo = std::chrono::milliseconds{ 50 };
            if ( (start > end ? start - end : end - start) <= soSo) {
                completeTest();
            }
            else 
            {
                failedTest("Временные точки не совпадают с действительностью");
                return false;
            }
        }
        else 
        {
            std::cout << "\tВывод Теста: Тест НЕ пройден, не хватает товаров для второй операции" << std::endl;
            return false;
        }

        return true; 
    }

    bool testCorrectOperationLogPush(thingsGroup& group) { // тест на то что логи рпавильно работают
        viewTestBegin("--Тест на совпадение логов с действительностью--");
        group.saled();
        group.writeOff(2);
        group.saled(2);
        group.writeOff();

        if (!(group.getLog(0).getName() == "saled" && group.getLog(0).getValue() == 1)) { failedTest("логи не отображают действительность"); return false; }
        if (!(group.getLog(1).getName() == "writeOff" && group.getLog(1).getValue() == 2)) { failedTest("логи не отображают действительность"); return false; }
        if (!(group.getLog(2).getName() == "saled" && group.getLog(2).getValue() == 2)) { failedTest("логи не отображают действительность"); return false; }
        if (!(group.getLog(3).getName() == "writeOff" && group.getLog(3).getValue() == 1)) { failedTest("логи не отображают действительность"); return false; }
        completeTest();
        return true;
    }

    bool testOperationMath(thingsGroup& group) { // тест на правильную арифметику
        viewTestBegin("--Тест на правильную арифметику операций--");
        int size = group.getBalanceValue();
        for (int i = 0; i < size + 1; ++i) {
            group.saled();
            std::cout << group.getBalance() << std::endl;
        }


        if (group.getBalanceValue() < 0) {
            failedTest("Операции не должны вычетать не существующие товары");
            return false;
        }
        else if (group.getBalanceValue() == 0) {
            completeTest();
            return true;
        }

       

    }


    bool customTimeTest(customThingsGroup& customGroup) {
        int waiting = 0;
        int userValue = 0;
        int userValue1 = 0;
        viewTestBegin("--Кастомный тест на время с ожиданем: ");
        std::cout << "Введите количество секунд для ожидания: ";
        std::cin >> waiting;

        thingsGroup testGroup("test", 100, 10, 10);
        if (!(testGroup.date() == std::chrono::year_month_day(std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now()))))
        {
            failedTest("Провален тест на совпадение даты дней");
            return false;
        }

        std::cout << "замеряем время у первой операции" << std::endl;
        while (userValue <= 0)
        {
            std::cout << "Введите значение для первой операции: ";
            std::cin >> userValue;
        }
        while (userValue1 <= 0)
        {
            std::cout << "Введите значение для второй операции: ";
            std::cin >> userValue1;
        }
        
        if (customGroup.saled(userValue))
        {
            userValue = 0;
            waitingFor(waiting);
        }
        else
        {
            failedTest("не хватает товаров для первой операции");
            return false;
        }



        if (customGroup.writeOff(userValue1))
        {
            auto start = std::chrono::floor<std::chrono::seconds>(customGroup.getLog(customGroup.getLogsSize() - 2).getTime());
            auto end = std::chrono::floor<std::chrono::seconds>(customGroup.getLog(customGroup.getLogsSize() - 1).getTime() - std::chrono::seconds{ waiting });
            auto soSo = std::chrono::milliseconds{ 50 };
            if ((start > end ? start - end : end - start) <= soSo) {
                completeTest();
            }
            else
            {
                failedTest("Временные точки не совпадают с действительностью");
                return false;
            }
        }
        else
        {
            failedTest("Тест НЕ пройден, не хватает товаров для второй операции");
            return false;
        }

        return true;
    }

    bool customTestCorrectOperationLogPush(customThingsGroup& customGroup) {
        viewTestBegin("--Кастомный Тест на совпадение логов с действительностью--");
        std::string operName;
        int operValue;

        while (operName != "exit") {
            std::cout << "Введите имя операции [saled/writeOff] для её выполнения или [exit] для завершения: ";
            std::cin >> std::ws;
            std::getline(std::cin, operName);
            if (operName == "exit") {
                completeTest();
                return true;
            }
            else if (operName == "saled" || operName == "writeOff") {
                std::cout << "Значение: ";
                std::cin >> operValue;

                customGroup.operationDo(operName, operValue);
                if (!(customGroup.getLog(customGroup.getLogs().size() - 1).getName() == operName && customGroup.getLog(customGroup.getLogs().size() - 1).getValue() == operValue)) { failedTest("логи не отображают действительность"); return false; }
            }
        }

        completeTest();
        return true;
    }

    bool customTestOperationMath(customThingsGroup& customGroup) { // тест на правильную арифметику
        viewTestBegin("--Кастомный тест на правильную арифметику операций--");
        int size = customGroup.getBalanceValue();
        std::string operName;
        int operValue;

        std::cout << "Введите имя операции [saled/writeOff] для её выполнения: ";
        std::cin >> std::ws;
        std::getline(std::cin, operName);

        if (operName == "saled" || operName == "writeOff") {
            std::cout << "Значение: ";
            std::cin >> operValue;

            for (int i = 0; i < size + 1; ++i) {
                customGroup.operationDo(operName, operValue);
            }

           
        }
    
        if (customGroup.getBalanceValue() < 0) {
            failedTest("Операции не должны вычетать не существующие товары");
            return false;
        }
        else if (customGroup.getBalanceValue() == 0) {
            completeTest();
            return true;
        }



    }

};


int main()
{
    Test test;
    int userChoose = 0;
    std::locale::global(std::locale("RU"));
    thingsGroup partia{ "apples", 500, 24, 44 };

    std::cout << "Тест на время - 1 \nТест на логи - 2 \nТест на арифметику - 3" << std::endl;;
    std::cout << "Введите номер теста: " << std::endl;
    std::cin >> userChoose;





    if (userChoose == 1) { test.timeTest(partia); partia.getAllLogs(); }
    if (userChoose == 2) { test.testCorrectOperationLogPush(partia); partia.getAllLogs(); }
    if (userChoose == 3) { test.testOperationMath(partia); partia.getAllLogs(); }

    customThingsGroup custom; 
    std::cout << "Тест на время - 1 \nТест на логи - 2 \nТест на арифметику - 3" << std::endl;;
    std::cout << "Введите номер теста: " << std::endl;
    std::cin >> userChoose;

    if (userChoose == 1) { test.customTimeTest(custom); custom.getAllLogs(); }
    if (userChoose == 2) { test.customTestCorrectOperationLogPush(custom); custom.getAllLogs(); }
    if (userChoose == 3) { test.customTestOperationMath(custom); custom.getAllLogs(); }

    test.customTestOperationMath(custom);
    custom.getAllLogs();

}

