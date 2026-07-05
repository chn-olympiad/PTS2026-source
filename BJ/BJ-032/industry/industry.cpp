#include<iostream>
#include<vector>
#include<queue>
#include<map>
#include<algorithm>
using namespace std;
const int maxn=100005;
int cid,n,q,fa[maxn],dep[maxn],p[maxn];
vector<int> tree[maxn];
void dfs(int s){
    for(int j=0;j<tree[s].size();++j){
        int s_=tree[s][j];
        if(s_==fa[s])continue;
        fa[s_]=s;
        dep[s_]=dep[s]+1;
        dfs(s_);
    }
}
int solve_sub1(int x,int y){
    if(x==y)return 1;
    if(tree[x].size()==n-1)return 2;
    if(tree[y].size()==n-1)return 2;
    return 3;
}
int ys[maxn],val[maxn];
map<vector<int>,vector<int>> mp;
vector<int> nw;
void dfs_(int s){
    for(int j=0;j<tree[s].size();++j){
        int s_=tree[s][j];
        if(s_==fa[s])continue;
        nw.push_back(val[s_]);
        dfs_(s_);
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>cid>>n;
    for(int i=1;i<n;++i){
        int u,v;cin>>u>>v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    dfs(1);
    cin>>q;
    while(q--){
        int s,t,o1,o2,r;cin>>s>>t>>o1>>o2>>r;
        if(cid==1){
            vector<int> v1,v2;
            int u=s,v=s;if(o1)v=t;
            if(dep[u]<dep[v])swap(u,v);
            while(dep[u]>dep[v])v1.push_back(u),u=fa[u];
            while(u!=v)v1.push_back(u),v1.push_back(v),u=fa[u],v=fa[v];
            v1.push_back(u);
            u=t,v=t;if(o2)v=s;
            if(dep[u]<dep[v])swap(u,v);
            while(dep[u]>dep[v])v2.push_back(u),u=fa[u];
            while(u!=v)v2.push_back(u),v2.push_back(v),u=fa[u],v=fa[v];
            v2.push_back(u);
            int res=0;
            for(int i=0;i<v1.size();++i)for(int j=0;j<v2.size();++j){
                if(solve_sub1(v1[i],v2[j])<=r)++res;
            }
            cout<<res<<'\n';
            continue;
        }
        if(cid==2){
            int u=s,v=s;if(o1)v=t;
            if(dep[u]<dep[v])swap(u,v);
            while(dep[u]>dep[v])p[u]++,u=fa[u];
            while(u!=v)p[u]++,p[v]++,u=fa[u],v=fa[v];
            p[u]++;
            int res=0;
            u=t,v=t;if(o2)v=s;
            if(dep[u]<dep[v])swap(u,v);
            while(dep[u]>dep[v])res+=p[u],u=fa[u];
            while(u!=v)res+=p[u]+p[v],u=fa[u],v=fa[v];
            res+=p[u];
            u=s,v=s;if(o1)v=t;
            if(dep[u]<dep[v])swap(u,v);
            while(dep[u]>dep[v])p[u]=0,u=fa[u];
            while(u!=v)p[u]=p[v]=0,u=fa[u],v=fa[v];
            p[u]=0;
            cout<<res<<'\n';
            continue;
        }
        for(int i=1;i<=n;++i){
            ys[i]=tree[i].size();
            if(i!=s)ys[i]--;
        }
        fa[s]=0;
        dfs(s);
        mp.clear();
        queue<int> q;
        for(int i=1;i<=n;++i)if(ys[i]==0)q.push(i);
        for(int i=1;i<=n;++i)val[i]=0;
        int cnt=0;mp.clear();
        while(!val[t]){
            while(q.size()){
                int x=q.front();q.pop();
                nw.clear();
                dfs_(x);
                sort(nw.begin(),nw.end());
                reverse(nw.begin(),nw.end());
                mp[nw].push_back(x);
            }
            map<vector<int>,vector<int>>::iterator it=mp.begin();
            cnt+=it->second.size();
            for(int i=0;i<it->second.size();++i){
                int x=it->second[i];
                val[x]=cnt;
                if(fa[x]){
                    ys[fa[x]]--;
                    if(!ys[fa[x]])q.push(fa[x]);
                }
            }
            mp.erase(it);
        }
        if(n-val[t]+1<=r)cout<<"1\n";else cout<<"0\n";
    }
    return 0;
}