#include <bits/stdc++.h>

typedef long long LL;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;

#define rep(i,l,r) for(auto i(l);i<=(r);++i)
#define per(i,r,l) for(auto i(r);i>=(l);--i)
#define ls(p) ((p)<<1)
#define rs(p) ((p)<<1|1)
#define lowbit(x) ((x)&-(x))

template<typename T>inline T min(T a,T b){return a<b?a:b;}
template<typename T>inline T max(T a,T b){return a<b?b:a;}

const int N = 100010;
const int M = 10000010;
const int mod = 998244353;
const auto INF = 0x3f3f3f3f;

inline int ADD(int x,int y){return x+y<mod?x+y:x+y-mod;}
inline int MOD(int &x){return x<mod?x:x-=mod;}

inline auto read(){
    LL x=0;char ch=getchar(),f=0;
    while(ch<'0' || ch>'9'){f=(ch=='-');ch=getchar();}
    while(ch>='0' && ch<='9'){x=x*10+(ch^48);ch=getchar();}
    return f?-x:x;
}

int n,m;
int deg[N];

std::vector<int> e[N];

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    int c=read();
    n=read();

    rep(i,2,n){
        int u=read(),v=read();
        ++deg[u];++deg[v];
    }

    int x=0;
    rep(i,1,n){
        if(deg[i]==n-1){x=i;}
    }

    m=read();
    while(m--){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        if(s==t){
            if(r>=1){puts("1");}
            else{puts("0");}
            continue;
        }
        if(s==x){
            int num=(r>=2);
            if(ox){num+=(r>=1);}
            if(oy){num+=(r>=1);}
            if(ox && oy){num+=(r>=2);}
            printf("%d\n",num);
        }
        else{
            if(t==x){
                int num=(r>=2);
                if(ox){num+=(r>=1);}
                if(oy){num+=(r>=1);}
                if(ox && oy){num+=(r>=2);}
                printf("%d\n",num);
            }
            else{
                int num=(r>=3);
                if(ox){num+=(r>=1);num+=(r>=2);}
                if(oy){num+=(r>=2);num+=(r>=1);}
                if(ox && oy){
                    num+=(r>=3);
                    num+=(r>=1);
                    num+=(r>=2);
                    num+=(r>=2);
                }
                printf("%d\n",num);
            }
        }
    }

    return 0;
}
/*
>_<
*/
