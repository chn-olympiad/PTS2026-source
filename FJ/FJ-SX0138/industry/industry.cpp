#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int deg[N],dep[N],mx1[N],mx2[N],ndep[N],ms[N],vvis[N],ffa[N],R=0;
int lef[N],f[N][19],num=0;
vector<int> vec[N];
int wwork(int x,int y){
    if(x==y)return 1;
    if(x==R || y==R)return 2;
    return 3;
}
void dfs1(int x,int fa){
    ffa[x]=fa;
    mx1[x]=1;
    mx2[x]=0;
    ms[x]=-1;
    dep[x]=dep[fa]+1;
    for(int y:vec[x]){
        if(y==fa)continue;
        dfs1(y,x);
        int tmp=mx1[y]+1;
        if(tmp>mx1[x]){
            mx2[x]=mx1[x];
            mx1[x]=tmp;
            ms[x]=y;
        }else if(tmp>mx2[x])mx2[x]=tmp;
    }
}
void dfs2(int x,int fa){
    if(x!=1){
        int fad;
        if(ms[fa]==ffa[fa])fad=ndep[fa]+1;
        else{
            if(ms[fa]==x)fad=mx2[fa]+1;
            else fad=mx1[fa]+1;
        }
        if(fad>=mx1[x]){
            ndep[x]=fad;
            ms[x]=fa;
        }else ndep[x]=mx1[x];
    }else ndep[1]=mx1[1];
    for(int y:vec[x]){
        if(y==fa)continue;
        dfs2(y,x);
    }
}
void dfs3(int x,int fa){
    f[x][0]=fa;
    for(int i=1;i<19;i++)f[x][i]=f[f[x][i-1]][i-1];
    dep[x]=dep[fa]+1;
    for(int y:vec[x]){
        if(y==fa)continue;
        dfs3(y,x);
    }
}
int lca(int x,int y){
    if(dep[x]>dep[y])swap(x,y);
    for(int i=18;i>=0;i--){
        if(dep[f[y][i]]>=dep[x])y=f[y][i];
    }
    if(x==y)return x;
    for(int i=18;i>=0;i--){
        if(f[x][i]!=f[y][i]){
            x=f[x][i];
            y=f[y][i];
        }
    }
    return f[x][0];
}
void work1(){
    int n;
    scanf("%d",&n);
    for(int i=1,x,y;i<n;i++){
        scanf("%d%d",&x,&y);
        deg[x]++;
        deg[y]++;
    }
    for(int i=1;i<=n;i++){
        if(deg[i]>1){
            R=i;
            break;
        }
    }
    int q;
    scanf("%d",&q);
    while(q--){
        int x,y,ox,oy,r;
        scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
        vector<int> vecx,vecy;
        vecx.clear();
        vecy.clear();
        if(ox){
            if(x!=R && y!=R){
                vecx.push_back(x);
                if(x!=y){
                    vecx.push_back(R);
                    vecx.push_back(y);
                }
            }else if(x==R && y!=R){
                vecx.push_back(R);
                vecx.push_back(y);
            }else if(x!=R && y==R){
                vecx.push_back(x);
                vecx.push_back(R);
            }else vecx.push_back(R);
        }else vecx.push_back(x);
        if(oy){
            if(x!=R && y!=R){
                vecy.push_back(x);
                if(x!=y){
                    vecy.push_back(R);
                    vecy.push_back(y);
                }
            }else if(x==R && y!=R){
                vecy.push_back(R);
                vecy.push_back(y);
            }else if(x!=R && y==R){
                vecy.push_back(x);
                vecy.push_back(R);
            }else vecy.push_back(R);
        }else vecy.push_back(y);
        int ans=0;
        for(int x:vecx){
            for(int y:vecy)ans+=(wwork(x,y)<=r);
        }
        printf("%d\n",ans);
    }
}
void work2(){
    int n;
    scanf("%d",&n);
    for(int i=1,x,y;i<n;i++){
        scanf("%d%d",&x,&y);
        vec[x].push_back(y);
        vec[y].push_back(x);
    }
    dfs3(1,0);
    int q;
    scanf("%d",&q);
    while(q--){
        int x,y,ox,oy,r;
        scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
        int L=lca(x,y);
        if(!ox && !oy){
            if(x==y)puts("1");
            else puts("0");
        }else if((ox^oy)==1)puts("1");
        else printf("%d\n",dep[x]+dep[y]-dep[L]*2+1);
    }
}
void work3(){
    int n;
    scanf("%d",&n);
    for(int i=1,x,y;i<n;i++){
        scanf("%d%d",&x,&y);
        vec[x].push_back(y);
        vec[y].push_back(x);
    }
    dfs1(1,0);
    dfs2(1,0);
    int q;
    scanf("%d",&q);
    while(q--){
        int x,y,ox,oy,r;
        scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
        if(x==y || ms[x]==y)puts("1");
        else puts("0");
    }
}
int val[N][50],rk[2010][2010];
void dfs(int x,int fa){
    dep[x]=1;
    for(int y:vec[x]){
        if(y==fa)continue;
        dfs(y,x);
        dep[x]=max(dep[x],dep[y]+1);
    }
    for(int i=1;i<=dep[x];i++)val[x][i]=0;
    if(dep[x]==1){
        lef[x]=1;
        return ;
    }
    for(int y:vec[x]){
        if(y==fa)continue;
        if(lef[y])val[x][1]++;
        else{
            for(int i=1;i<=dep[y];i++){
                val[x][i]+=val[y][i];
                val[x][i+1]+=val[y][i];
            }
        }
    }
}
bool cmp1(int aa,int bb){
    if(dep[aa]!=dep[bb])return dep[aa]>dep[bb];
    for(int i=dep[aa];i>=1;i--){
        if(val[aa][i]!=val[bb][i])return val[aa][i]>val[bb][i];
    }
    return 1;
}
bool equ(int aa,int bb){
    if(dep[aa]!=dep[bb])return 0;
    for(int i=dep[aa];i>=1;i--){
        if(val[aa][i]!=val[bb][i])return 0;
    }
    return 1;
}
int aa[N];
void work4(){
    int n;
    scanf("%d",&n);
    for(int i=1,x,y;i<n;i++){
        scanf("%d%d",&x,&y);
        vec[x].push_back(y);
        vec[y].push_back(x);
    }
    for(int i=1;i<=n;i++){
        dfs(i,0);
        for(int j=1;j<=n;j++)aa[j]=j;
        sort(aa+1,aa+n+1,cmp1);
        for(int j=1;j<=n;j++){
            if(j==1 || !equ(aa[j],aa[j-1]))rk[i][aa[j]]=j;
            else rk[i][aa[j]]=rk[i][aa[j-1]];
        }
    }
    return ;
    int q;
    scanf("%d",&q);
    while(q--){
        int x,y,ox,oy,r;
        scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
        printf("%d\n",(rk[x][y]<=r));
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int C;
    scanf("%d",&C);
    if(C==1)work1();
    else if(C==2)work2();
    else if(C<=4)work3();
    else if(C<=8)work4();
    return 0;
}