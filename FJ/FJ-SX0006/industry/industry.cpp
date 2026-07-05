#include<bits/stdc++.h>
using namespace std;
int rd(){
    int n; char c;
    while (!isdigit(c=getchar())) ; n=c-'0';
    while (isdigit(c=getchar())) n=n*10+c-'0';
    return n;
}

int n, m;
vector<int> ed[100005];
bool flag[100005];
void Solve1(){
    n=rd();
    int Rt=-1;
    for (int i=1;i<n;i++){
        int u,v; u=rd(); v=rd();
        if (flag[u]) Rt=u;
        if (flag[v]) Rt=v;
        flag[u]=flag[v]=1;
    }
    m=rd();
    for (int i=1;i<=m;i++){
        int x,y,px,py,K; x=rd(); y=rd(); px=rd(); py=rd(); K=rd();
        if (x==Rt&&y==Rt){ 
            puts("1");
        }else if (x==Rt){
            if (!px&&!py){
                if (K>1) puts("1");
                else puts("0");
            }else if (px&&!py){
                if (K>1) puts("2");
                else puts("1");
            }else if (!px&&py){
                if (K>1) puts("2");
                else puts("1");
            }else{
                if (K>1) puts("4");
                else puts("2");
            }
        }else if (y==Rt){
            if (!px&&!py){
                if (K>1) puts("1");
                else puts("0");
            }else if (px&&!py){
                if (K>1) puts("2");
                else puts("1");
            }else if (!px&&py){
                if (K>1) puts("2");
                else puts("1");
            }else{
                if (K>1) puts("4");
                else puts("2");
            }
        }else{
            if (!px&&!py){
                if (K>2) puts("1");
                else puts("0");
            }else if (px&&!py){
                if (K>2) puts("3");
                else if (K>1) puts("2");
                else puts("1");
            }else if (!px&&py){
                if (K>2) puts("3");
                else if (K>1) puts("2");
                else puts("1");
            }else{
                if (K>2) puts("9");
                else if (K>1) puts("7");
                else puts("3");
            }
        }
    }
    return ;
}
struct Qry{
    int y,r,id;
};
vector<Qry> qry[100005];

const int B=10;
struct Node{
    int w[B], sz;
    friend bool operator<(const Node &a,const Node &b){
        for (int i=0;i<B;i++){
            if (a.w[i]>b.w[i]) return 1;
            if (a.w[i]<b.w[i]) return 0;
        }
        return a.sz>b.sz;
    }
    friend bool operator==(const Node &a,const Node &b){
        for (int i=0;i<B;i++)
            if (a.w[i]!=b.w[i]) return 0;
        return a.sz==b.sz;
    }
    inline void upd(const int &x){
        int t=x;
        for (int i=0;i<B;i++)
            if (t>w[i]) swap(t,w[i]);
        return ;
    }
    void Upd(const Node &b){
        for (int i=0;i<B;i++) upd(b.w[i]);
        sz+=b.sz;
    }
    inline void pr(){
        printf("%d %d %d %d %d>\n",w[0],w[1],w[2],w[3],sz);
        return ;
    }
}z[100005], t[100005]; int T1;

priority_queue<pair<Node,int> > pq;

int fa[100005], cnt[100005];
int w[100005];


int tag[100005];
void dfs(int u,int fat){
    z[u]=(Node){0,0,0,0,0};
    fa[u]=fat; cnt[fat]++;
    int c=0;
    for (auto v:ed[u]){
        if (v==fat) continue;
        dfs(v,u); c++;
    }
    if (!c) pq.push({z[u]=(Node){0,0,0,0,0},u});
    return ;
}

int ans[100005];
void Solve2(){
    n=rd();
    int Rt=-1;
    for (int i=1;i<n;i++){
        int u,v; u=rd(); v=rd();
        ed[u].push_back(v);
        ed[v].push_back(u);
    }
    m=rd();
    for (int i=1;i<=m;i++){
        int x,y,px,py,K; x=rd(); y=rd(); px=rd(); py=rd(); K=rd();
        qry[x].push_back((Qry){y,K,i});
    }
    for (int i=1;i<=n;i++){
        dfs(i,0);

        int lst=0; T1=0; t[0].w[0]=-1;
        while (!pq.empty()){
            auto tt=pq.top(); pq.pop();
            auto Nd=tt.first; auto u=tt.second;
            if (Nd==t[T1]) w[u]=lst; 
            else w[u]=lst=T1+1; t[++T1]=Nd;
            z[fa[u]].Upd(Nd); z[fa[u]].upd(w[u]); z[fa[u]].sz++;
            if (!--cnt[fa[u]]&&fa[u]) pq.push({z[fa[u]],fa[u]});
        }
        for (auto Nd:qry[i]){
            int y=Nd.y, r=Nd.r;
            if (z[y]==t[n-r+1]||z[y]<t[n-r+1]) ans[Nd.id]=1;
            else ans[Nd.id]=0;
        }

        // for (int j=1;j<=n;j++) printf("%d ",fa[j]); puts("");
        // for (int j=1;j<=n;j++){
        //     printf("<%d %d %d>\n",i,j,tag[j]);
        //     z[j].pr();
        // }
        // puts(">>>>><<<<<");
        // for (int j=1;j<=n;j++) t[j]=z[j];
        // sort(t+1,t+n+1);
        // for (int j=1;j<=n;j++){
        //     printf("<%d %d>\n",i,j);
        //     t[j].pr();
        // }
        // puts("------------------------------");
    }
    for (int i=1;i<=m;i++) printf("%d\n",ans[i]);
    return ;
}

int dep[100005];
void dfs2(int u,int fat,int dept){
    z[u]=(Node){0,0,0,0,0}; dep[u]=dept;
    fa[u]=fat; cnt[fat]++;
    int c=0;
    for (auto v:ed[u]){
        if (v==fat) continue;
        dfs2(v,u,dep[u]+1); c++;
    }
    if (!c) pq.push({z[u]=(Node){0,0,0,0,0},u});
    return ;
}

void Solve3(){
    n=rd();
    int Rt=-1;
    for (int i=1;i<n;i++){
        int u,v; u=rd(); v=rd();
        ed[u].push_back(v);
        ed[v].push_back(u);
    }
    dfs2(1,0,0);
    m=rd();
    for (int i=1;i<=m;i++){
        int x,y,px,py,K; x=rd(); y=rd(); px=rd(); py=rd(); K=rd();
        if (!px&&!py){
            printf("%d\n",x==y);
            continue;
        }
        if (!px||!py){puts("1"); continue;}
        int ans=0;
        while (x!=y){
            if (dep[x]<dep[y]) swap(x,y);
            x=fa[x]; ans++;
            // printf("%d(%d) %d(%d)>\n",x,dep[x],y,dep[y]);
        }printf("%d\n",ans+1);
    }
    return ;
}

void Solve(int c){
    if (c==1) Solve1();
    if (c>2) Solve2();
    if (c==2) Solve3();
    return ;
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,t; c=rd(); t=1;
    while (t--) Solve(c);
    return 0;
}