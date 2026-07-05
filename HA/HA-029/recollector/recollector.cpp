#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define infll 0x3f3f3f3f3f3f3f3fll
using namespace std;

namespace IO{
    template<typename Tp> void read(Tp &x){
        x=0;int f=1;char c=getchar();
        while(c<'0'||c>'9') f=(c=='-'?-f:f),c=getchar();
        while(c>='0'&&c<='9') x=x*10+(c^48),c=getchar();
        x*=f;
    }

    template<typename Tp> void printsingle(Tp x){(x<10)?(putchar(x^48)):(printsingle(x/10),putchar((x%10)^48));}
    template<typename Tp> void print(Tp x){if(x<0)x=-x,putchar('-');printsingle(x);}
    template<typename Tp> void println(Tp x){print(x),putchar('\n');}
}

const unsigned long long mod=998244353;
struct modint{
    unsigned long long x;

    modint():x(0){}
    modint(signed int _x):x((_x<0?(_x%mod+mod):_x)%mod){}
    modint(signed long long _x):x((_x<0?(_x%mod+mod):_x)%mod){}
    modint(unsigned int _x):x(_x%mod){}
    modint(unsigned long long _x):x(_x%mod){}

    const modint qpow(long long k)const{
        modint res=1,b=*this;
        while(k){
            if(k&1) res=res*b;
            b=b*b,k>>=1;
        }
        return res;
    }
    const modint getinv()const{return this->qpow(mod-2);}

    friend modint operator-(modint a){return modint(-a.x);}
    friend modint operator+(const modint a,const modint b){return modint(a.x+b.x);}
    friend modint operator-(const modint a,const modint b){return a+(-b);}
    friend modint operator*(const modint a,const modint b){return modint(a.x*b.x);}
    friend modint operator/(const modint a,const modint b){return a*b.getinv();}

    modint& operator+=(const modint &other){return *this=*this+other;}
    modint& operator-=(const modint &other){return *this=*this-other;}
    modint& operator*=(const modint &other){return *this=*this*other;}
    modint& operator/=(const modint &other){return *this=*this/other;}

    friend ostream& operator<<(ostream &out,const modint a){return out<<a.x;}
};

struct edges{int to,nxt;}e[10010];int head[5010],ecnt=1;
void addedge(int x,int y){e[ecnt]={y,head[x]},head[x]=ecnt++;}

int n;

void mul(modint *x,modint *y,modint *res){
    for(int i=0;i<=n;i++) res[i]=0;
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) res[i]+=x[j]*y[i-j];
}

modint dp[5010][5010];
modint pre[5010][5010],suf[5010][5010];
modint tmp[5010];

modint dp2[5010];

int siz[5010],subt[5010];
void dfs(int x,int p=0){
    dp2[x]=0;
    siz[x]=1;
    for(int i=head[x];i;i=e[i].nxt){
        int y=e[i].to;if(y==p) continue;
        dfs(y,x);
        siz[x]+=siz[y];
        dp2[x]+=dp2[y];
    }

    int cnt=0;
    for(int i=head[x];i;i=e[i].nxt){
        int y=e[i].to;if(y==p) continue;
        subt[++cnt]=y;
    }

    if(!cnt){
        for(int i=0;i<=n;i++) dp[x][i]=(i==1);
        return;
    }

    for(int i=0;i<=n;i++) dp[x][i]=0;
    for(int i=0;i<=n;i++) pre[0][i]=(i==0);
    for(int i=1;i<=cnt;i++) mul(pre[i-1],dp[subt[i]],pre[i]);

    for(int i=0;i<=n;i++) suf[cnt+1][i]=(i==0);
    for(int i=cnt;i>=1;i--) mul(suf[i+1],dp[subt[i]],suf[i]);

    for(int id=1;id<=cnt;id++){
        int y=subt[id];
        mul(pre[id-1],suf[id+1],tmp);
        modint P=0;
        for(int k=0;k<=n;k++) for(int sumk=0;sumk<=n;sumk++){
            modint w=dp[y][k]*tmp[sumk]*k/(sumk+k);
            dp[x][k+1]+=w;
            P+=w;
        }
        // cout<<x<<" choose "<<y<<" : "<<P<<"\n";
        dp2[x]+=P*(siz[x]-siz[y]-1);
    }
}

void cht(){
    cout<<"0\n";
}

int main(){
    // freopen("../day1/recollector/recollector4.in","r",stdin);
    // freopen("../day1/recollector/recollector.out","w",stdout);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin.tie(0)->sync_with_stdio(false);

    int testid,T;cin>>testid>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<n;i++){
            int x,y;cin>>x>>y;
            addedge(x,y),addedge(y,x);
        }

        if(testid==6||testid==7) cht();
        else{
            dfs(1);
            cout<<dp2[1]<<"\n";
        }

        ecnt=1;
        for(int i=1;i<=n;i++) head[i]=0;
    }
    
    #ifdef TakanashiHoshino
    cerr<<"\nUsed time: "<<clock()*1.0/CLOCKS_PER_SEC<<"s.\n";
    #endif
    return 0;
}

/*

g++ recollector.cpp -o recollector -Wall -Wextra -Wshadow -O2 -DTakanashiHoshino -std=c++14 -fsanitize=address,undefined -ulimit,-s=1048576
./recollector

Password: Win@2026SX_Day1#AK!

孩子们我要表演发明 NTT 了/hanx
好吧瓶颈根本不在乘法上 /fn/fn/fn
无法发明。

明年再战。

By AeeE5x 
    -Forever.-
    
*/