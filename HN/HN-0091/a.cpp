#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+5;
void rotate(int x)
{
    int y=f[x],z=f[y],k=ch[y][1]==k,w=ch[x][k];
    if(nroot(y))
    {
        ch[z][ch[z][1]==y]=x;
    }
}
int main()
{
    cout<<"114514";
}