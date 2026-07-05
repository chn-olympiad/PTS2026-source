#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <vector>
using namespace std;

const int N=100005,LOGN=20;

vector<int> g[N];

int fa[N][LOGN],depth[N];
void precalc(int u,int cfa){
    fa[u][0]=cfa;
    depth[u]=depth[cfa]+1;
    for(auto x:g[u]){
        if(x==cfa) continue;
        precalc(x,u);
    }
}
void initlca(int n){
    for(int j=1;j<LOGN;++j){
        for(int i=1;i<=n;++i){
            fa[i][j]=fa[fa[i][j-1]][j-1];
        }
    }
}
int lca(int a,int b){
    if(depth[a]>depth[b]) swap(a,b);
    for(int j=LOGN-1;j>=0;--j){
        if(depth[fa[b][j]]>=depth[a]){
            b=fa[b][j];
        }
    }if(a==b) return a;
    for(int j=LOGN-1;j>=0;--j){
        if(fa[a][j]!=fa[b][j]){
            a=fa[a][j];
            b=fa[b][j];
        }
    }return fa[a][0];
}

vector<int> v[N];
bool eq;
bool bigger(int a,int b){
    for(int i=0;i<min(v[a].size(),v[b].size());++i){
        if(bigger(v[a][i],v[b][i])){
            eq=false;
            return true;
        }else if(!eq){
            eq=false;
            return false;
        }
    }if(v[a].size()==v[b].size()) eq=true;
    return v[a].size()>v[b].size();
}
void dfs(int u,int fa){
    for(auto x:g[u]){
        if(x==fa) continue;
        dfs(x,u);
        for(auto y:v[x]) v[u].push_back(y);
        v[u].push_back(x);
    }sort(v[u].begin(),v[u].end(),bigger);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    //freopen("industry/industry12.in","r",stdin);
    //freopen("industry/industry12.out","w",stdout);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    int c;
    cin>>c;

    int n;
    cin>>n;
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(c==1 && n!=2 && n!=3){
        int rt=1;
        for(int i=1;i<=n;++i) if(g[i].size()>1) rt=i;
        int m;
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            vector<int> v1,v2;
            v1.push_back(s);
            if(s!=t){
                v1.push_back(t);
                if(s!=rt && t!=rt){
                    v1.push_back(rt);
                }
            }

            if(!oy){
                v2.push_back(t);
            }else v2=v1;
            if(!ox){
                v1.clear();v1.push_back(s);
            }

            if(r==1){
                int ans=0;
                for(auto x:v1){
                    for(auto y:v2){
                        if(x==y) ++ans;
                    }
                }cout<<ans<<'\n';
            }else if(r==2){
                int ans=0;
                for(auto x:v1){
                    for(auto y:v2){
                        if(x==rt){
                            ++ans;
                        }else{
                            if(x==y || rt==y) ++ans;
                        }
                    }
                }cout<<ans<<'\n';
            }else{
                cout<<1ll*v1.size()*v2.size()<<'\n';
            }
        }
    }else if(c==2){
        precalc(1,0);
        initlca(n);
        int m;
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(!ox && !oy){
                cout<<(s==t)<<'\n';
            }else if(!ox && oy){
                cout<<"1\n";
            }else if(ox && !oy){
                cout<<"1\n";
            }else{
                cout<<depth[s]+depth[t]-2*depth[lca(s,t)]+1<<'\n';
            }
        }
    }else{
        int m;
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            for(int i=1;i<=n;++i) v[i].clear();
            dfs(s,0);
            vector<int> cv=v[s];
            cv.push_back(s);
            sort(cv.begin(),cv.end(),bigger);
            int lst=1;
            for(int i=1;i<=n;++i){
                if(i>1 && bigger(cv[i-2],cv[i-1])){
                    lst=i;
                }if(cv[i-1]==t){
                    cout<<(lst<=r)<<'\n';
                    break;
                }
            }
            //cout<<"----> "<<s<<" | ";
            //for(auto x:cv) cout<<x<<' ';cout<<'\n';
        }
    }
    return 0;
}
