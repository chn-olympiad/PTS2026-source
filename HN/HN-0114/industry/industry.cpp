#include<bits/stdc++.h>
using namespace std;
const int N=1e5;
vector<int> b[N];
bool p1(vector<int> v1,vector<int> v2);
bool p2(vector<int> v1,vector<int> v2);
bool p1(vector<int> v1,vector<int> v2){//>
    for(int i=0;i<min(v1.size(),v2.size());i++)
        if(v1[i]!=v2[i]&&p1(b[v1[i]],b[v2[i]]))return 1;
        else if(v1[i]!=v2[i]&&p2(b[v1[i]],b[v2[i]]))return 0;
    return v1.size()>v2.size();
}
bool p2(vector<int> v1,vector<int> v2){//<
    for(int i=0;i<min(v1.size(),v2.size());i++)
        if(v1[i]!=v2[i]&&p2(b[v1[i]],b[v2[i]]))return 1;
        else if(v1[i]!=v2[i]&&p1(b[v1[i]],b[v2[i]]))return 0;
    return v1.size()<v2.size();
}
vector<int> a[N];
namespace LCA{
    int h[N],fa[N][20];
    void dfs(int x){
        for(auto i:a[x])
            if(i!=fa[x][0])
                fa[i][0]=x,h[i]=h[x]+1,dfs(i);
    }
    void _(int n){
        fa[0][0]=-1,h[0]=1,dfs(0);
        for(int j=1;j<20;j++)
            for(int i=0;i<n;i++)
                fa[i][j]=fa[i][j-1]==-1?-1:fa[fa[i][j-1]][j-1];
    }
    int query(int x,int y){
        if(h[x]>h[y])swap(x,y);
        for(int i=19;i>=0;i--)if(h[y]-(1<<i)>=h[x])y=fa[y][i];
        if(x==y)return x;
        for(int i=19;i>=0;i--)
            if(fa[x][i]!=fa[y][i])
                x=fa[x][i],y=fa[y][i];
        return fa[x][0];
    }
}using LCA::query;using LCA::h;
int cnt[N];
void dfs(int x,int fa){
    for(auto i:a[x])
        if(i!=fa)
            dfs(i,x),b[x].push_back(i),
            b[x].insert(b[x].end(),b[i].begin(),b[i].end());
    sort(b[x].begin(),b[x].end(),[](int v1,int v2){return b[v1]>b[v2];});
}
int main(){
    #ifndef ndkjgbikdgbvnidrngbvdrjngb
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    #endif
    int C,n,q;
    cin>>C>>n;
    for(int i=1,u,v;i<n;i++)
        cin>>u>>v,u--,v--,
        a[u].push_back(v),
        a[v].push_back(u),
        cnt[u]++,cnt[v]++;
    int root=-1;
    for(int i=0;i<n;i++)if(cnt[i]==n-1)root=i;
    cin>>q,LCA::_(n);
    while(q--){
        int u,v,o1,o2,r;
        cin>>u>>v>>o1>>o2>>r,u--,v--;
        if(C==1){
            int x=query(u,v),tmp1=u,tmp2=v;
            vector<int> S(1,u),T(1,v);
            while(u!=x){
                if(o1&&u!=tmp1)S.push_back(u);
                if(o2&&u!=tmp2)T.push_back(u);
                u=LCA::fa[u][0];
            }
            while(v!=x){
                if(o1&&v!=tmp1)S.push_back(v);
                if(o2&&v!=tmp2)T.push_back(v);
                v=LCA::fa[v][0];
            }
            if(o1&&x!=tmp1)S.push_back(x);
            if(o2&&x!=tmp2)T.push_back(x);
            int ans=0;
            for(auto i:S)
                for(auto j:T){
                    if(i==j)ans++;
                    else if(i==root)ans+=r>=2;
                    else ans+=3-(j==root)<=r;
                }
            cout<<ans<<"\n";
            continue;
        }
        else if(C==2){
            int x=query(u,v);
            if(o1&&o2)cout<<h[u]+h[v]-h[x]*2+1<<"\n";
            else if(!o1&&!o2)cout<<(u==v)<<"\n";
            else cout<<"1\n";
            continue;
        }
        int x=query(u,v),tmp1=u,tmp2=v;
        vector<int> S(1,u),T(n,0);
        T[v]=1;
        while(u!=x){
            if(o1&&u!=tmp1)S.push_back(u);
            if(o2)T[u]=1;
            u=LCA::fa[u][0];
        }
        while(v!=x){
            if(o1&&v!=tmp1)S.push_back(v);
            if(o2)T[v]=1;
            v=LCA::fa[v][0];
        }
        if(o1&&x!=tmp1)S.push_back(x);
        if(o2)T[x]=1;
        int ans=0;
        for(auto i:S){
            dfs(i,-1);
            vector<int> c(n);
            for(int i=0;i<n;i++)c[i]=i;
            sort(c.begin(),c.end(),[](int v1,int v2){return b[v1]>b[v2];});
            //cout<<"----------------\n"<<i<<"!\n";
            //for(int i=0;i<n;i++)cout<<c[i]<<" \n"[i==n-1];
            for(int i=0;i<r;i++)ans+=T[c[i]];
        }
        cout<<ans<<"\n";
    }
    return 0;
}