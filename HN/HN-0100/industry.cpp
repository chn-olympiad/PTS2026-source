#include<bits/stdc++.h>
#define pb push_back
using namespace std;
const int N=1e5+5;
int c,n,q,in[N],dep[N],dp[N][25],ans[2005][2005];
string num[N];
vector<int>v[N];
void dfs(int x,int fa){
    dep[x]=dep[fa]+1,dp[x][0]=fa;
    for(int i=1;(1<<i)<=dep[x];i++)dp[x][i]=dp[dp[x][i-1]][i-1];
    for(auto it:v[x])if(it!=fa)dfs(it,x);
    return;
}
int lca(int x,int y){
    if(dep[x]>dep[y])swap(x,y);
    for(int i=20;i>=0;i--)
        if(dep[dp[y][i]]>=dep[x])y=dp[y][i];
    if(x==y)return x;
    for(int i=20;i>=0;i--)
        if(dp[x][i]!=dp[y][i])
            x=dp[x][i],y=dp[y][i];
    return dp[x][0];
}
int dis(int x,int y){return dep[x]+dep[y]-(dep[lca(x,y)]<<1);}
bool jud(string x,string y){
    if(x==y)return 2;
    int cx=0,cy=0,kkx=0,kky=0;
    if(x=="#")cx=1;
    if(y=="#")cy=1;
    for(int i=1;i<x.size()-1;i++){
        if(x[i]=='{')kkx++;
        if(x[i]=='}')kkx--;
        if((x[i]=='}'||x[i]=='#')&&!kkx)cx++;
    }
    for(int i=1;i<y.size()-1;i++){
        if(x[i]=='{')kky++;
        if(x[i]=='}')kky--;
        if((x[i]=='}'||x[i]=='#')&&!kky)cy++;
    }
    int m=min(cx,cy);
    int now1=1,now2=1;
    if(x=="#")now1=0;
    if(y=="#")now2=0;
    for(int i=1;i<=m;i++){
        int c1=0,c2=0,k1=now1,k2=now2;
        if(x[now1]=='{')c1++;
        if(y[now2]=='{')c2++;
        while(c1!=0){
            now1++;
            if(x[now1]=='{')c1++;
            else if(x[now1]=='}')c1--;
        }
        while(c2!=0){
            now2++;
            if(y[now2]=='{')c2++;
            else if(y[now2]=='}')c2--;
        }
        string tx=x.substr(k1,now1-k1+1);
        string ty=y.substr(k2,now2-k2+1);
        if(jud(tx,ty)<2)return jud(tx,ty);
        now1+=2,now2+=2;
    }
    if(cx>cy)return 1;
    else if(cx<cy)return 0;
    return 2;
}
bool cmp(int x,int y){return jud(num[x],num[y]);}
void DFS(int x,int fa){
    dep[x]=dep[fa]+1;
    if(v[x].size()==1&&v[x][0]==fa)return num[x]="#",void();
    for(auto it:v[x]){
        if(it==fa)continue;
        DFS(it,x);
    }
    vector<int>g;
    for(int i=1;i<=n;i++)if(dep[i]>dep[x])g.push_back(i);
    sort(g.begin(),g.end(),cmp);
    num[x]="{";
    for(auto it:g)num[x]+=num[it],num[x]+=',';
    num[x].erase(num[x].size()-1,1),num[x]+='}';
    return;
}
struct node{int id;string val;}nd[N];
bool cmp2(node x,node y){return jud(x.val,y.val);}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>n;
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y,in[x]++,in[y]++;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    if(c==1){
        cin>>q;
        int R=0;
        for(int i=1;i<=n;i++)if(in[i]==n-1)R=i;
        while(q--){
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            if(!ox&&!oy){
                int tmp=0;
                if(x==R&&y==R)tmp=1;
                else if(x==R&&y!=R)tmp=2;
                else if(x!=R&&x==y)tmp=1;
                else if(x!=R&&y==R)tmp=2;
                else tmp=3;
                if(tmp<=r)cout<<1<<"\n";
                else cout<<0<<"\n";
            }
            else if((!ox&&oy)||(ox&&!oy)){
                vector<int>ans;
                if(x==R&&y==R)ans.pb(1);
                else if(x==R&&y!=R)ans.pb(1),ans.pb(2);
                else if(x!=R&&x==y)ans.pb(1);
                else if(x!=R&&y==R)ans.pb(1),ans.pb(2);
                else for(int i=1;i<=3;i++)ans.pb(i);
                int res=0;
                for(auto it:ans)if(it<=r)res++;
                cout<<res<<"\n";
            }
            else{
                vector<int>ans;
                if(x==R&&y==R)ans.pb(1);
                else if(x==R&&y!=R)ans.pb(1),ans.pb(1),ans.pb(2),ans.pb(2);
                else if(x!=R&&x==y)ans.pb(1);
                else if(x!=R&&y==R)ans.pb(1),ans.pb(1),ans.pb(2),ans.pb(2);
                else{
                    for(int i=1;i<=3;i++)ans.pb(1);
                    for(int i=1;i<=4;i++)ans.pb(2);
                    for(int i=1;i<=2;i++)ans.pb(3);
                }
                int res=0;
                for(auto it:ans)if(it<=r)res++;
                cout<<res<<"\n";
            }
        }
        return 0;
    }
    else if(c==2){
        cin>>q,dfs(1,0);
        while(q--){
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            if(!ox&&!oy)cout<<(x==y)<<"\n";
            else if(!ox||!oy)cout<<1<<"\n";
            else cout<<dis(x,y)+1<<"\n";
        }
        return 0;
    }
    for(int i=1;i<=n;i++){
        DFS(i,0);
        for(int j=1;j<=n;j++)nd[j]={j,num[j]};
        sort(nd+1,nd+n+1,cmp2);
        int rk=1;
        for(int j=1;j<=n;j++){
            if(j!=1&&jud(nd[j].val,nd[j-1].val)!=2)rk++;
            ans[i][nd[j].id]=rk;
        }
    }
    cin>>q;
    while(q--){
        int x,y,ox,oy,r;
        cin>>x>>y>>ox>>oy>>r;
        if(ans[x][y]<=r)cout<<1<<"\n";
        else cout<<0<<"\n";
    }
    return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
