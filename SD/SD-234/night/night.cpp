#include<bits/stdc++.h>
#define int long long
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

const int inf=1e18,MOD1=998244353,MOD2=1e9+7;

const int maxn=300;

int f[maxn][maxn][maxn],caseid,T,n,m,a[maxn],b[maxn],c[maxn];

namespace sub0{
void solve(){
    for(int i=1;i<=n;i++)if(a[i]^b[i])return printf("No\n"),void();
    printf("Yes\n\n");
}
}

namespace sub1{
int dq[maxn],hd,tl;
void solve(){
    for(int i=0;i<(1<<(n-m));i++){
        for(int j=0;j<n-m;j++)c[j]=((i>>j)&1);
        // while(SZ(dq))dq.pop_front();
        hd=20,tl=19;
        for(int i=1;i<=n;i++)dq[++tl]=a[i];
        for(int j=0;j<n-m;j++){
            if(!c[j]){
                int x=dq[hd],y;
                hd++,y=dq[hd],hd++;
                dq[++tl]=x^y;
            }else{
                int x=dq[tl],y;
                tl--,y=dq[tl],tl--;
                dq[--hd]=x^y;
            }
        }
        bool f=1;
        for(int i=1;i<=m;i++){
            if(b[i]!=dq[hd]){f=0;break;}
            hd++;
        }
        if(!f)continue;
        printf("Yes\n");
        for(int j=0;j<n-m;j++)printsp(c[j]+1);
        puts("");
        return ;
    }
    printf("No\n");
}
}

namespace sub2{
void solve(){
    int x=0;
    for(int i=1;i<=n;i++)x^=a[i];
    if(x==b[1]){
        printf("Yes\n");
        for(int i=1;i<=n-m;i++)printsp(1);
        puts("");
    }else printf("No\n");
}
}

namespace sub3{
int f[maxn][maxn][maxn][2];
void dfs(int x,int y,int z,int o){
    // debug("x=%lld\n",x);
    if(f[x][y][z][o]!=-1)return ;
    if(x==2){
        if(o==0)f[x][y][z][o]=1;
        else f[x][y][z][o]=0;
        return ;
    }
    // debug("%lld %lld %lld %lld\n",x,y,z,o);
    // if(x<2)debug("???\n");
    int t=x-y-z;
    bool fl=0;
    if(y>2){
        dfs(x-1,y-2,z+1,o);
        fl|=f[x-1][y-2][z+1][o];
    }
    if(y==2){
        dfs(x-1,t,0,o^1);
        fl|=f[x-1][t][0][o^1];
    }
    if(z>2){
        dfs(x-1,y+1,z-2,o);
        fl|=f[x-1][y+1][z-2][o];
    }
    if(z==2){
        dfs(x-1,y+1,0,o);
        fl|=f[x-1][y+1][0][o];
    }
    f[x][y][z][o]=fl;
    // if(x==3&&y==2&&z==0&&o==1)debug("%lld\n",f[x][y][z][o]);
}
void init(){
    memset(f,-1,sizeof(f));
    for(int i=2;i<=250;i++)
        for(int j=1;j<i;j++)
            for(int k=0;j+k<i;k++)
                for(int p=0;p<2;p++)dfs(i,j,k,p);
}
void solve(){
    for(int i=1;i<=n-1;i++)
        for(int j=i+2;j<=n+1;j++){
            int p1=0,p2=0;
            for(int k=1;k<=i;k++)p1^=a[k];
            for(int k=j;k<=n;k++)p1^=a[k];
            for(int k=i+1;k<j;k++)p2^=a[k];
            if(p1==b[1]&&p2==b[2]&&f[n][i][n+1-j][0]){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)printsp(1);
                puts("");
                return ;
            }
            if(p1==b[2]&&p2==b[1]&&f[n][i][n+1-j][1]){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++)printsp(1);
                puts("");
                return ;
            }
        }
    printf("No\n");
}
}

bool Men;

signed main(){
    freopen("night.in","r",stdin),freopen("night.out","w",stdout);
    debug("%.6lfMB\n",(&Mbe-&Men)/1048576.0);
    read(caseid),read(T);
    if(caseid>3)sub3::init();
    while(T--){
        read(n),read(m);
        for(int i=1;i<=n;i++)read(a[i]);
        for(int i=1;i<=m;i++)read(b[i]);
        if(n==m){
            sub0::solve();
            continue;
        }
        if(m==1){
            sub2::solve();
            continue;
        }
        if(n<=16){
            sub1::solve();
            continue;
        }
        // debug("ok\n");
        sub3::solve();
    }
    debug("%.6lfms\n",1e3*clock()/CLOCKS_PER_SEC);
}