#include<bits/stdc++.h>
using namespace std;

#define int long long
#define loop(i,a,b) for(int i=a;i<=b;i++)
#define roop(i,a,b) for(int i=a;i>=b;i--)

const int N=5e3+5,mod=998244353;
int c,t,n;
vector <int> a[N];
int len[N];
struct fen{
    int p,q;
};
struct edge{
    int to;
    fen w;
};
fen siz[N];
vector <edge> e[N];

int gcd(int x,int y){
    if(y==0) return x;
    return gcd(y,x%y);
}
fen calc(fen x,fen y){
    int a,b;
    int xp=x.p,xq=x.q;
    int yp=y.p,yq=y.q;
    b=(xq*yq)/gcd(xq,yq);
    a=xp*(b/xq)+yp*(b/yq);
    int tmp=gcd(a,b);
    a/=tmp;
    b/=tmp;
    return {a,b};
}
void dfs(int u,int fa){
    if(a[u].size()==0) return ;
    int sumlen=0;
    for(int v:a[u]){
        if(v==fa) continue;
        dfs(v,u);
        sumlen+=len[v];
    }
    for(int v:a[u]){
        e[u].push_back({v,calc({1,1},{-len[v],sumlen})});
        len[u]=max(len[u],len[v]+1);
    }
}
void dfs2(int u,fen faw,fen fafaw,fen fasum,fen fafasum,fen val,int dep){
    siz[u]=val;
    fen cur={0,1};
    for(edge i:e[u]){
        int v=i.to;
        fen w=i.w;
        cur=calc(cur,w);
        dfs2(v,w,faw,cur,fasum,calc({fafasum.p*fasum.p,fafasum.q*fasum.q},{fafasum.p*fasum.p,fafasum.q*fasum.q}),dep+1);
    }
    return ;
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n;
        loop(i,1,n){
            a[i].clear();
            len[i]=1;
            siz[i]={0,0};
        }
        bool tepan=1;
        loop(i,1,n-1){
            int u,v;
            cin>>u>>v;
            if(u!=i or v!=i+1) tepan=0;
            a[u].push_back(v);
        }
        if(tepan==1){
            cout<<0<<"\n";
            continue;
        }
        dfs(1,0);
        dfs2(1,{0,1},{0,1},{0,1},{0,1},{1,1},0);
        fen ans={0,1};
        loop(i,1,n){
            ans=calc(ans,siz[i]);

        }
        int p=ans.p;
        int q=ans.q;
        cout<<p<<"/"<<q<<"\n";
        int tmp=0;
        while(tmp<mod){
            p+=mod;
            tmp=p/q;
            if(tmp*q%mod==p){
                cout<<tmp<<"\n";
                break;
            }
        }
    }
    return 0;
}
