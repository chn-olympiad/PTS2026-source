#include<bits/stdc++.h>
using namespace std;
int main()
{
    system("g++ grader.cpp 1.cpp -o 1 -O2");
    system("g++ 3.cpp -o 3 -O2");

    for(int i=1;;i++)
    {
        cout<<"#"<<i<<' ';
        system("./3;");
        if(system("./1"))
        {
            cout<<"WA"<<endl;
            return 0;
        }
        cout<<"AC"<<endl;
    }
    return 0;
}