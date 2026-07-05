#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll inf = 1e18;
#define Max(x,y) x = max(x,y)
#define Min(x,y) x = min(x,y)
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
template<typename T>inline void read(T &n){
    T w = 1; n = 0; char ch = getchar();
    while (!isdigit(ch) && ch!=EOF){
        if (ch=='-') w = -1;
        ch = getchar();
    }
    while (isdigit(ch) && ch!=EOF){
        n = n*10 + ch-'0';
        ch = getchar();
    }
    n *= w;
}
const ll N = 55, L = 5005, K = 505;
ll n,m;
char s[L], t[L];
ll calc(ll x){
    ll i,j,ans=0;
    fr(i,1,min(n,m-x+1))
        if (s[i]!=t[x+i-1]){
            if (t[x+i-1]<s[i]) return m-x+1;
            else return i-1;
        }
    if (i==n+1) return n-1;
    else return m-x+1;
}
void work(){
    ll i, ans = 0;
    scanf("%s",s+1), scanf("%s",t+1);
    n = strlen(s+1), m = strlen(t+1);
    fr(i,1,m){
        ans += calc(i);
        // printf("%lld \n",calc(i));
    }
    printf("%lld\n",ans);
}
int main(){
    freopen("string.txt","r",stdin);
    // freopen("chk.out","w",stdout);
    ll qt; read(qt);
    while (qt--) work();
    return 0;
}
//g++ chk.cpp -o c -Wall -O2