#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5 , inf = 0x3f3f3f3f;
inline int read() {
    int x = 0 , ch = getchar() , f = 0;
    while('9' < ch || ch < '0') f |= ch == '-' , ch = getchar();
    while('0' <= ch && ch <= '9') x = x * 10 + ch - '0' , ch = getchar();
    return f ? -x : x;
}
int main() {
    //ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    //freopen(".in" , "r" , stdin);
    //freopen(".out" , "w" , stdout);
    while(1) {
        system("rand.exe>in.txt");
        system("my.exe<in.txt>my.txt");
        system("std.exe<in.txt>std.txt");
        if(system("fc my.txt std/txt")) break;
    }
    return 0;
}