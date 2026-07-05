#include<bits/stdc++.h>
using namespace std;
const int N=205,M=3e3+5,mod1=1e9+7,mod2=1e9+9,P=131;
struct Hsh{
    int h1,h2;
}h[N];
Hsh operator+(const Hsh&x,char c){
    return{
        (int)((1ll*x.h1*P+c)%mod1),
        (int)((1ll*x.h2*P+c)%mod2)
    };
}
bool operator<(Hsh x,Hsh y){
    return x.h1==y.h1?x.h2<y.h2:x.h1<y.h1;
}
typedef pair<int,int>pii;
#define fi first
#define se second
map<Hsh,int>mp;
int cur,L[N*N],R[N*N],nxt[N*N][2],val[N*N];
int n,k;
int p1[N],p2[N];
int dp[M][N*N/2][2];
int pre[M][N*N/2][2];
bool pre1[M][N*N/2][2];
char s[N];
int get_pre(int a,int b){
    if(b==nxt[a][0])return '0';
    if(b==nxt[a][1])return '1';
    assert(0);
}
Hsh get(int l,int r){
    return{
        (int)((h[r].h1+mod1-1ll*h[l-1].h1*p1[r-l+1]%mod1)%mod1),
        (int)((h[r].h2+mod2-1ll*h[l-1].h2*p2[r-l+1]%mod2)%mod2)
    };
}
Hsh get_pre(int l,int r,char c){
    auto res=get(l,r);
    res.h1=(res.h1+1ll*p1[r-l+1]*c)%mod1;
    res.h2=(res.h2+1ll*p2[r-l+1]*c)%mod2;
    return res;
}
struct Node{
    int v,pos,op;
};
int solve(){
    scanf("%d%d%s",&n,&k,s+1);mp.clear();
    p1[0]=p2[0]=1;
    for(int i=1;i<=n;i++)p1[i]=1ll*p1[i-1]*P%mod1,p2[i]=1ll*p2[i-1]*P%mod2;
    for(int i=1;i<=n;i++)h[i]=h[i-1]+s[i];
    cur=0;
    mp[get(1,n)]=++cur;
    L[cur]=1,R[cur]=n;
    val[cur]=n-1;
    for(int i=1;i<=n;i++)for(int j=i;j<n;j++)if(!mp.count(get(i,j))){
        mp[get(i,j)]=++cur;
        L[cur]=i,R[cur]=j;
        int nw=0;
        while(s[i+nw]==s[1+nw]&&nw<j-i+1)nw++;
        if(s[1+nw]=='1')val[cur]=-1;
        else val[cur]=nw;
    }
    int nw_cur=cur;
    h[n+1]=h[n]+'0';s[n+1]='0';
    for(int i=2;i<=n+1;i++)if(!mp.count(get(i,n+1))){
        mp[get(i,n+1)]=++cur;
        L[cur]=i,R[cur]=n+1;
        int nw=0;
        while(s[i+nw]==s[1+nw])nw++;
        if(s[i+nw]=='0')val[cur]=-1;
        else val[cur]=nw;
    }
    int cur0=cur;
    h[n+1]=h[n]+'1';s[n+1]='1';
    for(int i=2;i<=n+1;i++)if(!mp.count(get(i,n+1))){
        mp[get(i,n+1)]=++cur;
        L[cur]=i,R[cur]=n+1;
        int nw=0;
        while(s[i+nw]==s[1+nw])nw++;
        if(s[i+nw]=='0')val[cur]=-1;
        else val[cur]=nw;
    }
    for(int i=2;i<=n;i++)for(int j=n;j<=n;j++)if(!mp.count(get(i,j))){
        mp[get(i,j)]=++cur;
        L[cur]=i,R[cur]=j;
        int nw=0;
        while(s[i+nw]==s[1+nw]&&nw<j-i+1)nw++;
        if(s[i+nw]=='0')val[cur]=j-i+1;
        else val[cur]=nw;
    }
    for(int i=1;i<=nw_cur;i++){
        int l=L[i],r=R[i];
        while(!mp.count(get_pre(l,r,'0')))r--;
        nxt[i][0]=mp[get_pre(l,r,'0')];
        r=R[i];
        while(!mp.count(get_pre(l,r,'1')))r--;
        nxt[i][1]=mp[get_pre(l,r,'1')];
    }
    h[n+1]=h[n]+'0';s[n+1]='0';
    for(int i=nw_cur+1;i<=cur0;i++){
        int l=L[i],r=R[i];
        while(!mp.count(get_pre(l,r,'0')))r--;
        nxt[i][0]=mp[get_pre(l,r,'0')];
        r=R[i];
        while(!mp.count(get_pre(l,r,'1')))r--;
        nxt[i][1]=mp[get_pre(l,r,'1')];
    }
    h[n+1]=h[n]+'1';s[n+1]='1';
    for(int i=cur0+1;i<=cur;i++){
        int l=L[i],r=R[i];
        while(!mp.count(get_pre(l,r,'0')))r--;
        nxt[i][0]=mp[get_pre(l,r,'0')];
        r=R[i];
        while(!mp.count(get_pre(l,r,'1')))r--;
        nxt[i][1]=mp[get_pre(l,r,'1')];
    }
    int a=mp[{'0','0'}],b=mp[{'1','1'}];
    for(int i=1;i<=k;i++)for(int j=1;j<=cur;j++)dp[i][j][0]=dp[i][j][1]=0;
    dp[s[1]=='1'||n!=1][a][(a==1)]=dp[s[1]=='1'&&n!=1][b][(b==1)]=1;
    queue<Node>q;
    q.push({s[1]=='1'||n!=1,a,(a==1)});
    q.push({s[1]=='1'&&n!=1,b,(b==1)});
    while(q.size()){
        auto x=q.front();q.pop();
        if(x.v==k&&x.op){
            int nw=x.pos,l=dp[x.v][x.pos][x.op],v=k,op=1;
            int len=l;
            for(int i=len;i>=1;i--){
                if(i==1){
                    putchar((nw==a)?'0':'1');
                }else{
                    putchar(get_pre(pre[v][nw][op],nw));
                    int v0=v-(val[nw]==-1?i:val[nw]);
                    int nw0=pre[v][nw][op];
                    int op0=pre1[v][nw][op];
                    v=v0,nw=nw0,op=op0;
                }
            }puts("");
            return 0;
        }
        int len=dp[x.v][x.pos][x.op]+1;
        int nw=nxt[x.pos][0],v=x.v+(val[nw]==-1?len:val[nw]),op=(x.op||(nw==1));
        if(v<=k&&!dp[v][nw][op]){
            dp[v][nw][op]=len;
            pre[v][nw][op]=x.pos;
            pre1[v][nw][op]=x.op;
            q.push({v,nw,op});
        }
        nw=nxt[x.pos][1],v=x.v+(val[nw]==-1?len:val[nw]),op=(x.op||(nw==1));
        if(v<=k&&!dp[v][nw][op]){
            dp[v][nw][op]=len;
            pre[v][nw][op]=x.pos;
            pre1[v][nw][op]=x.op;
            q.push({v,nw,op});
        }
    }
    puts("Impossible");
    return 0;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int t;scanf("%*d%d",&t);
    while(t--)solve();
    return 0;
}