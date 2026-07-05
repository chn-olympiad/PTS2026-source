#include<bits/stdc++.h>
typedef long long LL;
const int N=1e5+10;
namespace problem{

bool BEgin;
int n,m;
std::vector<int> G[N];
int s[N],t[N],r[N],as[N],ct[N];
int rk[N],nk[N],in[N],fa[N],dep[N];
std::vector<std::pair<int,int> > qr[N];
std::vector<int> a[N];
void dfs(int u,int ff){
    dep[u]=1;
    for(int v:G[u]){
        if(v==ff)continue;
        dfs(v,u);
        in[u]++;
        fa[v]=u;
        dep[u]=std::max(dep[v]+1,dep[u]);
    }
}
bool cmp(int x,int y){
    return a[x]>a[y];
}
void subtask1(){
    for(int i=1;i<=m;i++){
        int o1,o2;
        std::cin>>s[i]>>t[i]>>o1>>o2>>r[i];
        qr[s[i]].push_back({t[i],i});
    }
    for(int i=1;i<=n;i++){
        if(qr[i].size()==0)continue;
        for(int j=1;j<=n;j++){
            a[j].clear();
            ct[j]=in[j]=fa[j]=nk[j]=rk[j]=0;
        }
        dfs(i,0);
        std::queue<int> q;
        std::vector<int> st;
        int ind=0,cnt=0;
        for(int j=1;j<=n;j++){
            if(dep[j]==1){
                q.push(j);
            }
        }
        ind=1;
        int ld=1;
        std::vector<std::vector<int> > v;
        int tot=0,idx=1;
        while(!q.empty()){
            int u=q.front();q.pop();
//            std::cout<<u<<" "<<dep[u]<<" "<<in[fa[u]]<<"U \n";
            if(dep[u]!=ld){//calc;
//                std::cerr<<st.size()<<" "<<st[0]<<"size\n";
                for(auto ss:st)std::sort(a[ss].begin(),a[ss].end(),std::greater<int>());
                std::sort(st.begin(),st.end(),cmp);
                int nn=st.size()-1;
                idx=tot+1;
                nk[st[nn]]=idx;
                tot++;
                a[fa[nn]].push_back(nk[nn]);
                for(int j=nn-1;j>=0;j--){
                    if(a[st[j]]==a[st[j+1]]){
                        nk[st[j]]=idx;
                    }else{
                        idx=tot+1;
                        nk[st[j]]=idx;
                    }
                    tot++;
                    a[fa[j]].push_back(nk[j]);
                }
                v.push_back(st);
                st.clear();
                ld=dep[u];
            }
            in[fa[u]]--;
            if(fa[u] && in[fa[u]]==0)q.push(fa[u]);
            st.push_back(u);
        }
        rk[i]=1;
        cnt=1,ind=2;
        for(auto it=v.rbegin();it!=v.rend();it++){
            auto vv=(*it);
            ind=cnt+1;
            rk[vv[0]]=ind;
            cnt++;
            for(int j=1;j<vv.size();j++){
                if(a[vv[j]]==a[vv[j-1]]){
                    rk[vv[j]]=ind;
                }else{
                    ind=cnt+1;
                    rk[vv[j]]=ind;
                }
                cnt++;
            }
        }
//        std::cerr<<"aaa";
        for(auto qq:qr[i]){
            int tt=qq.first,id=qq.second;
//            std::cout<<i<<" "<<id<<" "<<tt<<" "<<rk[tt]<<" "<<r[id]<<"ans\n";
            if(rk[tt]<=r[id])as[id]=1;
            else as[id]=0;
        }
//        std::cerr<<a[5][0]<<" "<<a[15][0]<<"dytr\n";
//        for(int j=1;j<=n;j++){
//            std::cout<<i<<" "<<j<<" "<<rk[j]<<" "<<nk[j]<<"\n";
//        }
    }
    for(int i=1;i<=m;i++){
        std::cout<<as[i]<<"\n";
    }
}
bool ENd;
void solve(){
    int C;
    std::cin>>C>>n;
    for(int i=1;i<n;i++){
        int u,v;
        std::cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    std::cin>>m;
    if(1){
        subtask1();
    }
}
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    std::cout.tie(0);

    problem::solve();
    return 0;
}
/*
0
12
1 2
2 3
2 4
2 5
6 4
7 4
8 7
9 7
10 5
11 10
12 1
2
1 2 0 0 1
1 2 0 0 2
0
23
13 12
18 8
17 15
4 7
17 9
1 11
23 14
23 16
7 21
11 22
19 7
13 20
15 6
5 14
1 23
7 5
10 19
17 8
13 22
20 6
9 3
4 2
6
14 15 0 0 9
14 5 0 0 9
14 7 0 0 10
14 7 0 0 11
14 17 0 0 11
14 17 0 0 10
*/

