#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define infll 0x3f3f3f3f3f3f3f3f
using namespace std;

namespace IO{
    template<typename Tp> void read(Tp &x){
        x=0;int f=1;char c=getchar();
        while(c<'0'||c>'9') f=(c=='-'?-f:f),c=getchar();
        while(c>='0'&&c<='9') x=x*10+(c^48),c=getchar();
        x*=f;
    }

    template<typename Tp> void printsingle(Tp x){(x<10)?(putchar(x^48)):(printsingle(x/10),putchar((x%10)^48));}
    template<typename Tp> void print(Tp x){if(x<0)x=-x,putchar('-');printsingle(x);}
    template<typename Tp> void println(Tp x){print(x),putchar(0xa);}
}

struct edges{int to,nxt;}e[200010];int head[100010],ecnt=1;
void addedge(int x,int y){e[ecnt]={y,head[x]},head[x]=ecnt++;}

int n,m;
struct queries{
    int x,y,ox,oy,v;
    int id;
}q[100010];

namespace s1{
    bool judge(int x,int y,int center,int v){
        if(x==y) return true;
        if(x==center) return v>=2;
        if(y==center) return v>=2;
        return v>=3;
    }

    void solve_1(){
        vector<int> cnt(n+1);
        for(int x=1;x<=n;x++) for(int i=head[x];i;i=e[i].nxt){
            int y=e[i].to;
            cnt[y]++,cnt[x]++;
        }

        int center=1;
        for(int i=1;i<=n;i++) if(cnt[i]!=2) center=i;

        for(int i=1;i<=m;i++){
            if(q[i].x==q[i].y) cout<<"1\n";
            else{
                vector<int> p1,p2,pt;
                p1.push_back(q[i].x);
                p2.push_back(q[i].y);
                pt.push_back(q[i].x),pt.push_back(q[i].y);
                if(q[i].x!=center&&q[i].y!=center) pt.push_back(center);

                int ans=0;
                if(!q[i].ox&&!q[i].oy) for(int x:p1) for(int y:p2) ans+=judge(x,y,center,q[i].v);
                if(!q[i].ox&&q[i].oy) for(int x:p1) for(int y:pt) ans+=judge(x,y,center,q[i].v);
                if(q[i].ox&&!q[i].oy) for(int x:pt) for(int y:p2) ans+=judge(x,y,center,q[i].v);
                if(q[i].ox&&q[i].oy) for(int x:pt) for(int y:pt) ans+=judge(x,y,center,q[i].v);

                cout<<ans<<"\n";
            }
        }
    }
}

namespace s2{
    int siz[100010],dep[100010],son[100010],fa[100010];
    void dfs1(int x,int p=0){
        fa[x]=p,siz[x]=1,dep[x]=dep[p]+1,son[x]=0;
        for(int i=head[x];i;i=e[i].nxt){
            int y=e[i].to;if(y==p) continue;
            dfs1(y,x);
            siz[x]+=siz[y];
            if(siz[y]>siz[son[x]]) son[x]=y;
        }
    }

    int top[100010];
    void dfs2(int x,int p){
        top[x]=p;
        if(son[x]) dfs2(son[x],p);
        for(int i=head[x];i;i=e[i].nxt){
            int y=e[i].to;if(y==fa[x]||y==son[x]) continue;
            dfs2(y,y);
        }
    }

    int getlca(int x,int y){
        while(top[x]!=top[y]){
            if(dep[top[x]]<dep[top[y]]) swap(x,y);
            x=fa[top[x]];
        }
        if(dep[x]>dep[y]) swap(x,y);
        return x;
    }

    void solve_2(){
        dfs1(1);
        dfs2(1,1);
        for(int i=1;i<=m;i++){
            if(!q[i].ox&&!q[i].oy) cout<<(q[i].x==q[i].y)<<"\n";
            else if(q[i].ox||q[i].oy) cout<<"1\n";
            else{
                int lca=getlca(q[i].x,q[i].y);
                cout<<dep[q[i].x]+dep[q[i].y]-dep[lca]-dep[fa[lca]]<<"\n";
            }
        }
    }
}

namespace s3{
    int height[100010];
    vector<int> subt[100010];

    void dfs(int x,int p=0){
        height[x]=1;
        for(int i=head[x];i;i=e[i].nxt){
            int y=e[i].to;if(y==p) continue;
            dfs(y,x);
            height[x]=max(height[x],height[y]+1);
            subt[x].push_back(y);
        }
    }

    vector<int> hgt[100010];
    vector<queries> qrs[100010];
    int id[100010];

    int bkt[100010];

    void solve_3(){
        for(int i=1;i<=m;i++){
            if(q[i].ox||q[i].oy) cout<<"1\n";
            else cout<<"0\n";
        }
        // for(int i=1;i<=m;i++) qrs[q[i].x].push_back(q[i]);
        // for(int root=1;root<=n;root++){
        //     dfs(root);
        //     for(int i=1;i<=n;i++) hgt[height[i]].push_back(i);

        //     for(int i=1;i<=n;i++) id[i]=height[i];

        //     int wcnt=0;
        //     for(int h=1;h<=n;h++){
        //         int subtsiz=0;
        //         for(int x:hgt[h]) sort(subt[x].begin(),subt[x].end(),[&](int x,int y){return id[x]>id[y];}),subtsiz=max(subtsiz,(int)subt[x].size());
                
        //         if(h==1) continue;

        //         int cnt=wcnt;
        //         for(int i=0;i<n;i++){
        //             for(int x:hgt[h]) bkt[id[subt[x][i]]]++;
        //             for(int p=1;p<=wcnt;p++) bkt[i]+=bkt[i-1];

        //         }
        //     }
        // }
    }
}


int main(){
    #ifdef TakanashiHoshino
    // freopen("../day2/industry/industry1.in","r",stdin);
    // freopen("../day2/industry/industry.out","w",stdout);
    #else
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    #endif
    cin.tie(0)->sync_with_stdio(false);

    int testid;cin>>testid;
    cin>>n;
    for(int i=1;i<n;i++){
        int x,y;cin>>x>>y;
        addedge(x,y),addedge(y,x);
    }
    cin>>m;
    for(int i=1;i<=m;i++) cin>>q[i].x>>q[i].y>>q[i].ox>>q[i].oy>>q[i].v,q[i].id=i;

    if(testid==1) s1::solve_1();
    else if(testid==2) s2::solve_2();
    else s3::solve_3();

    ecnt=1;
    for(int i=1;i<=n;i++) head[i]=0;

    #ifdef TakanashiHoshino
    cerr<<"\nUsed time: "<<clock()*1.0/CLOCKS_PER_SEC<<"s.\n";
    #endif
    return 0;
}

/*

g++ industry.cpp -o industry -Wall -Wextra -Wshadow -fsanitize=address,undefined -O2 -std=c++14 -DTakanashiHoshino -ulimit,-s=1048576
./industry

Password: TeamA$2026SX_Day2*AC~

By AeeE5x
    -Forever.-

“真是无常啊” / 在被那月亮发现之前…

*/