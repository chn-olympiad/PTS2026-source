#include <bits/stdc++.h>
using namespace std;
const int maxn=100005;
int read(){
    int ret=0,f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-')f=-f;ch=getchar();}
    while( isdigit(ch)){ret=(ret<<3)+(ret<<1)+(ch&15);ch=getchar();}
    return ret*f;
}
int c,T,n,q;
vector<int> G[maxn];
int f[18][maxn],dep[maxn];
void DFS(int u,int fa){
    f[0][u]=fa;
    dep[u]=dep[fa]+1;
    for(int v:G[u]){
        if(v==fa) continue;
        DFS(v,u);
    }
}
int LCA(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);
    for(int i=17;~i;--i){
        if(dep[f[i][u]]>=dep[v]){
            u=f[i][u];
        }
    }
    if(u==v) return u;
    for(int i=17;~i;--i){
        if(f[i][u]!=f[i][v]){
            u=f[i][u];
            v=f[i][v];
        }
    }
    return f[0][u];
}
namespace Sub3{
    const int maxn=2005;    
    int f[maxn][maxn],len[maxn];
    vector<int> son[maxn];
    int cmp(int i,int j){
        if(f[i][j]!=2) return f[i][j];
        for(int t=1;t<=min(len[i],len[j]);++t){
            int v=cmp(son[i][t-1],son[j][t-1]);
            if(v!=0) return f[i][j]=v;
        }    
        if(len[i]>len[j]) return f[i][j]= 1;
        if(len[i]<len[j]) return f[i][j]=-1;
        return f[i][j]=0;
    }
    bool cmp1(int i,int j){
        return cmp(i,j)==1;
    }
    void DFS(int u,int fa){
        for(int v:G[u]){
            if(v==fa) continue;
            DFS(v,u);
            son[u].emplace_back(v);
            len[u]++;
        }
        sort(son[u].begin(),son[u].end(),cmp1);
    }
    int id[maxn];
    void main(){
        q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            for(int i=1;i<=n;++i){
                for(int j=1;j<=n;++j){
                    f[i][j]=2;
                }
            }
            for(int i=1;i<=n;++i) f[i][i]=0;
            for(int i=1;i<=n;++i){
                son[i].clear();
                len[i]=0;
            }
            DFS(s,0);
            for(int i=1;i<=n;++i) id[i]=i;
            sort(id+1,id+n+1,cmp1);
            int pre=1;
            for(int i=1;i<=n;++i){
                if(cmp(id[pre],id[i])!=0) pre=i;
                if(id[i]==t){
                    printf("%d\n",(pre<=r));
                }
            }
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read(),n=read();
    for(int i=1;i< n;++i){
        int u=read(),v=read();
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    DFS(1,0);
    for(int t=1;t<=17;++t){
        for(int i=1;i<=n;++i){
            f[t][i]=f[t-1][f[t-1][i]];
        }
    }
    if(c==1){
        q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            // cerr<<s<<" "<<t<<endl;
            int len=dep[s]+dep[t]-2*dep[LCA(s,t)]+1;
            // if(q==2) cerr<<s<<' '<<t<<" "<<len<<" "<<ox<<" "<<oy<<endl;
            if(len==1){
                printf("%d\n",1);
            }else if(len==2){
                if(r==1){
                    printf("%d\n",(int)(ox)+(int)(oy));
                }else{
                    printf("%d\n",(ox?2:1)*(oy?2:1));
                }
            }else{
                if(r==1){
                    printf("%d\n",(int)(ox)+(int)(oy)+(int)(ox&oy));
                }else if(r==2){
                    if(ox==0&&oy==0){
                        printf("0\n");
                    }else if(ox==1&&oy==1){
                        printf("7\n");
                    }else{
                        printf("2\n");
                    }
                }else{
                    printf("%d\n",(ox?3:1)*(oy?3:1));
                }
            }
        }
    }else if(c==2){
        q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            int len=dep[s]+dep[t]-2*dep[LCA(s,t)]+1;
            if(ox==0&&oy==0){
                printf("%d\n",s==t);
            }else if(ox==1&&oy==1){
                printf("%d\n",len);
            }else{
                printf("%d\n",1);
            }
        }
    }else{
        Sub3::main();
    }
    for(int i=1;i<=n;++i) G[i].clear();
    return 0;
}