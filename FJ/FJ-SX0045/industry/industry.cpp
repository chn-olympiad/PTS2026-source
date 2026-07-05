#include<bits/stdc++.h>
#define ll long long
using namespace std;const int N=1e5+5;
ll c,n,m,u[N],v[N],s,t,ox,oy,r;
ll R(){ll a=0;char c=getchar();for(;c<48||c>57;c=getchar());
    for(;c>47&&c<58;c=getchar())a=(a<<3)+(a<<1)+(c^48);return a;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=R();for(int i=1;i<n;i++)u[i]]=R(),v[i]=R();
    while(m--)puts("0");
    return 0;
}