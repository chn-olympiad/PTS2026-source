#include<bits/stdc++.h>
#include<bits/extc++.h>
#define inf 0x3f3f3f3f3f
#define ll long long
#define rst(a,x) memset(a,x,sizeof(a))
#define cmax(a,b) a=max(a,b)
#define cmin(a,b) a=min(a,b)
#define ls p<<1
#define rs p<<1|1
#define lowbit(x) ((x)&(-x))
#define pb push_back
#define btp __builtin_popcount

using namespace std;
using namespace __gnu_pbds;

const int N(205);

int n,K,a[N],c1[N],c2[N],nxt[N];

struct Node{
    int k,p,v;
    bool typ;
};

gp_hash_table <int,int> res;

int get(Node x){
    return x.v*(n+1)*(K+1)*2+x.p*(K+1)*2+x.k*2+x.typ;
}

Node get(int x){
    Node tmp;
    tmp.typ=x%2;
    x>>=1;
    tmp.k=x%(K+1);
    x/=(K+1);
    tmp.p=x%(n+1);
    x/=(n+1);
    tmp.v=x;
    return tmp;
}

void print(int x){
    if(res[x]==-2) return ;
    int v=res[x];
    print(v>>1);
    cout<<(v&1);
}

void solve(){
    cin>>n>>K;
    for(int i=1;i<=n;i++){
        char ch;cin>>ch;
        a[i]=ch-'0';
    }
    a[n+1]=0;
    if(n==1&&K==1){
        if(a[1]==0) cout<<"Impossible\n";
        else cout<<10<<'\n';
        return ;
    }
    for(int i=2;i<=n;i++){
        int j=nxt[i-1];
        while(j&&a[j+1]!=a[i]){
            j=nxt[j];
        }
        nxt[i]=j+(a[j+1]==a[i]);
    }
    for(int i=1;i<=n;i++){
        c1[i]=(i<n);c2[i]=0;
        c2[i]=(a[i+1]==1);
        int j=nxt[i];
        while(j){
            c1[i]++;
            c2[i]+=(a[j+1]==1);
            j=nxt[j];
        }
        c2[i]+=(a[1]==1);
        // cout<<c1[i]<<' '<<c2[i]<<' '<<nxt[i]<<'\n';
    }
    c2[0]=(a[1]==1);
    queue <Node> Q;
    res.clear();
    auto upd=[&](Node x,int v,bool typ){
        if(x.k<0) return ;
        int val=get(x);
        if(res.find(val)!=res.end()) return ;
        res[val]=v*2+typ;
        Q.push(x);
    };
    upd((Node){K,0,0,0},-1,0);
    while(!Q.empty()){
        Node x=Q.front();Q.pop();
        int num=get(x);
            // cout<<x.k<<' '<<x.p<<' '<<x.v<<' '<<x.typ<<'\n';
        if(x.k==0&&x.typ){
            // cout<<"???\n";
            print(num);
            cout<<'\n';
            return ;
        }
        if(x.v>x.k) continue;
        for(int i=0;i<2;i++){
            Node y=x;
            int p=x.p;
            if(i==0) y.v+=c2[p];
            while(p&&(p==n||a[p+1]!=i)){
                p=nxt[p];
            }
            p+=(a[p+1]==i);
            y.k-=c1[p];
            y.k-=y.v;
            y.p=p;
            // if(x.k==9) cout<<i<<' '<<y.k<<'\n';
            if(p==n) y.typ=1;
            upd(y,num,i);
        }
    }
    cout<<"Impossible\n";
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int t;cin>>t>>t;
    while(t--) solve();


    return 0;
}