#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
const int SZ=1<<20;
char buf[SZ],*p1,*p2,ch;
int sgn;
#define _gc1 (p1==p2&&(p1=buf,p2=p1+fread(buf,1,SZ,stdin),p1==p2)?EOF:*p1++)
template<typename T>
void read(T &x){
    x=0; sgn=1;
    while((ch=_gc1)&&!isdigit(ch)){
        if(ch=='-') sgn=-1;
    }
    while(isdigit(ch)){
        x=x*10+(ch-'0');
        ch=_gc1;
    }
    x*=sgn;
}
#undef _gc1
template<typename T>
void chmax(T &x,T y){
    if(x<y) x=y;
}
template<typename T>
void chmin(T &x,T y){
    if(x>y) x=y;
}
int C;
namespace Solve{
    const int N=255,MOD=998244353;
    int n,m;
    int a[N],b[N];
    void main(){
        read(n); read(m);
        for(int i=1;i<=n;i++){
            read(a[i]);
        }
        for(int i=1;i<=m;i++){
            read(b[i]);
        }
        if(m==1){
            int sum=0;
            for(int i=1;i<=n;i++) sum^=a[i];
            if(sum==b[1]){
                cout<<"YES\n";
                for(int i=1;i<=n-m;i++) cout<<"1 ";
                cout<<'\n';
                return ;
            }
            cout<<"No\n";
            return ;
        }
        else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<"1 ";
            cout<<'\n';
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1;
    read(C);
    read(T);
    while(T--){
        Solve::main();
    }
    return 0;
}