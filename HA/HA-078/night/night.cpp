#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline ll read(){
    ll x=0;int f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
    while(isdigit(ch)){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}
    return x*f;
}
//const int N=;
int n;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    return 0;
}
/*
I have a 68 pts idea , but i don't have any time .
*/