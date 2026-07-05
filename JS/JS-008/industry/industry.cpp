#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int cc,n;
vector<int> vc[N];
int fa[N],dep[N],st[20][N];
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    int d=dep[x]-dep[y];
    for(int i=19;i>=0;i--)if(d>>i&1)x=st[i][x];
    if(x==y)return x;
    for(int i=19;i>=0;i--)if(st[i][x]!=st[i][y])x=st[i][x],y=st[i][y];
    return st[0][x];
}
void dfs0(int x,int fr){
    st[0][x]=fr,dep[x]=dep[fr]+1;
    for(int i=1;i<20;i++)st[i][x]=st[i-1][st[i-1][x]];
    for(int y:vc[x])if(y!=fr)dfs0(y,x);
}
int mp[2005][2005];
int tot;
struct node{
    string s;
    int x,f;
}all[N*3];
bool cmp(node x,node y){
    return x.s>y.s;
}
string dfs(int x,int f){
    if(mp[x][f])return all[mp[x][f]].s;
    string now="";
    vector<string> ot;
    for(int y:vc[x])if(y!=f)ot.push_back(dfs(y,x));
    sort(ot.begin(),ot.end());
    for(int i=(int)ot.size()-1;i>=0;i--)now+=ot[i];
    now="1"+now+"0";
    all[++tot]={now,x,f},mp[x][f]=tot;
    return now;
}
int cnt[N];
int Ans[N];
int getfa(int x,int y){
    if(x==y)return 0;
    int t=lca(x,y);
    if(t!=x)return st[0][x];
    int d=dep[y]-dep[x]-1;
    for(int i=19;i>=0;i--)if(d>>i&1)y=st[i][y];
    return y;
}
vector<array<int,3>> qr[N];
void add(int x,int f){
    cnt[x]++;
    for(int y:vc[x])if(y!=f)add(y,x);
}
int cal(int rt,int x,int y,int rk){
    if(x==y)return 1;
    if(x==rt)return rk>=2;
    if(y==rt)return rk>=2;
    return rk>=3;
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin>>cc>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        vc[u].push_back(v);
        vc[v].push_back(u);
    }
    dfs0(1,0);
    if(cc==2){
        int Q;
        cin>>Q;
        while(Q--){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            if(!o1&&!o2)cout<<(s==t)<<'\n';
            else if(!o1||!o2)cout<<1<<'\n';
            else cout<<dep[s]+dep[t]-dep[lca(s,t)]*2+1<<'\n';
        }
        return 0;
    }
    if(cc>=5&&cc<=8){
        for(int i=1;i<=n;i++)dfs(i,0);
        sort(all+1,all+tot+1,cmp);
        for(int i=1;i<=tot;i++)mp[all[i].x][all[i].f]=i;//,cout<<all[i].x<<' '<<all[i].f<<' '<<all[i].s<<'\n';
        int Q;
        cin>>Q;
        for(int i=1;i<=Q;i++){
            int s,t,o1,o2,qq;
            cin>>s>>t>>o1>>o2>>qq;
            int to=getfa(t,s);
            qr[mp[t][to]].push_back({s,qq,i});
        }
        for(int i=1;i<=tot;i++){
            int j=i+1;
            while(j<=tot&&all[j].s==all[i].s)j++;
            j--;
            for(int k=i;k<=j;k++){
                for(auto ar:qr[k])Ans[ar[2]]=(cnt[ar[0]]+1<=ar[1]);
            }
            for(int k=i;k<=j;k++){
                if(all[k].f)add(all[k].f,all[k].x);
                else cnt[all[k].x]++;
            }
            i=j;
        }
        for(int i=1;i<=Q;i++)cout<<Ans[i]<<'\n';
        return 0;
    }
    if(cc==1){
        int rt=0;
        for(int i=1;i<=n;i++)if((int)vc[i].size()==n-1)rt=i;
        int Q;
        cin>>Q;
        while(Q--){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            vector<int> all;
            if(s==t)all.push_back(s);
            else if(s==rt||t==rt)all.push_back(s),all.push_back(t);
            else all.push_back(s),all.push_back(rt),all.push_back(t);
            vector<int> v1,v2;
            if(o1)v1=all;
            else v1.push_back(s);
            if(o2)v2=all;
            else v2.push_back(t);
            int ans=0;
            for(int x:v1)for(int y:v2)ans+=cal(rt,x,y,r);
            cout<<ans<<'\n';
        }
    }
    return 0;
}