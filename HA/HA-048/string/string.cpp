#include<iostream>
#include<vector>
#include<cstring>
#define int long long
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define dep(i,r,l) for(int i=r;i>=l;i--)
constexpr int N=205,M=3005,P=998244353;
template<class T1,class T2>void cmax(T1&x,T2 y){
    x=x>y?x:y;
}
template<class T1,class T2>void cmin(T1&x,T2 y){
    x=x<y?x:y;
}
template<class T>T cmax(T x){
    return x>-x?x:-x;
}
int rd(){
    int x=0,f=1;
    char c=getchar();
    for(;!isdigit(c);c=getchar())f=c==45?-1:f;
    for(;isdigit(c);c=getchar())x=x*10+c-48;
    return x*f;
}
bool rdb(){
    char c=getchar();
    while(c!='0'&&c!='1')c=getchar();
    return c=='1';
}
char obuf[23],top0;
void print(int x){
    if(!x)return putchar(48),void();
    if(x<0)putchar(45),x=-x;
    while(x)obuf[short(top0++)]=x%10+48,x/=10;
    while(top0)putchar(obuf[short(--top0)]);
}
using namespace std;
int sub,tt;
int n,k;
bool b[N];
namespace sp15{
    void solve(){
        n=rd(),k=rd();
    }
}
namespace sp0{
    int cur,pos;
    int f[M][M];
    void solve(){
        pos=n=rd(),k=rd();
        rep(i,1,n)b[i]=rdb();
        cur=(n+1)*n/2-1;
        if(k<cur||n==1)return puts("Impossible"),void();
        int res=k-cur;
        if(res==0){
            rep(i,1,n)putchar(48);
            puts("");
            return;
        }
        while(res){
            while(res>=min(n-1,pos+1)){
                pos++,res-=min(n-1,pos);
            }
            rep(i,1,pos)putchar(48);
            pos=0;
            if(res)putchar(49);
        }
        puts("");
    }
}
namespace sp1{

}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    sub=rd(),tt=rd();
    while(tt--){
        sp0::solve();
    }
    return 0;
}