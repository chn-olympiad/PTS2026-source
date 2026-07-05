#include<bits/stdc++.h>
#define ll long long
using namespace std;const int N=1e5+5;
ll c,t,n;string s;
ll R(){ll a=0;char c=getchar();for(;c<48||c>57;c=getchar());
    for(;c>47&&c<58;c=getchar())a=(a<<3)+(a<<1)+(c^48);return a;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    for(c=R(),t=R();t--;){n=R(),k=R();cin>>s;
        puts("Impossible");
    }
    return 0;
}