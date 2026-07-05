#include<bits/stdc++.h>
using namespace std;

#define int long long
#define loop(i,a,b) for(int i=a;i<=b;i++)
#define roop(i,a,b) for(int i=a;i>=b;i--)

const int N=1e5+5;
int c,n,m;
vector <int> a[N];
int fa[N][25];
struct node{
    int dep,siz;
    int id;
}p[N];
int x,y;

bool cmp(node i,node j){
    if(i.dep==j.dep){
        if(i.siz==j.siz){
            if(i.id==y) return true;
            return false;
        }
        return i.siz>j.siz;
    }
    return i.dep>j.dep;
}
bool cmp2(node i,node j){
    return i.id<j.id;
}
void dfs(int u,int fa){
    if(a[u].size()==1 and fa!=0){
        p[u].siz=0;
        p[u].dep=1;
        return ;
    }
    for(int v:a[u]){
        if(v==fa) continue;
        dfs(v,u);
        p[u].dep=max(p[u].dep,p[v].dep+1);
        p[u].siz+=p[v].siz;
    }
    return ;
}
int F(){
    memset(p,0,sizeof p);
    loop(i,1,n) p[i].siz=1,p[i].id=i;
    dfs(x,0);
    sort(p+1,p+n+1,cmp);
    loop(i,1,n){
        if(p[i].id==y){
            return i;
        }
    }
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;
    cin>>n;
    loop(i,1,n-1){
        int u,v;cin>>u>>v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0 and oy==0){
            x=s,y=t;
            if(F()<=r){
                cout<<1<<"\n";
                sort(p+1,p+n+1,cmp2);
            }
            else{
                cout<<0<<"\n";
            }
        }
    }
    return 0;
}
