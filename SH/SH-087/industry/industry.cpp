#include<bits/stdc++.h>
using namespace std;
#define int long long
const int Maxn=1e5+10;
int c,n,x,y,m,s,t,ox,oy,r,fa[Maxn],st[Maxn][20],dis[Maxn],diss[Maxn];
vector<int>e[Maxn];
void dfs(int u){
    dis[u]=0; diss[u]=0;
    for(auto v:e[u]){
        if(fa[v]) continue;
        fa[v]=u;
        dfs(v);
        if(dis[v]+1>dis[u]){
            diss[u]=dis[u]; dis[u]=dis[v]+1;
        }
        else if(dis[v]+1>diss[u]){
            diss[u]=dis[v]+1;
        }
    }
}
void dfs2(int u){
    for(auto v:e[u]){
        if(st[v][0]) continue;
        st[v][0]=u; dis[v]=dis[u]+1;
        dfs2(v);
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    if(c==1){
        for(int i=1;i<n;i++){
            cin>>x>>y;
            fa[x]++; fa[y]++;
        }
        for(int i=1;i<=n;i++)
        if(fa[i]==n-1) x=i;
        cin>>m;
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            if(n==2){
                if(s==t){
                    cout<<1<<endl;
                }
                else{
                    if(ox==0&&oy==0) cout<<1<<endl;
                    if(ox==0&&oy==1){
                        cout<<min(2ll,r)<<endl;
                    }
                    if(ox==1&&oy==0){
                        cout<<min(2ll,r)<<endl;
                    }
                    if(ox==1&&oy==1){
                        cout<<2*min(2ll,r)<<endl;
                    }
                }
            }
            else{
                if(s==t) cout<<1<<endl;
                else if(ox==0&&oy==0){
                    int pos=0;
                    if(s==x) pos=2;
                    else{
                        if(t==x) pos=2;
                        else pos=3;
                    }
                    cout<<(pos<=r)<<endl;
                }
                else if(ox==0&&oy==1){
                    if(s==x){
                        cout<<min(2ll,r)<<endl;
                    }
                    else{
                        if(t==x){
                            cout<<min(2ll,r)<<endl;
                        }
                        else{
                            cout<<min(3ll,r)<<endl;
                        }
                     }
                }
                else if(ox==1&&oy==0){
                    if(s==x){
                        cout<<min(2ll,r)<<endl;
                    }
                    else{
                        if(t==x){
                            cout<<min(2ll,r)<<endl;
                        }
                        else{
                            cout<<min(3ll,r)<<endl;
                        }
                    }
                }
                else{
                    if(s==x){
                        cout<<2*min(2ll,r)<<endl;
                    }
                    else{
                        if(t==x){
                            cout<<2*min(2ll,r)<<endl;
                        }
                        else{
                            if(r==1) cout<<3<<endl;
                            else if(r==2) cout<<7<<endl;
                            else cout<<9<<endl;
                        }
                    }
                }
            }
        }
    }
    if(c==2){
        for(int i=1;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        st[1][0]=1;
        dfs2(1);
        for(int j=1;j<20;j++)
        for(int i=1;i<=n;i++)
        st[i][j]=st[st[i][j-1]][j-1];
        cin>>m;
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                cout<<(s==t)<<endl;
            }
            else if(ox==0&&oy==1){
                cout<<1<<endl;
            }
            else if(ox==1&&oy==0){
                cout<<1<<endl;
            }
            else{
                x=s; y=t;
                if(dis[x]<dis[y]) swap(x,y);
                for(int i=19;i>=0;i--)
                if(dis[st[x][i]]>=dis[y]) x=st[x][i];
                for(int i=19;i>=0;i--)
                if(st[x][i]!=st[y][i]) x=st[x][i],y=st[y][i];
                if(x!=y) x=st[x][0];
                cout<<dis[s]-dis[x]+dis[t]-dis[x]+1<<endl;
            }
        }
    }
    if(c>=5&&c<=8){
        for(int i=1;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        cin>>m;
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            for(int i=1;i<=n;i++) fa[i]=0;
            fa[s]=s;
            dfs(s);
            int sum=1;
            for(int i=1;i<=n;i++)
            if(dis[i]>dis[t]||(dis[i]==dis[t]&&diss[i]>diss[t])) sum++;
            cout<<(sum<=r)<<endl;
        }
    }
    return 0;
}
