#include "perm.h"
#include<bits/stdc++.h>
// #define int long long
#define fi first
#define se second
#define pii std::pair<int,int>
#define SZ(x) (x).size()
#define all(x) (x).begin(),(x).end()
#define vint std::vector<int>
#define vpair std::vector<pii>
#define eb emplace_back
#define debug(...) fprintf(stderr,##__VA_ARGS__)

template<typename T>
void read(T&a){
    a=0;
    int f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9')a=a*10+(c-'0'),c=getchar();
    a*=f;
}

std::stack<char>st;
template<typename T>
void print(T a){
    if(a==0)putchar('0');
    if(a<0)putchar('-'),a=-a;
    while(a)st.push('0'+a%10),a/=10;
    while(SZ(st))putchar(st.top()),st.pop();
}

template<typename T>
void printsp(T a){
    print(a),putchar(' ');
}

template<typename T>
void println(T a){
    print(a),putchar('\n');
}

template<typename T,typename I>
bool chkmax(T&a,I b){
    if(a<b)return a=b,1;
    return 0;
}

template<typename T,typename I>
bool chkmin(T&a,I b){
    if(a>b)return a=b,1;
    return 0;
}

template<typename T,typename I>
void addedge(std::vector<T>&vec,I u,I v){vec[u].eb(v);}

template<typename T,typename I,typename K>
void addedge(std::vector<T>&vec,I u,I v,K w){vec[u].eb(v,w);}

template<typename T,typename I>
void addd(std::vector<T>&vec,I u,I v){addedge(vec,u,v),addedge(vec,v,u);}

template<typename T,typename I,typename K>
void addd(std::vector<T>&vec,I u,I v,K w){addedge(vec,u,v,w),addedge(vec,v,u,w);}

bool Mbe;

const int inf=1e9,MOD1=998244353,MOD2=1e9+7;

const int maxn=3e4+10;

int smi[maxn],hmi[maxn],ans[maxn],used[maxn],lim[maxn];

std::queue<int>d;

bool Men;

void init(int c,int t){

}

std::vector<int>perm(int n){
    // double bg=clock();
    int pos=n-1;
    for(int i=0;i<n-1;i++){
        int x=query(i+1,n-1);
        if(!x){
            pos=i;
            break;
        }
        smi[i]=x;
    }
    for(int i=pos;i<n;i++)smi[i]=0;
    for(int i=n-1;i>pos;i--){
        hmi[i]=query(0,i-1);
    }
    for(int i=pos;~i;i--)hmi[i]=0;
    for(int i=0;i<n;i++)ans[i]=-1,used[i]=0;
    int las=-1;
    for(int i=0;i<pos;i++){
        if(smi[i]!=las)ans[i]=smi[i];
        else lim[i]=las;
        las=smi[i];
    }
    las=-1;
    for(int i=n-1;i>pos;i--){
        if(hmi[i]!=las)ans[i]=hmi[i];
        else lim[i]=las;
        las=hmi[i];
    }
    ans[pos]=0;
    for(int i=0;i<n;i++)
        if(ans[i]!=-1)used[ans[i]]=1;
    while(SZ(d))d.pop();
    for(int i=0;i<n;i++)if(!used[i])d.push(i);
    int nl=pos-1,nr=pos+1;
    while(SZ(d)){
        while(nl>=0&&ans[nl]!=-1)nl--;
        while(nr<n&&ans[nr]!=-1)nr++;
        int x=d.front();d.pop();
        if(nl<0)ans[nr]=x,nr++;
        else if(nr>=n)ans[nl]=x,nl--;
        else if(lim[nl]<lim[nr])ans[nl]=x,nl--;
        else ans[nr]=x,nr++;
    }
    vint res(n);
    for(int i=0;i<n;i++)res[i]=ans[i];
    // double ed=clock();
    // debug("%.6lfms\n",1e3*(ed-bg)/CLOCKS_PER_SEC);
    return res;
}