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

const int N = 510;
const int M = 10000010;
const int mod = 998244353;
const auto INF = 0x3f3f3f3f;

inline int ADD(int x,int y){return x+y>=mod?x+y-mod:x+y;}
inline int MOD(int &x){return x>=mod?x-=mod:x;}

inline auto read(){
    LL x=0;char ch=getchar(),f=0;
    while(ch<'0' || ch>'9'){f=(ch=='-');ch=getchar();}
    while(ch>='0' && ch<='9'){x=x*10+(ch^48);ch=getchar();}
    return f?-x:x;
}

int n,m;
int a[N],b[N];

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int c=read(),T=read();

    while(T--){
        n=read(),m=read();

        rep(i,1,n){a[i]=read();}
        rep(i,1,m){b[i]=read();}

        if(m==1){
            int x=0;
            rep(i,1,n){x^=a[i];}
            if(x==b[1]){
                puts("Yes");
                rep(i,1,n-m){putchar('1');putchar(" \n"[i==n-m]);}
            }
            else{puts("No");}
            continue;
        }

        if(n==m){
            bool f=1;
            rep(i,1,n){if(a[i]!=b[i]){f=0;}}
            if(f){puts("Yes\n");}
            else{puts("No");}
            continue;
        }

        bool flag=0;

        rep(i,0,(1<<(n-m)-1)){
            std::deque<int> q;
            rep(j,1,n){q.push_back(a[j]);}
            rep(j,1,n-m){
                if((i>>j-1)&1){
                    int x=q.back();q.pop_back();
                    x^=q.back();q.pop_back();
                    q.push_front(x);
                }
                else{
                    int x=q.front();q.pop_front();
                    x^=q.front();q.pop_front();
                    q.push_back(x);
                }
            }
            bool f=1;
            rep(j,1,m){
                if(b[j]!=q.front()){f=0;break;}
                q.pop_front();
            }
            if(!f){continue;}
            flag=1;puts("Yes");

            rep(j,1,n-m){
                if((i>>j-1)&1){putchar('2');}
                else{putchar('1');}
                putchar(" \n"[j==n-m]);
            }

            break;
        }
        if(!flag){puts("No");}
    }

    return 0;
}
/*
>_<
*/
