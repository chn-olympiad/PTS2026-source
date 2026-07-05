#include<bits/stdc++.h>
typedef long long ll;
typedef __int128 lll;
using namespace std;
int c,n,q;
int F_when_c_is_1(int x,int y,int rt){
    if(x==rt){
        if(y==rt)return 1;
        else return 2;
    }else{
        if(y==x)return 1;
        else if(y==rt)return 2;
        else return 3;
    }
}
int head[100001]={},Next[200001]={},edge[200001]={},tot=0;
void addEdge(int x,int y){
    edge[++tot]=y;
    Next[tot]=head[x];
    head[x]=tot;
}
int fa[30][100001]={},dep[100001]={};
void dfs(int u,int f){
    dep[u]=dep[f]+1;
    fa[0][u]=f;
    for(int i=head[u];i;i=Next[i]){
        int v=edge[i];
        if(v==f)continue;
        dfs(v,u);
    }
}
int son[100001]={};
lll base,val[100001]={},sum[100001]={},b[100001]={};
void dfs2(int u,int f){
    for(int i=head[u];i;i=Next[i]){
        int v=edge[i];
        if(v==f)continue;
        dfs2(v,u);
        val[u]+=sum[v]*base;
        sum[u]+=sum[v];
    }
    sum[u]+=val[u];
    if(val[u]<0||sum[u]<0)cout<<"!!!";
    if(val[u]==0){
        sum[u]=val[u]=1;
    }
}
void pre(){
    dfs(1,1);
    for(int i=1;i<=17;i++){
        for(int j=1;j<=n;j++){
            fa[i][j]=fa[i-1][fa[i-1][j]];
        }
    }
}
int lca(int x,int y){
    if(x==y)return x;
    if(dep[x]<dep[y])swap(x,y);
    int delta=dep[x]-dep[y];
    if(delta){
        for(int i=17;i>=0;i--){
            if((1<<i)<=delta){
                x=fa[i][x];
                delta-=(1<<i);
            }
        }
    }
    if(x==y)return x;
    for(int i=17;i>=0;i--){
        if(fa[i][x]!=fa[i][y]){
            x=fa[i][x];
            y=fa[i][y];
        }
    }
    return fa[0][x];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>n;
    if(c==1){
        int a,b,c,d,rt;
        cin>>a>>b>>c>>d;
        if(a==c||a==d)rt=a;
        else if(b==c||b==d)rt=b;
        for(int i=3;i<n;i++){
            int rubbish;
            cin>>rubbish>>rubbish;
        }
        cin>>q;
        while(q--){
            int s,t,ox,oy,r;
            vector<int> X(0,0),Y(0,0);
            cin>>s>>t>>ox>>oy>>r;
            if(s==t)ox=oy=0;
            if(ox==0){
                X.push_back(s);
            }else{
                X.push_back(s);
                if(s!=rt)X.push_back(rt);
                if(t!=rt)X.push_back(t);
            }
            if(oy==0){
                Y.push_back(t);
            }else{
                Y.push_back(t);
                if(t!=rt)Y.push_back(rt);
                if(s!=rt)Y.push_back(s);
            }
            int ans=0;
            for(int i=0;i<X.size();i++){
                for(int j=0;j<Y.size();j++){
                    int xx=X[i],yy=Y[j];
                    if(F_when_c_is_1(xx,yy,rt)<=r)ans++;
                }
            }
            cout<<ans<<endl;
        }
    }else if(c==2){
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            addEdge(u,v);
            addEdge(v,u);
        }
        pre();
        cin>>q;
        while(q--){
            int s,t,ox,oy,rubbish;
            cin>>s>>t>>ox>>oy>>rubbish;
            if(ox&&oy){
                cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<endl;
            }else if(ox||oy){
                cout<<1<<endl;
            }else{
                cout<<(s==t?1:0)<<endl;
            }
        }
    }else if(c>=3&&c<=11){
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            addEdge(u,v);
            addEdge(v,u);
        }
        if(c==5||c==6)base=11;
        else base=6;
        cin>>q;
        while(q--){
            int s,t,AAAAAAAA,r;
            cin>>s>>t>>AAAAAAAA>>AAAAAAAA>>r;
            for(int i=1;i<=n;i++)dep[i]=0,val[i]=0,sum[i]=0;
            dfs(s,s);
            dfs2(s,s);
            for(int i=1;i<=n;i++)b[i]=val[i];
            sort(b+1,b+n+1);
            int rk=upper_bound(b+1,b+n+1,val[t])-b-1;
            rk=n-rk+1;
            cout<<(rk<=r?1:0)<<endl;
        }
    }
    return 0;
}
