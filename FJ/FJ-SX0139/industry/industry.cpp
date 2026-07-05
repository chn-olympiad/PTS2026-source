#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,deg[N];
int head[N],nxt[N<<1],ver[N<<1],tot;
void add(int u,int v){
    ver[++tot]=v,nxt[tot]=head[u],head[u]=tot;
    ver[++tot]=u,nxt[tot]=head[v],head[v]=tot;
    deg[u]++,deg[v]++;
}
void sol1(){
    int x=0;
    for(int i=1;i<=n;i++) if(deg[i]==n-1) x=i;
    scanf("%d",&m);
    for(int i=0;i<m;i++){
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        vector<int> v1,v2;
        v1.clear(),v2.clear();
        if(ox){
            v1.push_back(s);
            if(s!=t){
                v1.push_back(t);
                if(s!=x&&t!=x) v1.push_back(x);
            }
        }else v1.push_back(s);
        if(oy){
            v2.push_back(s);
            if(s!=t){
                v2.push_back(t);
                if(s!=x&&t!=x) v2.push_back(x);
            }
        }else v2.push_back(t);
        int res=0;
        for(int a:v1) for(int b:v2){
            if(a==x){
                if(b==x) res++;
                else res+=(r>1);
            }else{
                if(a==b) res++;
                else if(b==x) res+=(r>1);
                else res+=(r>2);
            }
        }
        printf("%d\n",res);
    }
}
int fa[N],dep[N],lef[N];
void dfs(int u){
    dep[u]=dep[fa[u]]+1;
    lef[u]=1;
    for(int i=head[u];i;i=nxt[i]){
        int v=ver[i];
        if(fa[u]==v) continue;
        fa[v]=u,dfs(v),lef[u]=0;
    }
}
void sol2(){
    dfs(1);
    scanf("%d",&m);
    for(int i=0,s,t,ox,oy,r;i<m;i++){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        int res=0;
        if(ox&&oy){
            if(dep[s]<dep[t]) swap(s,t);
            while(dep[s]>dep[t]) res++,s=fa[s];
            while(s!=t) s=fa[s],t=fa[t],res+=2;
            res++;
        }else if(ox||oy) res=1;
        else res=(s==t);
        printf("%d\n",res);
    }
}
int rt;
int cmp(int x,int y);
bool cc(int x,int y){
    return (cmp(x,y)==1);
}
void ad(int x,vector<int> &vec){
    for(int i=head[x];i;i=nxt[i]){
        int v=ver[i];
        if(fa[x]==v) continue;
        vec.push_back(v);
        ad(v,vec);
    }
}
int cmp(int x,int y){
    //cout<<"cmp : "<<x<<" and "<<y<<endl;
    if(lef[x]&&lef[y]) return 0;
    if(lef[x]) return -1;
    if(lef[y]) return 1;
    vector<int> v1,v2;
    v1.clear(),v2.clear();
    ad(x,v1),ad(y,v2);
    sort(v1.begin(),v1.end(),cc);
    sort(v2.begin(),v2.end(),cc);
    for(int i=0;i<min(v1.size(),v2.size());i++){
        int c=cmp(v1[i],v2[i]);
        if(c==1) return 1;
        if(c==-1) return -1;
    }
    if(v1.size()>v2.size()) return 1;
    if(v1.size()<v2.size()) return -1;
    return 0;
}
void solve(){
    scanf("%d",&m);
    for(int i=0,s,t,ox,oy,r;i<m;i++){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        rt=s,fa[s]=0,dfs(s);
        //cout<<"lef : ";for(int i=1;i<=n;i++) cout<<lef[i]<<" ";cout<<endl;
        //cout<<"cmp\n";
        //for(int i=1;i<=n;i++,cout<<endl) for(int j=1;j<=n;j++) cout<<cmp(i,j)<<" ";
        int ans=1;
        for(int i=1;i<=n;i++) if(i!=t) ans+=(cmp(i,t)==1);
        printf("%d\n",ans<=r);
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&c);
    scanf("%d",&n);
    for(int i=1,u,v;i<n;i++) scanf("%d%d",&u,&v),add(u,v);
    if(c==1) sol1();
    else if(c==2) sol2();
    else solve();
    return 0;
}