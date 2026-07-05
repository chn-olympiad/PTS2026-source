#include<bits/stdc++.h>
// #define int long long
#define ll long long
#define fi first
#define se second
#define pii std::pair<int,int>
#define vint std::vector<int>
#define vpair std::vector<pii>
#define SZ(x) (x).size()
#define all(x) (x).begin(),(x).end()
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

const int inf=1e9,MOD1=998244353,MOD2=1e9+7,lim=1e9,base=203;

const int maxn=210,MAXN=1e4+10;

bool f[MAXN][2010][2],g[MAXN][2010][2];

int n,k,a[maxn],caseid,T,del[MAXN][2],l1[MAXN]
,bor[maxn],lcp[maxn],nlcp[maxn],tot,TOT;

__int128 s[MAXN][2010][2],sg[MAXN][2010][2];

// pii pre[210][MAXN][510][2];

// struct info{
//     int x,y,z,dis,vis;
// }f[MAXN*510*2];
// f[MAXN][510][2],id[MAXN][510][2],
std::string str;

std::map<ll,int>mp;

ll hsh(){
    ll h0=1,h1=1;
    for(int i=1;i<=n;i++){
        h0=(h0*base+lcp[i])%MOD1;
        h1=(h1*base+lcp[i])%MOD2;
    }
    return h1*lim+h0;
}

void dfs(int id){
    vint nlcp(n+2);
    nlcp[n+1]=0;
    for(int i=1;i<=n;i++)nlcp[i]=lcp[i];
    //add 0
    for(int i=1;i<=n;i++)
        if(a[i]==1)lcp[i]=0;
        else lcp[i]=nlcp[i+1]+1;
    ll x=hsh();
    if(mp.count(x))del[id][0]=mp[x];
    else del[id][0]=++tot,l1[tot]=lcp[1],mp[x]=tot,dfs(tot);
    //add 1
    for(int i=1;i<=n;i++)
        if(a[i]==0)lcp[i]=0;
        else lcp[i]=nlcp[i+1]+1;
    x=hsh();
    if(mp.count(x))del[id][1]=mp[x];
    else del[id][1]=++tot,l1[tot]=lcp[1],mp[x]=tot,dfs(tot);
}

void dp(int L){
    for(int i=1;i<=tot;i++)
        for(int j=0;j<=k;j++)g[i][j][0]=g[i][j][1]=0;
    for(int i=1;i<=tot;i++){
        //add 0
        int l=l1[del[i][0]],len;
        if(l==n)len=n-1;
        else if(L==l)len=l;
        else{
            if(a[l+1]==0)len=l;
            else len=L;
        }
        for(int j=0;j+len<=k;j++){
            if(l==n){
                if(f[i][j][0])sg[del[i][0]][j+len][1]=s[i][j][0]<<1;
                else if(f[i][j][1])sg[del[i][0]][j+len][1]=s[i][j][1]<<1;
                g[del[i][0]][j+len][1]|=f[i][j][0]|f[i][j][1];
            }
            else {
                if(f[i][j][0])sg[del[i][0]][j+len][0]=s[i][j][0]<<1;
                if(f[i][j][1])sg[del[i][0]][j+len][1]=s[i][j][1]<<1;
                g[del[i][0]][j+len][0]|=f[i][j][0],g[del[i][0]][j+len][1]|=f[i][j][1];
            }
        }
        //add 1
        l=l1[del[i][1]],len;
        if(l==n)len=n-1;
        else if(L==l)len=l;
        else{
            if(a[l+1]==0)len=l;
            else len=L;
        }
        for(int j=0;j+len<=k;j++){
            if(l==n){
                if(f[i][j][0])sg[del[i][1]][j+len][1]=(s[i][j][0]<<1)+1;
                else if(f[i][j][1])sg[del[i][1]][j+len][1]=(s[i][j][1]<<1)+1;
                g[del[i][1]][j+len][1]|=f[i][j][0]|f[i][j][1];
            }
            else {
                if(f[i][j][0])sg[del[i][1]][j+len][0]=(s[i][j][0]<<1)+1;
                if(f[i][j][1])sg[del[i][1]][j+len][1]=(s[i][j][1]<<1)+1;
                g[del[i][1]][j+len][0]|=f[i][j][0],g[del[i][1]][j+len][1]|=f[i][j][1];
            }
        }
    }
    for(int i=1;i<=tot;i++)
        for(int j=0;j<=k;j++)f[i][j][0]=g[i][j][0],f[i][j][1]=g[i][j][1],
        s[i][j][0]=sg[i][j][0],s[i][j][1]=sg[i][j][1];
}

// namespace sub{

// }

namespace checker{
const int maxn=1010;
int a[maxn],b[maxn],k,n,m;
bool fl;
int get(int l,int r){
    int now=1;
    for(int i=l;i<=r;i++){
        if(now>n)return 0;
        if(b[i]==a[now]){now++;continue;}
        if(b[i]<a[now])return 1;
        if(b[i]>a[now])return 0;
    }
    if(now>n)return fl=1,0;
    return 1;
}
void chk(){
    std::string s1,s2;
    std::cin>>s1>>s2>>k;
    fl=0;
    n=SZ(s1),m=SZ(s2);int num=0;
    for(int i=1;i<=n;i++)a[i]=s1[i-1]-'0';
    for(int i=1;i<=m;i++)b[i]=s2[i-1]-'0';
    for(int l=1;l<=m;l++)
        for(int r=l;r<=m;r++)num+=get(l,r);
    if(num!=k)printf("no0\n"),println(num);
    else if(!fl)printf("no1\n");
    else printf("ok\n");
}
}

bool Men;

signed main(){
    freopen("string.in","r",stdin),freopen("string.out","w",stdout);
    debug("%.6lfMB\n",(&Mbe-&Men)/1048576.0);
    std::ios::sync_with_stdio(false),std::cin.tie(0);
    std::cin>>caseid>>T;
    while(T--){
        mp.clear();TOT=0;
        std::cin>>n>>k>>str;
        for(int i=1;i<=n;i++)a[i]=str[i-1]-'0';
        tot=1;
        for(int i=1;i<=n;i++)lcp[i]=0;
        mp[hsh()]=1;
        dfs(1);
        memset(f,0,sizeof(f));
        f[1][0][0]=1;
        bool fd=0;
        for(int i=1;i<=300;i++){
            dp(i);
            int id=0;
            for(int j=1;j<=tot;j++)if(f[j][k][1]){id=j;break;}
            if(id){
                fd=1;
                __int128 v=s[id][k][1];
                for(int j=1;j<=i;j++)print(v%2),v>>=1;
                puts("");
                break;
            }
        }
        if(!fd)printf("Impossible\n");
    }
    debug("%.6lfms\n",1e3*clock()/CLOCKS_PER_SEC);
}