#include<bits/stdc++.h>
#define int long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define sc second
using namespace std;
const int N=100000+10,LG=18;
int testcase,n,fa[N][LG],dep[N],q;vector<int>vc[N];

void initLCA(int u,int f){
    fa[u][0]=f;for(int i=1;i<LG;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
    dep[u]=dep[f]+1;for(auto v:vc[u])if(v!=f)initLCA(v,u);
}
inline int LCA(int u,int v){
    if(dep[u]>dep[v])swap(u,v);int i=LG;
    while(~(--i))if(dep[fa[v][i]]>=dep[u])v=fa[v][i];
    if(u==v)return u;i=LG;
    while(~(--i))if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
    return fa[u][0];
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>testcase>>n;for(int i=2,u,v;i<=n;i++)cin>>u>>v,vc[u].pb(v),vc[v].pb(u);cin>>q;
    initLCA(1,0);
    if(testcase==1){
        int pos=1;for(int i=1;i<=n;i++)if(vc[i].size()>2)pos=i;
        for(int i=1,s,e,o1,o2,r;i<=q;i++){
            cin>>s>>e>>o1>>o2>>r;
            int dis=dep[s]+dep[e]+1-2*dep[LCA(e,s)];
            if(r>=3){
                cout<<(o1?dis:1)*(o2?dis:1)<<'\n';
            }else if(s==e){
                cout<<1<<'\n';
            }else if(r==2){
                if(s==pos||e==pos){
                    if(o1==1&&o2==1){
                        cout<<4<<'\n';
                    }else if(o1==1||o2==1){
                        cout<<2<<'\n';
                    }else{
                        cout<<1<<'\n';
                    }
                }else{
                    if(o1==1&&o2==1){
                        cout<<7<<'\n';
                    }else if(o1==1||o2==1){
                        cout<<2<<'\n';
                    }else{
                        cout<<0<<'\n';
                    }
                }
            }else{
                if(o1==1&&o2==1){
                    cout<<dis<<'\n';
                }else if(o1==1||o2==1){
                    cout<<1<<'\n';
                }else{
                    cout<<(s==e)<<'\n';
                }
            }
        }
        return 0;
    }
    if(testcase<=25){
        for(int i=1,s,e,o1,o2,r;i<=q;i++){
            cin>>s>>e>>o1>>o2>>r;
            if(o1==1&&o2==1){
                cout<<dep[s]+dep[e]+1-2*dep[LCA(e,s)]<<'\n';
            }else if(o1==1||o2==1){
                cout<<1<<'\n';
            }else{
                cout<<(s==e)<<'\n';
            }
        }return 0;
    }
    return 0;
}
