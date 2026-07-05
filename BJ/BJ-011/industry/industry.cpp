#include<bits/stdc++.h>
#define int long long
using namespace std;
void read(int &x){
    x=0;char c=getchar();
    for(;!isdigit(c);c=getchar());
    for(;isdigit(c);c=getchar())x=(x<<1)+(x<<3)+(c^48);
}
#define read2(a,b) read(a),read(b)
#define read3(a,b,c) read2(a,b),read(c)
#define read4(a,b,c,d) read3(a,b,c),read(d)
#define read5(a,b,c,d,e) read4(a,b,c,d),read(e)
int c,n,m;
vector<int>e[100005];
int s,t,ox,oy,r;
struct solution1{
    int rt=0;
    int calc_root(){
        if(oy){
            if(s==rt||t==rt)return 1+(r>=2);
            else return 1+2*(r>=2);
        }
        else{
            if(t==rt)return 1;
            else return (r>=2);
        }
    }
    int calc_leaf_s(){
        if(oy){
            if(s==rt||t==rt)return 1+(r>=2);
            else return 1+(r>=2)+(r>=3);
        }
        else{
            if(t==rt)return (r>=2);
            else return (r>=3);
        }
    }
    int calc_leaf_t(){
        if(oy){
            if(s==rt||t==rt)return 1+(r>=2);
            else return 1+(r>=2)+(r>=3);
        }
        else{
            return 1;
        }
    }
    void slv(){
        for(int i=1;i<=n;i++)if(e[i].size()==n-1)rt=i;
        read(m);
        while(m--){
            read5(s,t,ox,oy,r);
            if(s==t){
                cout<<1<<endl;
                continue;
            }
            if(ox){
                if(s==rt)cout<<calc_root()+calc_leaf_t()<<endl;
                else if(t==rt)cout<<calc_root()+calc_leaf_s()<<endl;
                else cout<<calc_root()+calc_leaf_s()+calc_leaf_t()<<endl;
            }
            else{
                if(s==rt)cout<<calc_root()<<endl;
                else cout<<calc_leaf_s()<<endl;
            }
        }
    }
};
struct solution2{
    int fa[100005][17],dp[100005];
    void dfs(int p){
        for(int x:e[p]){
            if(x==fa[p][0])continue;
            fa[x][0]=p;
            dp[x]=dp[p]+1;
            dfs(x);
        }
    }
    int lca(int x,int y){
        if(dp[x]<dp[y])swap(x,y);
        int t=dp[x]-dp[y];
        for(int i=0;i<17;i++)if(t>>i&1)x=fa[x][i];
        if(x==y)return x;
        for(int i=16;i>=0;i--)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
        return fa[x][0];
    }
    int dis(int x,int y){
        return dp[x]+dp[y]-(dp[lca(x,y)]<<1);
    }
    void slv(){
        dfs(1);
        for(int i=1;i<17;i++)for(int j=1;j<=n;j++)fa[j][i]=fa[fa[j][i-1]][i-1];
        read(m);
        while(m--){
            read5(s,t,ox,oy,r);
            if(ox){
                if(oy)cout<<dis(s,t)+1<<endl;
                else cout<<1<<endl;
            }
            else{
                if(oy)cout<<1<<endl;
                else cout<<(s==t)<<endl;
            }
        }
    }
};struct solution3{
    int fa[100005];
    struct node{
        vector<node*>v;
        int size(){return v.size();}
        node* operator[](int x){return v[x];}
        bool operator==(node x){
            if(x.size()!=v.size())return 0;
            if(x.size()==0&&v.size()==0)return 1;
            sort(x.v.begin(),x.v.end());
            sort(v.begin(),v.end());
            int len=x.size();
            for(int i=0;i<len;i++)if(!(*x[i]==*v[i]))return 0;
            return 1;
        }
        bool operator<(node x){
            if(x.size()==0)return 0;
            if(v.size()==0)return 1;
            sort(x.v.begin(),x.v.end(),[&](node* x,node* y){return *y<*x;});
            sort(v.begin(),v.end(),[&](node* x,node* y){return *y<*x;});
            int la=v.size(),lb=x.size();
            for(int i=0;i<min(la,lb);i++){
                if(*v[i]==*x[i])continue;
                return *v[i]<*x[i];
            }
            return la<lb;
        }
    }v[2005];  
    void dfs(int p){
        // son[p].clear();
        v[p].v.clear();
        for(int x:e[p]){
            if(x==fa[p])continue;
            fa[x]=p;
            v[p].v.push_back(&v[x]);
            dfs(x);
        }
        // sort(son[p].begin(),son[p].end(),cmp);
        // for(int x:son[p])for(int y:son[p])cmp(x,y);
    }
    void slv(){
        read(m);
        while(m--){
            read5(s,t,ox,oy,r);
            fa[s]=0;
            dfs(s);
            int res=1;
            for(int i=1;i<=n;i++)res+=(v[t]<v[i]);
            cout<<(r>=res)<<endl;
        }
    }
};
void slv(){
    read(n);
    for(int i=1,u,v;i<n;i++){
        read2(u,v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(c==1)solution1().slv();
    else if(c==2)solution2().slv();
    else solution3().slv();
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    read(c);
    slv();
    return 0;
}