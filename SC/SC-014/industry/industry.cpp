#include<bits/stdc++.h>
using namespace std;
vector<int>e[100010];
int cid,n,m,tot,dep[300010],flg[300010],f[5010][6010];
pair<int,int>val[300010];
vector<pair<int,int> >vc[300010];
vector<int>p[300010];
unordered_map<long long,int>mp;
#define id(x,y) mp[x*(n+1)+y]
void dfs2(int now,int fa,int fr,int op=0){
    f[now][fr]=fa;
    if(op)
        vc[fr].push_back({now,fa});
    for(int to:e[now])
        if(to!=fa)
            dfs2(to,now,fr,1);
}
void dfs1(int now,int fa){
    int w=id(now,fa);
    if(flg[w])return;
    flg[w]=1;
    dep[w]=0;
    dfs2(now,fa,w);
    for(int to:e[now])
        if(to!=fa){
            dfs1(to,now);
            dep[w]=max(dep[w],dep[id(to,now)]+1);
        }
}
bool cmp(int x,int y){
    for(int j=0;j<min(vc[x].size(),vc[y].size());j++)
        if(vc[x][j]!=vc[y][j])
            return vc[x][j]<vc[y][j];
    return vc[x].size()<vc[y].size();
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>cid>>n;
    for(int i=1;i<=n;i++)id(i,0)=++tot;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
        id(u,v)=++tot;
        id(v,u)=++tot;
    }
    for(int i=1;i<=n;i++)
        dfs1(i,0);
    for(int i=1;i<=tot;i++)
        p[dep[i]].push_back(i);
    for(int i=0;i<=n;i++){
        for(int x:p[i]){
            for(int j=0;j<vc[x].size();j++)
                vc[x][j]=val[id(vc[x][j].first,vc[x][j].second)];
            sort(vc[x].begin(),vc[x].end());
            reverse(vc[x].begin(),vc[x].end());
        }
        sort(p[i].begin(),p[i].end(),cmp);
        int d=0;
        for(int j=0;j<p[i].size();j++){
            if(j==0||cmp(p[i][j-1],p[i][j]))
                d++;
            val[p[i][j]]={i,d};
        }
    }
    // for(int i=1;i<=n;i++){
    //     cerr<<"* "<<i<<' '<<0<<' '<<val[id(i,0)].first<<' '<<val[id(i,0)].second<<'\n';
    //     for(int to:e[i])
    //         cerr<<"* "<<i<<' '<<to<<' '<<val[id(i,to)].first<<' '<<val[id(i,to)].second<<'\n';
    // }
    cin>>m;
    for(int i=1,s,t,ox,oy,r;i<=m;i++){
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0&&oy==0){
            if(r==1){
                if(s==t)cout<<1<<'\n';
                else cout<<0<<'\n';
            }else{
                //cerr<<"# "<<s<<' '<<t<<' '<<f[t][s]<<'\n';
                if(val[id(t,f[t][s])]<vc[s][r-2])
                    cout<<0<<'\n';
                else 
                    cout<<1<<'\n';
            }
        }
    }
    return 0;
}