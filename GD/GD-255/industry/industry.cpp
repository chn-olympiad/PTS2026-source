#include<bits/stdc++.h>
#define PII pair<int,int>
using namespace std;
int tp,n,q;
namespace sub1{
    const int N=100005;
    int deg[N];
    int mid;
    int ask(int u,int v){
        if(u==mid) return v==mid?1:2;
        if(v==u) return 1;
        if(v==mid) return 2;
        return 3;
    }
    void Main(){
        cin>>n;
        for(int i=1,x,y;i<n;i++){
            scanf("%d%d",&x,&y);
            deg[x]++;
            deg[y]++;
        }
        mid=1;
        for(int i=2;i<=n;i++)
            if(deg[i]==n-1) mid=i;
        cin>>q;
        for(int i=1,s,t,ox,oy,r;i<=q;i++){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            vector<int>nx,ny;
            if(ox==0) nx.push_back(s);
            else{
                if(s==t) nx.push_back(s);
                else{
                    nx.push_back(mid);
                    if(s!=mid) nx.push_back(s);
                    if(t!=mid) nx.push_back(t);
                }
            }
            if(oy==0) ny.push_back(t);
            else{
                if(s==t) ny.push_back(t);
                else{
                    ny.push_back(mid);
                    if(s!=mid) ny.push_back(s);
                    if(t!=mid) ny.push_back(t);
                }
            }
            int res=0;
            for(int x:nx)
                for(int y:ny)
                    res+=ask(x,y)<=r;
            printf("%d\n",res);
        }
    }
}
namespace sub2{
    const int N=100005;
    vector<int>e[N];
    int dep[N],st[N][20];
    void dfs(int u,int pre){
        dep[u]=dep[pre]+1;
        for(int i=1;i<20;i++)
            st[u][i]=st[st[u][i-1]][i-1];
        for(int v:e[u]){
            if(v==pre) continue;
            st[v][0]=u;
            dfs(v,u);
        }
    }
    int lca(int u,int v){
        if(dep[u]<dep[v]) swap(u,v);
        for(int i=19;i>=0;i--)
            if(dep[st[u][i]]>=dep[v]) u=st[u][i];
        if(u==v) return u;
        for(int i=19;i>=0;i--)
            if(st[u][i]!=st[v][i]) u=st[u][i],v=st[v][i];
        return st[u][0];
    }
    void Main(){
        cin>>n;
        for(int i=1,x,y;i<n;i++){
            scanf("%d%d",&x,&y);
            e[x].push_back(y);
            e[y].push_back(x);
        }
        dfs(1,0);
        cin>>q;
        for(int i=1,s,t,ox,oy,r;i<=q;i++){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox==0&&oy==0) printf("%d\n",s==t);
            else if(ox==1&&oy==1){
                int w=lca(s,t);
                printf("%d\n",dep[s]+dep[t]-2*dep[w]+1);
            }
            else printf("1\n");
        }
    }
}
namespace sub5_8{
    const int N=2005,mod=998244389,base=1337;
    vector<int>e[N];
    int rnk[N][N];
    int cur[N];
    int pw[N];
    int deg[N],fa[N];
    struct node{
        vector<int>mp,h;
        void build(int u){
            int pre=fa[u];
            mp.clear();
            for(int v:e[u]){
                if(v==pre) continue;
                mp.push_back(cur[v]);
            }
            if(mp.empty()) return;
            sort(mp.begin(),mp.end());
            reverse(mp.begin(),mp.end());
            int len=mp.size();
            h.resize(len);
            for(int i=0;i<len;i++)
                h[i]=((i?1ll*h[i-1]*base:0)+mp[i])%mod;
        }
        friend bool operator ==(const node& x,const node& y){
            if(x.mp.size()!=y.mp.size()) return 0;
            return x.h.back()==y.h.back();
        }
        friend bool operator <(const node& x,const node& y){
            if(y.mp.empty()) return 0;
            if(x.mp.empty()) return 1;
            if(x.mp[0]!=y.mp[0]) return x.mp[0]<y.mp[0];
            int len=min(x.mp.size(),y.mp.size());
            int l=0,r=len-1,mid,ans=len;
            while(l<=r){
                mid=(l+r)>>1;
                if(x.h[mid]!=y.h[mid]) ans=mid,r=mid-1;
                else l=mid+1;
            }
            if(ans==len) return x.mp.size()<y.mp.size();
            return x.mp[ans]<y.mp[ans];
        }
    }tr[N];
    void dfs(int u,int pre){
        fa[u]=pre;
        deg[u]=0;
        for(int v:e[u]){
            if(v==pre) continue;
            dfs(v,u);
            deg[u]++;
        }
    }
    struct node2{
        int x;
    };
    bool operator <(node2 x,node2 y){
        return tr[y.x]<tr[x.x];
    }
    priority_queue<node2>que;
    int tot[N];
    bool vis[N];
    void solve(int d){
        dfs(d,0);
        int lst=0;
        for(int i=1;i<=n;i++)
            vis[i]=(deg[i]==0);
        for(int i=1;i<=n;i++)
            if(vis[i]){
                tr[i].build(i);
                cur[i]=1;
                lst=i;
                if(i!=d) deg[fa[i]]--;
            }
        for(int i=1;i<=n;i++)
            if(!vis[i]&&deg[i]==0){
                tr[i].build(i);
                que.push({i});
            }
        while(!que.empty()){
            int u=que.top().x;
            que.pop();
            if(tr[u]==tr[lst]) cur[u]=cur[lst];
            else cur[u]=cur[lst]+1;
            lst=u;
            if(u!=d){
                deg[fa[u]]--;
                if(deg[fa[u]]==0){
                    tr[fa[u]].build(fa[u]);
                    que.push({fa[u]});
                }
            }
        }
        int mx=cur[d];
        for(int i=1;i<=mx+1;i++) tot[i]=0;
        for(int i=1;i<=n;i++) tot[cur[i]]++;
        for(int i=mx-1;i>=1;i--) tot[i]+=tot[i+1];
        for(int i=1;i<=n;i++)
            rnk[d][i]=tot[cur[i]+1]+1;
    }
    void Main(){
        cin>>n;
        pw[0]=1;
        for(int i=1;i<=n;i++)
            pw[i]=1ll*pw[i-1]*base%mod;
        for(int i=1,x,y;i<n;i++){
            scanf("%d%d",&x,&y);
            e[x].push_back(y);
            e[y].push_back(x);
        }
        for(int i=1;i<=n;i++) solve(i);
        cin>>q;
        for(int i=1,s,t,ox,oy,r;i<=q;i++){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            printf("%d\n",rnk[s][t]<=r);
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>tp;
    if(tp==1){
        sub1::Main();
        return 0;
    }
    if(tp==2){
        sub2::Main();
        return 0;
    }
    sub5_8::Main();
    return 0;
}