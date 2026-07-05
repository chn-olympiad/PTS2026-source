#include<bits/stdc++.h>
#define ll long long
#define INF 1e9
#define LLINF 1e18
#define inf 0x3f3f3f3f
#define ull unsigned ll
#define ld long double
#define FILE1(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define FILE2(x) freopen(x".in","r",stdin),froepen(x".ans","w",stdout)
#define FILE3(x) freopen(x".in","r",stdin)
#define Mod 998244353
#define N 255
using namespace std;
int read(){
    int x=0,f=1,ch=getchar();
    for(;!isdigit(ch);ch=getchar()) f=(ch=='-')?-1:1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+(ch^48);
    return x*f;
}
int cid,T,n,m,a[N],b[N],c[N];
bool ok;
void dfs(deque<int>q,int cnt,string ans){
    if(ok) return;
    if(cnt==n-m){
        int tot=0;
        while(!q.empty()) c[++tot]=q.front(),q.pop_front();
        bool fl=true;
        for(int i=1;i<=m;++i) fl&=(c[i]==b[i]);
        if(fl){
            puts("Yes");
            for(int i=1;i<=n-m;++i) printf("%c ",ans[i-1]);
            puts(""),ok=true;
        }
        return;
    }
    {
        int x=q.front();q.pop_front();
        int y=q.front();q.pop_front();
        q.push_back(x^y);ans+="1";
        dfs(q,cnt+1,ans);
        ans.pop_back();
        q.pop_back(),q.push_front(y),q.push_front(x);
    }
    {
        int x=q.back();q.pop_back();
        int y=q.back();q.pop_back();
        q.push_front(x^y);ans+="2";
        dfs(q,cnt+1,ans);
        ans.pop_back();
        q.pop_front(),q.push_back(y),q.push_back(x);
    }
}
void solve(){
    n=read(),m=read();
    for(int i=1;i<=n;++i) a[i]=read();
    for(int i=1;i<=m;++i) b[i]=read();
    if(m==1){
        int Xor=0;
        for(int i=1;i<=n;++i) Xor^=a[i];
        if(Xor==b[1]){
            puts("Yes");
            for(int i=1;i<n;++i) printf("1 ");
            puts("");
        }
        else puts("No");
    }
    else{
        deque<int>q;ok=false;
        for(int i=1;i<=n;++i) q.push_back(a[i]);
        dfs(q,0,"");
        if(!ok) puts("No");
    }
}
int main(){
    FILE1("night");
    cid=read(),T=read();
    while(T--) solve();
    return 0;
}