#include <bits/stdc++.h>
using namespace std;
vector<int>g[100005];
int fa[100005][20],dep[100005],sz[100005];
void dfs(int u,int f){
    fa[u][0]=f;
    dep[u]=dep[f]+1;
    for(int i=1;i<=19;i++){
        fa[u][i]=fa[fa[u][i-1]][i-1];
    }
    sz[u]=1;
    for(int v:g[u]){
        if(v==f)continue;
        dfs(v,u);
        sz[u]+=sz[v];
    }
}
int c,n;
inline int rooted_sz(int u,int v){
    if(u==fa[v][0]){
        return sz[v];
    }else{
        return n-sz[u];
    }
}
int LCA(int u,int v){
    if(dep[u]>dep[v])swap(u,v);
    for(int i=19;i>=0;i--){
        if(dep[fa[v][i]]>=dep[u]){
            v=fa[v][i];
        }
    }
    if(u==v)return u;
    for(int i=19;i>=0;i--){
        if(fa[u][i]!=fa[v][i]){
            u=fa[u][i];
            v=fa[v][i];
        }
    }
    return fa[u][0];
}
int dis(int u,int v){
    return dep[u]+dep[v]-2*dep[LCA(u,v)];
}
int GX[4005][4005];
inline bool cmp(pair<int,int>a,pair<int,int>b){
    return rooted_sz(a.first,a.second)<rooted_sz(b.first,b.second);
}
int id[2005*2005];
inline bool cmp2(pair<int,int>a,pair<int,int>b){
    return GX[id[a.first*2000+a.second]][id[b.first*2000+b.second]]==2;
}
int Rk[2005],rk[2005][2005],fat[2005];
void dfs2(int u,int f){
    fat[u]=f;
    for(int v:g[u]){
        if(v==f)continue;
        dfs2(v,u);
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("industry12.in","r",stdin);
    freopen("industry12.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int m;
    cin>>m;
    if(c==1){
        int pos=0;
        for(int i=1;i<=n;i++){
            if(g[i].size()==n-1){
                pos=i;
            }
        }
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            vector<int>X,Y;
            if(ox==0){
                X.push_back(s);
            }else{
                X.push_back(s);
                if(t!=s)X.push_back(t);
                if(t!=pos&&s!=pos&&s!=t){
                    X.push_back(pos);
                }
            }
            if(oy==0){
                Y.push_back(t);
            }else{
                Y.push_back(t);
                if(t!=s)Y.push_back(s);
                if(t!=pos&&s!=pos&&s!=t){
                    Y.push_back(pos);
                }
            }
            int ans=0;
            for(int a:X){
                for(int b:Y){
                    int rk;
                    if(a==pos){
                        if(b==pos){
                            rk=1;
                        }else{
                            rk=2;
                        }
                    }else{
                        if(a==b){
                            rk=1;
                        }else if(b==pos){
                            rk=2;
                        }else rk=3;
                    }
                    ans+=(rk<=r);
                }
            }
            cout<<ans<<'\n';
        }
        return 0;
    }
    dfs(1,0);
    if(c==2){
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                if(s!=t){
                    cout<<0<<'\n';
                }else{
                    cout<<1<<'\n';
                }
            }else if(ox==1&&oy==1){
                cout<<dis(s,t)+1<<'\n';
            }else{
                cout<<1<<'\n';
            }
        }
        return 0;
    }
    if(c==5||c==6||c==7||c==8){
        vector<pair<int,int> >ve;
        for(int i=1;i<=n;i++){
            for(int v:g[i]){
                ve.push_back({i,v});
            }
        }
        sort(ve.begin(),ve.end(),cmp);
        for(int i=0;i<ve.size();i++){
            GX[i][i]=1;
            id[ve[i].first*2000+ve[i].second]=i;
            for(int j=0;j<i;j++){
                if(rooted_sz(ve[j].first,ve[j].second)==1){
                    if(rooted_sz(ve[i].first,ve[i].second)==1){
                        GX[i][j]=GX[j][i]=1;
                    }else{
                        GX[i][j]=2;
                        GX[j][i]=0;
                    }
                }else if(rooted_sz(ve[i].first,ve[i].second)==1){
                    GX[i][j]=0;
                    GX[j][i]=2;
                }else{
                    vector<pair<int,int> >soni,sonj;
                    for(int v:g[ve[i].second]){
                        if(v==ve[i].first){
                            continue;
                        }
                        soni.push_back({ve[i].second,v});
                    }
                    for(int v:g[ve[j].second]){
                        if(v==ve[j].first){
                            continue;
                        }
                        sonj.push_back({ve[j].second,v});
                    }
                    sort(soni.begin(),soni.end(),cmp2);
                    sort(sonj.begin(),sonj.end(),cmp2);
                    GX[i][j]=-1;
                    for(int idx=0;idx<soni.size()&&idx<sonj.size();idx++){
                        int I=soni[idx].first*2000+soni[idx].second;
                        int J=sonj[idx].first*2000+sonj[idx].second;
                        I=id[I];
                        J=id[J];
                        if(GX[I][J]!=1){
                            GX[i][j]=GX[I][J];
                            break;
                        }
                    }
                    if(GX[i][j]==-1){
                        if(soni.size()==sonj.size()){
                            GX[i][j]=1;
                        }else if(soni.size()<sonj.size()){
                            GX[i][j]=0;
                        }else{
                            GX[i][j]=2;
                        }
                    }
                    GX[j][i]=2-GX[i][j];
                }
            }
        }
        // for(int i=0;i<ve.size();i++){
        //     for(int j=0;j<ve.size();j++){
        //         cout<<i<<'-'<<j<<'-'<<GX[i][j]<<'\n';
        //     }
        // }
        for(int i=1;i<=n;i++){
            dfs2(i,0);
            vector<pair<int,int> >ve;
            for(int j=1;j<=n;j++){
                if(j!=i){
                    ve.push_back({fat[j],j});
                }
            }
            int P=i;
            sort(ve.begin(),ve.end(),cmp2);
            int tot=2;
            for(int i=0;i<ve.size();i++){
                int j=i;
                while(j+1<ve.size()&&GX[id[ve[i].first*2000+ve[i].second]][id[ve[j+1].first*2000+ve[j+1].second]]==1){
                    j++;
                }
                for(int p=i;p<=j;p++){
                    Rk[(ve[p].first==0?P:ve[p].second)]=tot;
                }
                tot+=(j-i+1);
                i=j;
            }
            for(int vl=1;vl<=n;vl++){
                rk[i][vl]=Rk[vl];
                if(vl==i){
                    rk[i][i]=1;
                }
                // cout<<i<<' '<<vl<<' '<<rk[i][vl]<<'\n';
            }
        }
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            cout<<(rk[s][t]<=r)<<'\n';
        }
    }
    return 0;
}
//=:1
//<:0
//>:2