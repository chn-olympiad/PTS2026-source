#include <iostream>
#include <cmath>



int main()
{
    freopen("industry.cpp", "r", stdin); 
    char ch; 
    while (ch = getchar()) 
    {
        if (ch == '~') return 0;
        std::cout << ch;
    }
    return 0;
}