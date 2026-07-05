#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=100005,K=100,N2=2005,m1=1145141923,m2=998244853,b1=137,b2=57;
int cid,n,q,deg[N];
vector<int>v[N];

int dep[N],siz[N],son[N],top[N],par[N],dfn[N],tot0;
void dfs0(int x,int fa){
    dep[x]=dep[fa]+1,par[x]=fa,siz[x]=1;
    for(int to:v[x]) if(to!=fa){
        dfs0(to,x);
        siz[x]+=siz[to];
        if(siz[to]>siz[son[x]]) son[x]=to;}}
void dfs1(int x,int topf){
    top[x]=topf;
    if(son[x]) dfs1(son[x],topf);
    for(int to:v[x]) if(!top[to]) dfs1(to,to);}
int LCA(int x,int y){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        x=par[top[x]];}
    if(dep[x]>dep[y]) swap(x,y);
    return x;}
int diss(int x,int y){return dep[x]+dep[y]-dep[LCA(x,y)]*2+1;}

int F[N2][N2],rk[N*2],rt,tot2;
int val[N*2][K],cnt[N*2],maxx[N*2],gmax[N*2]; ll _val[N*2][K],__val[N*2][K];
int pos[N2][N2],len2[N*2],id[N*2];
void dfs2(int x,int fa){
    maxx[x]=1; par[x]=fa; siz[x]=1; dfn[x]=++tot0;
    for(int to:v[x]) if(to!=fa){
        dfs2(to,x);
        siz[x]+=siz[to];
        maxx[x]=max(maxx[x],maxx[to]+1);}}
void dfs3(int x,int fa){
    int max1=0,max2=0;
    for(int to:v[x]) if(to!=fa){
        if(maxx[to]+1>max1) max2=max1,max1=maxx[to]+1;
        else max2=max(max2,maxx[to]+1);}
    for(int to:v[x]) if(to!=fa){
        if(maxx[to]+1==max1) gmax[to]=max(max2,gmax[x]+1);
        else gmax[to]=max(max1,gmax[x]+1);
        dfs3(to,x);}}
inline bool subtree(int x,int y){return (dfn[x]<=dfn[y])&&(dfn[y]<=dfn[x]+siz[x]-1);}

inline bool cmp1(int x,int y){return x>y;}
inline bool cmp2(int x,int y){      //  x array < y array check
    int L=min(cnt[x],cnt[y]);
    if((_val[x][L]==_val[y][L])&&(__val[x][L]==__val[y][L])) return cnt[x]<cnt[y];
    int l=1,r=L,mid;
    while(l<r){
        mid=l+r>>1;
        if((_val[x][mid]==_val[y][mid])&&(__val[x][mid]==__val[y][mid])) l=mid+1; else r=mid;}
    return val[x][r]<val[y][r];}
inline bool cmp3(int x,int y){return rk[x]>rk[y];}

inline int _F(int x,int y){
    if(x==y) return 1;
    if((x==rt)||(y==rt)) return 2;
    return 3;}

struct ques{int to,r,id;}; vector<ques>b[N]; int qwq[N];
vector<int> _pos[N];
struct BIT{
    int c[N*4];
    void cl(){
        for(int i=0;i<=tot2;i++) c[i]=0;}
    void add(int x,int d){
        for(;x<=tot2;x+=(x&(-x))) c[x]+=d;}
    int ask(int x){
        int res=0;
        for(;x;x-=(x&(-x))) res+=c[x];
        return res;}
}A;
int tag[N];
void dfs5(int x,int fa){
    for(ques e:b[x])
        if(e.to==x) qwq[e.id]=1;
        else{
            int val;
            if(subtree(e.to,x)) val=rk[tag[e.to]+n]; else val=rk[e.to];
            val=A.ask(tot2)-A.ask(val)+1;
            if(val<=e.r) qwq[e.id]=1;}
    for(int to:v[x]) if(to!=fa){
        tag[x]=to;
        A.add(rk[to],-1);
        A.add(rk[to+n],1);
        dfs5(to,x);
        A.add(rk[to],1);
        A.add(rk[to+n],-1);}
}

int main(){
    // printf("%d\n",sizeof(F)+sizeof(pos)+sizeof(_val)+sizeof(val)+sizeof(__val));

    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    // freopen("industry13.in","r",stdin);
    // freopen("industry13.out","w",stdout);

    //      test  1 4 8 9 10 11 12 13

    scanf("%d%d",&cid,&n);
    for(int i=1,x,y;i<n;i++){
        scanf("%d%d",&x,&y);
        v[x].push_back(y),v[y].push_back(x);
        deg[x]++,deg[y]++;}
    scanf("%d",&q);
    
    if(cid==1){     //  sample 8
        for(int i=1;i<=n;i++) if(deg[i]>=n-1){rt=i; break;}

        int s,t,o1,o2,r,ans,id[5],len;
        while(q--){
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r); ans=0;
            if(s==t) ans=1;
            else{
                if((s!=rt)&&(t!=rt)) id[1]=s,id[2]=rt,id[3]=t,len=3; else id[1]=s,id[2]=t,len=2;
                for(int i=1;i<=(o1?len:1);i++)
                    for(int j=(o2?1:len);j<=len;j++)
                        if(_F(id[i],id[j])<=r) ans++;
            }
            printf("%d\n",ans);}
        return 0;}

    if(cid==2){     //  sample 9
        dfs0(1,0); dfs1(1,1);

        int s,t,o1,o2,r,ans;
        while(q--){
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            if(o1&&o2) ans=diss(s,t);
            else if(o1||o2) ans=1;
            else if(s==t) ans=1;
            else ans=0;
            printf("%d\n",ans);
        }
        return 0;}
    
    // if((n<=2000)){              //     n<=2000      sample 1 4 12
    //     for(rt=1;rt<=n;rt++){
    //         tot2=0; dfs2(rt,0);
    //         for(int i=1;i<=n;i++) pos[maxx[i]][++len2[maxx[i]]]=i;
    //         for(int d=1;d<=n;d++){
    //             tot2++;
    //             for(int i=1,u;i<=len2[d];i++){
    //                 u=pos[d][i]; cnt[u]=0; id[i]=u;
    //                 for(int to:v[u]) if(to!=par[u]) val[u][++cnt[u]]=rk[to];
    //                 sort(val[u]+1,val[u]+cnt[u]+1,cmp1);
    //                 for(int j=1;j<=cnt[u];j++) _val[u][j]=(_val[u][j-1]*b1+val[u][j])%m1;
    //                 for(int j=1;j<=cnt[u];j++) __val[u][j]=(__val[u][j-1]*b2+val[u][j])%m2;
    //             }
    //             sort(id+1,id+len2[d]+1,cmp2);
    //             for(int i=1,u;i<=len2[d];i++){
    //                 if((i!=1)&&cmp2(id[i-1],id[i])) tot2++;
    //                 rk[id[i]]=tot2;}
    //         }
    //         for(int i=1;i<=n;i++) len2[i]=0;
    //         for(int i=1;i<=n;i++) id[i]=i;
    //         sort(id+1,id+n+1,cmp3);
    //         for(int i=1,to=0;i<=n;i++){
    //             while((to<n)&&(rk[id[to+1]]>rk[id[i]])) to++;
    //             F[rt][id[i]]=to+1;}
    //     }
    //     // for(int i=1;i<=n;i++){
    //     //     for(int j=1;j<=n;j++)
    //     //         printf("%d ",F[i][j]);
    //     //     printf("\n");
    //     // }

    //     int s,t,o1,o2,r,ans;
    //     while(q--){
    //         scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
    //         if(F[s][t]<=r) ans=1; else ans=0;
    //         printf("%d\n",ans);
    //     }
    //     return 0;}
    
    if((n<=100000)){        //  random deg  O(deg^2)        sample 10 1 4 12 13 11
        for(int i=1,s,t,o1,o2,r;i<=q;i++){
            scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
            b[s].push_back(ques{t,r,i});}
        dfs2(1,0);
        dfs3(1,0);
        for(int i=1;i<=n;i++) _pos[maxx[i]].push_back(i);
        for(int i=2;i<=n;i++) _pos[gmax[i]].push_back(n+i);
        
        tot2=0;
        for(int d=1,len2,u;d<=n;d++){
            tot2++; len2=0;
            for(int e:_pos[d]){
                if(e<=n){
                    cnt[e]=0; id[++len2]=e; u=e;
                    for(int to:v[u]) if(to!=par[u]) val[e][++cnt[e]]=rk[to];
                }
                else{
                    cnt[e]=0; id[++len2]=e; u=e-n;
                    for(int to:v[par[u]]) if(to!=u){
                        if(to==par[par[u]]) val[e][++cnt[e]]=rk[par[u]+n];
                        else val[e][++cnt[e]]=rk[to];}
                }
                sort(val[e]+1,val[e]+cnt[e]+1,cmp1);
                for(int j=1;j<=cnt[e];j++) _val[e][j]=(_val[e][j-1]*b1+val[e][j])%m1;
                for(int j=1;j<=cnt[e];j++) __val[e][j]=(__val[e][j-1]*b2+val[e][j])%m2;
            }
            sort(id+1,id+len2+1,cmp2);
            for(int i=1,u;i<=len2;i++){
                if((i!=1)&&cmp2(id[i-1],id[i])) tot2++;
                rk[id[i]]=tot2;}
        }

        A.cl(); for(int i=2;i<=n;i++) A.add(rk[i],1); A.add(tot2,1);

        dfs5(1,0);

        for(int i=1;i<=q;i++) printf("%d\n",qwq[i]);
        return 0;}

    return 0;}


/*

g++ industry.cpp -o industry.exe -std=c++14 -O2
./industry.exe
diff industry1.out industry1.ans -w
diff industry4.out industry4.ans -w
diff industry8.out industry8.ans -w
diff industry9.out industry9.ans -w
diff industry10.out industry10.ans -w
diff industry11.out industry11.ans -w
diff industry12.out industry12.ans -w
diff industry13.out industry13.ans -w

*/



