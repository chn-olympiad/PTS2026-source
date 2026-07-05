#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int subid,n,m;
vector<int> E[N];
int dep[N],fa[N];;
void pdfs(int u,int pa){
    dep[u]=dep[pa]+1;fa[u]=pa;
    for(auto v:E[u]){
        if(v==pa) continue;
        pdfs(v,u);
    }
}
namespace sub1{
    const int M=2050;
    int f[M][M],rk[M][M],p[N];
    vector<int> son[N];
    int tcmp(int x,int y){
        if(x==y) return 0;
        int sz=max(son[x].size(),son[y].size());
        for(int i=0;i<sz;i++){
            if(son[y].size()<=i) return 1;
            if(son[x].size()<=i) return -1;
            int op=tcmp(son[x][i],son[y][i]);
            if(op==1||op==-1) return op;
        }return 0;
    }
    bool cmp(int x,int y){
        return (tcmp(x,y)==1);
    }
    void dfs(int u,int pa){
        son[u].clear();
        for(auto v:E[u]){
            if(v==pa) continue;
            dfs(v,u);son[u].push_back(v);
        }sort(son[u].begin(),son[u].end(),cmp);
    }
    void main(){
        for(int rt=1;rt<=n;rt++){
            dfs(rt,0);
            for(int i=1;i<=n;i++) p[i]=i;
            sort(p+1,p+n+1,cmp);
            int cnt=1;
            for(int i=1;i<=n;i++){
                if(i!=1){
                    if(cmp(p[i-1],p[i])) cnt++; 
                }rk[rt][p[i]]=cnt;
                //cout<<rt<<' '<<i<<' '<<p[i]<<' '<<cnt<<endl;
            }
        }
        cin>>m;
        for(int i=1;i<=m;i++){
            int x,y,ox,oy,c;
            cin>>x>>y>>ox>>oy>>c;
            int ans=0;
            if(rk[x][y]<=c) ans++;
            //cout<<x<<' '<<y<<' '<<rk[x][y]<<' '<<c<<endl;
            cout<<ans<<'\n';
        }
    }
}
vector<int> getp(int u,int v){
    vector<int> vec;
    while(u!=v){
        if(dep[u]>dep[v]){
            vec.push_back(u);u=fa[u];
        }else if(dep[u]<dep[v]){
            vec.push_back(v);v=fa[v];
        }else{
            vec.push_back(u);
            vec.push_back(v);
            u=fa[u];v=fa[v];
        }
    }vec.push_back(u);return vec;
}
namespace sub2{
    int rt=0;
    bool chk(int x,int y,int z){
        if(x==rt){
            int rk=(y==rt)?1:2;
            return (rk<=z);
        }else{
            int rk=(y==x)?1:((y==rt)?2:3);
            return (rk<=z);
        }
    }
    void main(){
        for(int i=1;i<=n;i++) if(E[i].size()==n-1) rt=i;
        cin>>m;
        vector<int> v1,v2;
        for(int i=1;i<=m;i++){
            int x,y,s,t,o1,o2,c;
            cin>>x>>s>>o1>>o2>>c;
            if(o1) y=s;else y=x;
            if(o2) t=x;else t=s;
            v1=getp(x,y);v2=getp(s,t);
            long long ans=0;
            for(auto ed:v1){
                for(auto eg:v2){
                    ans+=chk(ed,eg,c);
                }
            }cout<<ans<<'\n';
        }
    }
}
namespace sub3{
    bool chk(int x,int y,int z){
        return (x==y);
    }
    bool ok[N];
    void main(){
        cin>>m;
        vector<int> v1,v2;
        for(int i=1;i<=m;i++){
            int x,y,s,t,o1,o2,c;
            cin>>x>>s>>o1>>o2>>c;
            if(o1) y=s;else y=x;
            if(o2) t=x;else t=s;
            v1=getp(x,y);v2=getp(s,t);
            long long ans=0;
            for(auto ed:v1) ok[ed]=1;
            for(auto ed:v2) ans+=ok[ed];
            for(auto ed:v1) ok[ed]=0;
            cout<<ans<<'\n';
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>subid>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        E[u].push_back(v);
        E[v].push_back(u);
    }pdfs(1,0);
    if(subid>=5&&subid<=8){
        sub1::main();
    }else if(subid==1){
        sub2::main();
    }else if(subid==2){
        sub3::main();
    }
    return 0;
}