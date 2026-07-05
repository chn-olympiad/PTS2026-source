#include <bits/stdc++.h>
#define int long long
#define Il inline
#define fi first
#define se second
#define vec vector
#define pb push_back
#define IT ::iterator
#define p_q priority_queue

using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef unsigned long long ull;
typedef double db;
const int N=1e5;
const db eps=1e-9;

int testcase,n,Q,vt[N+5][25],lg[N+5],de[N+5];
vec<int>v[N+5],v1,v2;

Il int f1(int x,int y,int rt){
    if(x==y)return 1;
    if(x==rt){
        return (y^rt?2:1);
    }else{
        return (y^rt?3:2);
    }
}

Il void solve1(){
    int rt=1;
    for(int i=1;i<=n;i++){
        if((int)v[i].size()==n-1){
            rt=i;break;
        }
    }
    while(Q--){
        int x,y,ox,oy,z;cin>>x>>y>>ox>>oy>>z;
        v1.resize(0),v2.resize(0),v1.pb(x),v2.pb(y);
        if(x^y){
            if(ox){
                v1.pb(y);
                if((x^rt)&&(y^rt)){
                    v1.pb(rt);
                }
            }
            if(oy){
                v2.pb(x);
                if((x^rt)&&(y^rt)){
                    v2.pb(rt);
                }
            }
        }
        int cnt=0;
        for(int i:v1){
            for(int j:v2){
                cnt+=(f1(i,j,rt)<=z);
            }
        }
        cout<<cnt<<'\n';
    }
    return;
}

Il void dfs(int p,int fr){
    de[p]=de[vt[p][0]=fr]+1;
    for(int i=1;i<=lg[n];i++){
        vt[p][i]=vt[vt[p][i-1]][i-1];
    }
    for(int i:v[p]){
        if(i==fr)continue;
        dfs(i,p);
    }
    return;
}

Il int lca(int x,int y){
    if(de[x]<de[y]){
        swap(x,y);
    }
    while(de[x]^de[y]){
        x=vt[x][lg[de[x]-de[y]]];
    }
    if(x==y)return x;
    for(int i=lg[n];~i;i--){
        if(vt[x][i]==vt[y][i])continue;
        x=vt[x][i],y=vt[y][i];
    }
    return vt[x][0];
}

Il int dis(int x,int y){
    return de[x]+de[y]-(de[lca(x,y)]<<1);
}

Il void solve2(){
    while(Q--){
        int x,y,ox,oy,z;cin>>x>>y>>ox>>oy>>z;
        if(ox){
            if(oy){
                cout<<dis(x,y)+1<<'\n';
            }else{
                cout<<"1\n";
            }
        }else if(oy){
            cout<<"1\n";
        }else{
            cout<<(x==y)<<'\n';
        }
    }
    return;
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    for(int i=2;i<=N;i++){
        lg[i]=lg[i>>1]+1;
    }
    cin>>testcase>>n;
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y,v[x].pb(y),v[y].pb(x);
    }
    dfs(1,0);
    cin>>Q;
    if(testcase==1){
        solve1();
    }else if(testcase==2){
        solve2();
    }
    return 0;
}