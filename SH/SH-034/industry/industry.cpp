#include<bits/stdc++.h>
using namespace std;

bool bg;
namespace GSK{
template<typename T>
void read(T &a){
    a=0;char c;int f=1;
    while(!isdigit(c=getchar()))if(c=='-')f=-1;
    do a=a*10+c-'0';
    while(isdigit(c=getchar()));
    a*=f;
}
int C,n,m;
const int MAXN=100010;
vector<int> G[MAXN];
set<int> SG[MAXN];
int fa[MAXN],dep[MAXN],Fa[20][MAXN];
void dfs(int x){
    for(int i=1;i<20;++i)Fa[i][x]=Fa[i-1][Fa[i-1][x]];
    for(int y:G[x])if(y!=fa[x]){
        dep[y]=dep[x]+1;
        fa[y]=x;
        Fa[0][y]=x;
        dfs(y);
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=19;i>=0;--i)if(Fa[i][x]&&dep[Fa[i][x]]>=dep[y])x=Fa[i][x];
    if(x==y)return x;
    for(int i=19;i>=0;--i)if(Fa[i][x]!=Fa[i][y])x=Fa[i][x],y=Fa[i][y];
    return fa[x];
}
int dist(int x,int y){
    return dep[x]+dep[y]-dep[lca(x,y)]*2;
}
vector<int> son[MAXN];
int oans56[2010][2010];
int oans3[MAXN];
int cmp56(int x,int y){
    for(int i=0;i<min(son[x].size(),son[y].size());++i){
        int res=cmp56(son[x][i],son[y][i]);
        if(res!=0)return res;
    }
    return son[x].size()<son[y].size()?-1:son[x].size()>son[y].size();
}
void dfs56(int x){
    for(int y:G[x])if(y!=fa[x]){
        fa[y]=x,dep[y]=dep[x]+1;
        dfs56(y);
        son[x].emplace_back(y);
    }
    sort(son[x].begin(),son[x].end(),[&](int x,int y){return cmp56(x,y)==1;});
}
void main(){
    read(C),read(n);
    for(int i=1,u,v;i<=n-1;++i){
        read(u),read(v);
        G[u].emplace_back(v);
        G[v].emplace_back(u);
        SG[u].emplace(v);
        SG[v].emplace(u);
    }
    read(m);
    fa[1]=0,dep[1]=1;
    dfs(1);
    if(C==1){
        int rt=1;while(G[rt].size()!=n-1)rt++;
        int s,t,ox,oy,r;
        auto ask=[&](int x,int y){
            if(x==rt){
                if(y==rt){
                    return 1;
                }else{
                    return 2;
                }
            }else{
                if(y==rt){
                    return 2;
                }else if(y!=x){
                    return 3;
                }else{
                    return 1;
                }
            }
        };
        while(m--){
            read(s),read(t),read(ox),read(oy),read(r);
            int ans=0;
            if(!ox&&!oy){
                ans+=ask(s,t)<=r;
            }else if(ox&&!oy){
                ans+=ask(s,s)<=r;
                if(s==rt){
                    if(t!=rt){
                        ans+=ask(s,t)<=r;
                    }
                }else{
                    if(t==rt){
                        ans+=ask(s,t)<=r;
                    }else if(s!=t){
                        ans+=ask(s,rt)<=r;
                        ans+=ask(s,t)<=r;
                    }
                }
            }else if(!ox&&oy){
                ans+=ask(t,t)<=r;
                if(s==rt){
                    if(t!=rt){
                        ans+=ask(s,t)<=r;
                    }
                }else{
                    if(t==rt){
                        ans+=ask(s,t)<=r;
                    }else if(s!=t){
                        ans+=ask(rt,t)<=r;
                        ans+=ask(s,t)<=r;
                    }
                }
            }else{
                if(s==rt){
                    if(t!=rt){
                        ans+=ask(s,t)<=r;
                        ans+=ask(t,s)<=r;
                        ans+=ask(s,s)<=r;
                        ans+=ask(t,t)<=r;
                    }else{
                        ans+=ask(s,s)<=r;
                    }
                }else{
                    if(t==rt){
                        ans+=ask(s,t)<=r;
                        ans+=ask(t,s)<=r;
                        ans+=ask(s,s)<=r;
                        ans+=ask(t,t)<=r;
                    }else if(s!=t){
                        ans+=ask(s,s)<=r;
                        ans+=ask(t,t)<=r;
                        ans+=ask(rt,rt)<=r;
                        ans+=ask(s,rt)<=r;
                        ans+=ask(rt,t)<=r;
                        ans+=ask(s,t)<=r;
                        ans+=ask(rt,s)<=r;
                        ans+=ask(t,rt)<=r;
                        ans+=ask(t,s)<=r;
                    }else{
                        ans+=ask(s,s)<=r;
                    }
                }
            }
            printf("%d\n",ans);
        }
        return;
    }
    if(C==2){
        int s,t,ox,oy,r;
        while(m--){
            read(s),read(t),read(ox),read(oy),read(r);
            int ans=0;
            if(!ox&&!oy){
                ans=s==t;
            }else if(ox&&!oy){
                ans=1;
            }else if(!ox&&oy){
                ans=1;
            }else{
                ans=dep[s]+dep[t]-dep[lca(s,t)]*2+1;
            }
            printf("%d\n",ans);
        }
        return;
    }
    if(C==3||C==4){
        int U,V;
        U=1;for(int i=2;i<=n;++i)if(dist(1,i)>dist(1,U))U=i;
        V=1;for(int i=2;i<=n;++i)if(dist(U,i)>dist(U,V))V=i;
        int rt1=1,rt2=-1,mx=max(dist(1,U),dist(1,V));
        for(int i=2;i<=n;++i){
            int tmp=max(dist(i,U),dist(i,V));
            if(tmp<mx){
                mx=tmp;
                rt1=i,rt2=-1;
            }else if(tmp==mx){
                rt2=i;
            }
        }
        if(rt2==-1){
            for(int j=1;j<=n;++j)son[j].clear();
            fa[rt1]=0,dep[rt1]=1;
            dfs56(rt1);
            vector<int> a(n);
            for(int j=0;j<n;++j)a[j]=j+1;
            sort(a.begin(),a.end(),[&](int x,int y){return cmp56(x,y)==1;});
            int res=1;
            for(int j=0;j<n;++j){
                if(j)res+=cmp56(a[j-1],a[j]);
                oans3[a[j]]=res;
            }
        }
        fa[1]=0,dep[1]=1;
        dfs(1);
        // printf("Rt %d %d\n",rt1,rt2);
        int s,t,ox,oy,r;
        int qc=0;
        // cerr<<"? "<<dist(U,V)<<" "<<mx<<endl;
        while(m--){
            read(s),read(t),read(ox),read(oy),read(r);
            int ans=0;
            // if(++qc==4236){
            //     cerr<<"s t "<<s<<" "<<t<<" "<<rt1<<" "<<rt2<<endl;
            // }
            if(s==t)ans=1;
            else if(rt2!=-1){
                if(s==rt1&&t==rt2||s==rt2&&t==rt1)ans=1;
                else if(SG[s].count(t)){
                    int ms=max(dist(s,U),dist(s,V)),mt=max(dist(t,U),dist(t,V));       
                    ans=mt==ms-1;
                }
            }else{
                if(s==rt1)ans=oans3[t]<=r;
                else if(SG[s].count(t)){
                    int ms=max(dist(s,U),dist(s,V)),mt=max(dist(t,U),dist(t,V));       
                    // if(qc==4236){
                    //     cerr<<"s t "<<s<<" "<<t<<" "<<ms<<" "<<mt<<" "<<dist(U,V)<<" "<<mx<<endl;
                    // }
                    ans=mt==ms-1;
                }else ans=0;
            }
            printf("%d\n",ans);
        }
        return;
    }
    if(C>=5&&C<=8){
        for(int i=1;i<=n;++i){
            for(int j=1;j<=n;++j)son[j].clear();
            fa[i]=0,dep[i]=1;
            dfs56(i);
            vector<int> a(n);
            for(int j=0;j<n;++j)a[j]=j+1;
            sort(a.begin(),a.end(),[&](int x,int y){return cmp56(x,y)==1;});
            int res=1;
            for(int j=0;j<n;++j){
                if(j){
                    if(cmp56(a[j-1],a[j])==1)res=j+1;
                }
                oans56[i][a[j]]=res;
            }
        }
        int s,t,ox,oy,r;
        while(m--){
            read(s),read(t),read(ox),read(oy),read(r);
            int ans=oans56[s][t]<=r;
            printf("%d\n",ans);
        }
        return;
    }
}
}
bool ed;
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    GSK::main();
    // cerr<<"Time "<<(double)clock()/CLOCKS_PER_SEC<<endl;
    // cerr<<"Memo "<<(&ed-&bg)/1024.0/1024<<endl;
    return 0;
}