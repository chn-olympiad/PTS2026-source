#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

const int maxn=1e5+10,Smaxn=2000+10;
int tc,n,m,fa[maxn],dep[maxn],vis[maxn],rk[Smaxn][Smaxn];
vector<int> grp[maxn];

void solve_flower(){
    int rt=0;
    for(int i=1;i<=n;i++)if(grp[i].size()==n-1)rt=i;
    auto solve=[&](int x, int y, int r) -> int{
        if(x==rt){
            if(y==rt)return r>=1;
            return r>=2;
        }
        if(x==y)return r>=1;
        if(y==rt)return r>=2;
        return r>=3;
    };
    while(m--){
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        if(s==t)ox=oy=0;
        int ans=0;
        if(!ox&&!oy)ans+=solve(s,t,r);
        else if(!ox){
            ans++; ans+=solve(s,t,r);
            if(s!=rt&&t!=rt)ans+=solve(s,rt,r);
        }else if(!oy){
            ans++; ans+=solve(s,t,r);
            if(s!=rt&&t!=rt)ans+=solve(rt,t,r);
        }else{
            if(s==rt||t==rt)ans+=2,ans+=solve(s,t,r),ans+=solve(t,s,r);
            else ans+=3,ans+=solve(s,t,r),ans+=solve(s,rt,r),ans+=solve(rt,t,r),ans+=solve(rt,s,r),ans+=solve(t,s,r),ans+=solve(t,rt,r);
        }
        cout<<ans<<"\n";
    }
}
void dfs(int cur, int pa){
    fa[cur]=pa; dep[cur]=dep[pa]+1;
    for(auto x:grp[cur])if(x!=pa)dfs(x,cur);
}
void mark(int x, int y, int v){
    if(dep[x]<dep[y])swap(x,y);
    while(dep[x]>dep[y])vis[x]=v,x=fa[x];
    while(x!=y)vis[x]=vis[y]=v,x=fa[x],y=fa[y];
    vis[x]=v;
}
int query(int x, int y){
    int ans=0;
    if(dep[x]<dep[y])swap(x,y);
    while(dep[x]>dep[y])ans+=vis[x],x=fa[x];
    while(x!=y)ans+=vis[x]+vis[y],x=fa[x],y=fa[y];
    ans+=vis[x];
    return ans;
}
void solve_r1(){
    dfs(1,0);
    while(m--){
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        if(!ox)mark(s,s,1);
        else mark(s,t,1);
        if(!oy)cout<<query(t,t)<<"\n";
        else cout<<query(s,t)<<"\n";
        if(!ox)mark(s,s,0);
        else mark(s,t,0);
    }
}
struct node{
    bool typ;
    vector<node*> children;
    int id;
    
    bool operator<(const node other)const{
        if(other.typ)return 0;
        if(typ)return 1;
        for(int i=0;i<min(children.size(),other.children.size());i++)if(*children[i]!=*other.children[i])return *children[i]<*other.children[i];
        return children.size()<other.children.size();
    }
    bool operator!=(const node other)const{
        if(children.size()!=other.children.size())return true;
        if(typ!=other.typ)return true;
        if(typ)return false;
        for(int i=0;i<min(children.size(),other.children.size());i++)if(*children[i]!=*other.children[i])return true;
        return false;
    }
}; node* nodes[Smaxn];
void dfs2(int cur, int pa){
    nodes[cur]->id=cur;
    nodes[cur]->children.clear();
    bool leaf=true;
    for(auto x:grp[cur])if(x!=pa)dfs2(x,cur),leaf=false,nodes[cur]->children.push_back(nodes[x]);
    if(leaf){
        nodes[cur]->typ=1;
        return;
    }
    nodes[cur]->typ=0;
    sort(nodes[cur]->children.begin(), nodes[cur]->children.end(), [](const node* a, const node* b){ return *b<*a; });
}
void solve_bruteforce(){
    for(int i=1;i<=n;i++)nodes[i]=new node;
    for(int i=1;i<=n;i++){
        dfs2(i,0);
        sort(nodes+1,nodes+n+1,[](const node* a, const node* b){ return *a<*b; });
        int rnk=1;
        for(int j=n;j>=1;j--){
            if(j!=n&&*nodes[j]!=*nodes[j+1])rnk=n-j+1;
            rk[i][nodes[j]->id]=rnk;
        }
    }
    while(m--){
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        cout<<(rk[s][t]<=r)<<"\n";
    }
}

int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin>>tc>>n;
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        grp[u].push_back(v);
        grp[v].push_back(u);
    }
    cin>>m;
    if(tc==1)solve_flower();
    else if(tc==2)solve_r1();
    else solve_bruteforce();
}