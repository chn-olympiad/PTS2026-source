#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1000010;
inline ll read(){
    ll x=0,y=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') y=-y;
        c=getchar();
    }
    while('0'<=c&&c<='9'){
        x=(x<<1)+(x<<3)+(c^48);
        c=getchar();
    }
    return x*y;
}
void write(ll x){
    if(x<0) putchar('-'),x=-x;
    if(x>9) write(x/10);
    putchar('0'+x%10);
}

namespace case1{

ll n,m;
ll a[N],b[N];
vector<ll> v;

bool solve(ll l,ll r){
    if(r-l+1==m){
        for(int i=l;i<=r;i++){
            if(a[i]!=b[i-l+1]) return 0;
        }
        v.clear();
        return 1;
    }
    ll x=a[r-1],y=a[r];
    a[l-1]=(x^y);
    if(solve(l-1,r-2)) return v.push_back(2),1;
    a[r-1]=x,a[r]=y;

    x=a[l],y=a[l+1];
    a[r+1]=(x^y);
    if(solve(l+2,r+1)) return v.push_back(1),1;
    a[l]=x,a[l+1]=y;
    return 0;
}

void solve(){
    n=read(),m=read();
    for(int i=N/2;i<=N/2+n-1;i++) a[i]=read();
    for(int i=1;i<=m;i++) b[i]=read();
    if(solve(N/2,N/2+n-1)){
        puts("Yes");
        for(int i=v.size()-1;i>=0;i--) write(v[i]),putchar(' ');putchar('\n');
    }
    else puts("No");
}
}

namespace case2{

ll n,m;
ll a[N],b[N];

void solve(){
    n=read(),m=read();
    ll num=0;
    for(int i=1;i<=n;i++) a[i]=read(),num^=a[i];
    for(int i=1;i<=m;i++) b[i]=read();
    if(num!=b[1]){
        puts("No");
    }
    else{
        puts("Yes");
        for(int i=1;i<=n-m;i++) cout<<1<<" ";cout<<endl;
    }
}

}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ll c=read(),T=read();
    while(T--){
        if(c<=2) case1::solve();
        else case2::solve();
    }
    return 0;
}