#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll inf = 1e9;
#define Max(x,y) x = max(x,y)
#define Min(x,y) x = min(x,y)
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
mt19937 rnd((unsigned)time(NULL));
const ll N = 30005;
ll n,a[N];
void work(){
    ll i,j;
    n = 30;
    printf("%lld\n",n);
    fr(i,0,n-1) a[i] = i;
    shuffle(a+0,a+n,rnd);
    fr(i,0,n-1) printf("%lld ",a[i]);
    putchar('\n');
}
int main(){
    freopen("a.in","w",stdout);
    ll cid = 0, qt = 10000;
    printf("%lld %lld\n",cid,qt);
    while (qt--) work();
}
//g++ make.cpp -o m -std=gnu++14 -O2 -static