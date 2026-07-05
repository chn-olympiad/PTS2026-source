#include<iostream>
#include<vector>
#include<cstring>
#include<queue>
#define int long long
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define dep(i,r,l) for(int i=r;i>=l;i--)
constexpr int N=255,P=998244353;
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
int n,m,a[N],b[N],q;
int pxor[N];
namespace spbl{
    deque<int>dq;
    int stc[N];
    bool flag;
    void dfs(int t){
        if(flag)return;
        if(t==q){
            rep(i,0,m-1)if(dq[i]!=b[i+1])return;
            puts("Yes");
            rep(i,1,q)print(stc[i]),putchar(' ');
            puts("");
            flag=1;
            return;
        }
        int I,II;
        I=dq.front(),dq.pop_front();
        II=dq.front(),dq.pop_front();
        dq.push_back(I^II);
        stc[t+1]=1;
        dfs(t+1);
        if(flag)return;
        dq.pop_back();
        dq.push_front(II),dq.push_front(I);
        I=dq.back(),dq.pop_back();
        II=dq.back(),dq.pop_back();
        dq.push_front(I^II);
        stc[t+1]=2;
        dfs(t+1);
        if(flag)return;
        dq.pop_front();
        dq.push_back(II),dq.push_back(I);
    }
    void solve(){
        n=rd(),m=rd(),q=n-m,flag=0;
        rep(i,1,n)a[i]=rd();
        rep(i,1,m)b[i]=rd();
        if(!dq.empty())dq.clear();
        rep(i,1,n)dq.push_back(a[i]);
        dfs(0);
        if(!flag)puts("No");
    }
}
namespace sp3{
    void solve(){
        int all=0;
        n=rd(),m=rd();
        rep(i,1,n)all^=a[i]=rd();
        rep(i,1,m)b[i]=rd();
        if(all==b[1]){
            puts("Yes");
            rep(i,1,n-m)print(1),putchar(' ');
            puts("");
        }
        else puts("No");
    }
}
namespace sp4{
    void check(int l,int r){
        int resl=l-1,resr=n-r;
        while(resl+resr>1){
            while(resl>1)print(1),putchar(' '),resl-=2,resr++;
            while(resr>1)print(2),putchar(' '),resr-=2,resl++;
        }
        puts("");
    }
    void solve(){
        n=rd(),m=rd();
        rep(i,1,n)a[i]=rd(),pxor[i]=pxor[i-1]^a[i];
        rep(i,1,m)b[i]=rd();
        rep(l,1,n){
            rep(r,l,n){
                int c=(l-1)-(n-r);
                if(llabs(c)%3==0)continue;
                int I=pxor[l-1]^pxor[n]^pxor[r];
                int II=pxor[r]^pxor[l-1];
                if(llabs(c)%3==2){
                    if(c>0){
                        if(b[1]==II&&b[2]==I){
                            puts("Yes");
                            check(l,r);
                            return;
                        }
                    }
                    else{
                        if(b[1]==I&&b[2]==II){
                            puts("Yes");
                            check(l,r);
                            return;
                        }
                    }
                }
                else{
                    if(c<0){
                        if(b[1]==II&&b[2]==I){
                            puts("Yes");
                            check(l,r);
                            return;
                        }
                    }
                    else{
                        if(b[1]==I&&b[2]==II){
                            puts("Yes");
                            check(l,r);
                            return;
                        }
                    }
                }
            }
        }
        puts("No");
    }
}
namespace spB{
    void check(int l,int r){
        int resl=l-1,resr=n-r;
        while(resl+resr>1){
            while(resl>1)print(1),putchar(' '),resl-=2,resr++;
            while(resr>1)print(2),putchar(' '),resr-=2,resl++;
        }
        puts("");
    }
    void solve(){
        n=rd(),m=rd(),q=n-m+1;
        rep(i,1,n)a[i]=rd(),pxor[i]=pxor[i-1]^a[i];
        rep(i,1,m)b[i]=rd();
        if(q%3==1){
            bool fl=1;
            rep(i,1,m-1)if(a[i]!=b[i])fl=0;
            if(!fl){
                puts("No");
                return;
            }
            if((pxor[n]^pxor[m-1])==b[m]){
                puts("Yes");
                check(1,m-1);
            }
            else puts("No");
        }
        else {
            puts("No");
        }
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    sub=rd(),tt=rd();
    while(tt--){
        if(sub==3){
            sp3::solve();
        }
        else if(4<=sub&&sub<=6){
            sp4::solve();
        }
        else if(7<=sub&&sub<=11){
            spB::solve();
        }
        else{
            spbl::solve();
        }
    }
    return 0;
}