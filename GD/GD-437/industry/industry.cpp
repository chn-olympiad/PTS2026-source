#include<bits/stdc++.h>
using namespace std;
#define T3 main
#define score_16 0
#define not_this 0
vector<int> e[101010];
int cnt=0;
struct node{
    vector<node*> e;
}p[101010];
int mp[4010101];
int lst[4010101];
int id;
bool operator <(const node &a,const node &b){
    if(!b.e.size())return 0; 
    if(!a.e.size())return 1;
    int x=(&a-p)*2001+(&b-p);
    if(lst[x]==id)return mp[x];
    lst[x]=id;
    for(int i=0;i<min(a.e.size(),b.e.size());i++){
        cnt++;
        if(*b.e[i]<*a.e[i])return mp[x]=0;
        if(*a.e[i]<*b.e[i])return mp[x]=1;
    }
    if(a.e.size()<b.e.size())return mp[x]=1;
    return mp[x]=0;
}
void dfs(int now,int f){
    p[now].e.clear();
    for(auto x:e[now]){
        if(x==f)continue;
        dfs(x,now);
        p[now].e.push_back(&p[x]);
    }
    sort(p[now].e.begin(),p[now].e.end(),[](node* a,node* b){return *b<*a;});
}
int T3(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;cin>>c;
    int n;cin>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        e[u].push_back(v);e[v].push_back(u);
    }
    int m;cin>>m;
    for(int i=1;i<=m;i++){
        id=i;
        int s,t,ox,oy,k;
        cin>>s>>t>>ox>>oy>>k;
        if(ox||oy){
            return not_this;
        }
        dfs(s,0);
        int cnt=1;
        for(int i=1;i<=n;i++){
            if(p[t]<p[i])cnt++;
        }
        cout<<(cnt<=k)<<'\n';
    }
    cerr<<cnt<<'\n';
    return score_16;
}
