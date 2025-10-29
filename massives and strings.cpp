// massives and strings.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int searchSymbolCount(std::string& str) {
    std::cin >> std::noskipws;
    char symbol;
    int count = 0;

    std::cout << "please input char symbol: ";
    std::cin.get(symbol);

    for (int i = 0; i < str.size(); ++i) {
        if (str[i] == symbol) {
            ++count;
        }
    }

    if (count) {
        std::cout << "finded " << count << " symbols of '" << symbol << "' " << std::endl;
    }
    else {
        std::cout << "symbol`s not find" << std::endl;
    }
    
    return count;
    
}


bool searchSymbolAndSubstitution(std::string& str) {
    char symbol;
    char subSymbol;
    int count = 0;
    std::string getStr;
    
    std::cout << "input symbol: ";
    std::getline(std::cin, getStr);

    if (!getStr.empty()) {
        symbol = getStr[0];
    }
    
    std::cout << "input substitution symbol: ";
    std::getline(std::cin, getStr);

    if (!getStr.empty()) {
        subSymbol = getStr[0];
    }


    for (int i = 0; i < str.size(); ++i) {
        if (str[i] == symbol) {
            str[i] = subSymbol;
            ++count;
        }
    }

    if (count) {
        std::cout << "Substituted " << count << " symbols of '" << subSymbol << "' instead Symbol '"<<symbol <<"'" << std::endl;
        return true;
    }
    else {
        std::cout << "symbol`s not find" << std::endl;
        return false;
    }

}



int searchNumSortedArr(std::vector<int> vec, bool& isHave) {
    std::sort(vec.begin(), vec.end());

    std::cout << "sorted arr: ";
    for (const auto& i : vec) {
        std::cout << i << " ";
    }
    std::cout << "; " << std::endl;

    int getInt = 0;
    std::cout << "Input number for search: ";
    std::cin >> getInt;


    for (int i = 0; i < vec.size(); ++i) {
        if (vec[i] == getInt) {
            std::cout << " indx - [" << i << "] "<< std::endl;
            isHave = true;
        }
    }

    if (isHave == false) {
        std::cout << "number is not found" << std::endl;
        return false;
    }
    return true;
}

int main()
{

    std::string str{ "asdasdafagfswgdsgwetqefdafafdasfqwfawdsawdsawdsawdsawdasdawAAASDDDSADWF GPOOTRPWIOOLOZXNCNBSKFPWIEJAPPAIKSNF  F JFPIPIEFAKAd;sikgfwiefpoifasolfa;ofm" };
    std::vector<int> vec{ 1, 1,1, 66, 23, 14141, 333, 6,80,909 };
    bool b = false;
    //searchSymbolCount(str); // - 1 задание
    //searchSymbolAndSubstitution(str);// - 2 задание
    searchNumSortedArr(vec, b);// - 3 задание

}

