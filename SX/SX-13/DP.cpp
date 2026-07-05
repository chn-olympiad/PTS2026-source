#include <bits/stdc++.h>
using namespace std;

int x,y;
void exgcd(int a,int b) {
    if(b==0) {
        x=1;
        y=0;
        return;
    }
    exgcd(b,a%b);
    int last_x=x;
    x=y;
    y=last_x-a/b*y;
}
int main() {
    int x=5,y=3;
    exgcd(5,3);
    printf("%d",x);
    return 0;
}