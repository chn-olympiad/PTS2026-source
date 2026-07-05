#include<bits/stdc++.h>
#define rep(i, l, r) for(int i(l);i<=(r);++i)
#define per(i, r, l) for(int i(r);i>=(l);--i)
#define print(a) cerr<<#a<<"="<<(a)<<endl
using namespace std;



int main(){
//system("./test < string2.in");
    system("./test < string1.in > test.out");
    cerr << "done.\n";
    if(system("diff -w string1.ans test.out"))puts("Wa");
    else puts("Ac");



//    int tim = 0;
//    while(1){
//        system("./data > data.txt");
//        system("./test < data.txt > test.out");
//        system("./std < data.txt > std.out");
//        if(system("differ -w std.out test.out"))break;
//        cerr << "Tim = " << ++tim << '\n';
//    }
    return 0;
}
