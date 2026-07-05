#include<bits/stdc++.h>
#include<sys/time.h>
using namespace std;
int main()
{
    system("g++ 1.cpp -o 1 -O2");
    system("g++ 2.cpp -o 2 -O2");
    system("g++ 3.cpp -o 3 -O2");
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(int i=1;;i++)
    {
        cout<<"#"<<i<<' ';
        system("./3;./1;./2;");
        if(system("diff -w 1.out 2.out"))
        {
            cout<<"WA"<<endl;
            return 0;
        }
        cout<<"AC"<<endl;
    }
    return 0;
}