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

const int N = 210;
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

int n,k;
char s[N];

void work1(){
    int x=0;
    rep(i,1,n){x|=((s[i]-'0')<<i-1);}
    // printf("%d\n",x);
    auto at = [](int s,int x){return (s>>(x-1))&1;};
    rep(i,n,15){
        rep(t,0,(1<<i)-1){
            int cnt=0;
            bool f=0;
            rep(j,0,i-n){
                if(((t>>j)&x)==x){f=1;break;}
            }if(!f){continue;}
            rep(j,1,i){
                rep(p,1,i-j+1){
                    if(at(t,j+p-1)<at(x,p)){cnt+=i-j+1;break;}
                    if(at(t,j+p-1)>at(x,p)){cnt+=p-1;break;}
                    if(p==i-j+1 || p==n){cnt+=min(n-1,i-j+1);break;}
                }
            }
            if(cnt==k){
                // printf("%d %d\n",t,cnt);
                rep(j,1,i){putchar('0'+at(t,j));}
                puts("");return ;
            }
        }
    }puts("Impossible");
}

auto calc(int x){
    int z=k,sum=0;
    z-=(n-1)*(x+1)-(n-1)*n/2;
    sum+=x;
    while(z){
        int len=sqrt(z<<1);
        while(len*(len+1)>(z<<1)){--len;}
        if(len>=n){return INF;}
        z-=(len*(len+1)>>1);sum+=len+1;
    }
    return sum;
}

void work2(){
    if(k<(n*(n-1)>>1)-1){puts("Impossible");return ;}
    std::vector<int> v;
    int x=(((k<<1)/(n-1)+n)>>1)-1;
    int mx=calc(x),z=x;
    per(i,x-1,max(0,x-50)){
        int y=calc(i);
        if(y<mx){mx=y;z=i;}
    }x=z;
    v.push_back(x);k-=(n-1)*(x+1)-(n-1)*n/2;
    while(k){
        int len=sqrt(k<<1);
        while(len*(len+1)>(k<<1)){--len;}
        k-=(len*(len+1)>>1);
        v.push_back(len);
    }
    rep(i,1,v.size()-1){
        rep(_,1,v[i-1]){putchar('0');}
        putchar('1');
    }
    rep(_,1,v.back()){putchar('0');}
    puts("");
}

// void work3(){}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    int c=read(),T=read();

    while(T--){
        n=read(),k=read();
        scanf("%s",s+1);
        bool c=1,d=1;
        rep(i,1,n){
            if(s[i]=='0'){d=0;}
            else{c=0;}
        }

        if(c){work2();continue;}
        // if(d){work3();continue;}

        if(n<=15){work1();continue;}

        puts("Impossible");
    }

    return 0;
}
/*
>_<
*/
