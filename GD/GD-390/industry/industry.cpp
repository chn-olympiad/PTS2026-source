#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5;
int lc[N][N],cnt[N];
vector<int> G[N];
void dfs(int pos,int fa) {
    if(G[pos].size()==1&&fa!=0) {
        lc[pos][1]=cnt[pos]=1;
        return;
    }
    for(auto nxt:G[pos]) {
        if(nxt==fa) continue;
        dfs(nxt,pos);
        for(int j=1;j<=cnt[nxt];j++) lc[pos][++cnt[pos]]=lc[nxt][j]+1;
    }
    sort(lc[pos]+1,lc[pos]+cnt[pos]+1);
    reverse(lc[pos]+1,lc[pos]+cnt[pos]+1);
}
int n;
bool cmp(int x,int y) {
    for(int i=1;i<=min(cnt[x],cnt[y]);i++) {
        if(lc[x][i]>lc[y][i]) return 1;
    }
    return cnt[x]>cnt[y];
}
int sol(int s,int t,int r) {
    int rk=1;
    for(int i=1;i<=n;i++) cnt[i]=0;
    dfs(s,0);
    for(int i=1;i<=n;i++) {
        if(cmp(i,t)) rk++;
        if(rk>r) return 0;
    }
    return rk<=r;
}
int id,q,u,v,opt1,opt2,s,t,r;
int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>id;
    cin>>n;
    for(int i=1;i<n;i++) {
        scanf("%d %d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    cin>>q;
    for(int i=1;i<=q;i++) {
        scanf("%d %d %d %d %d",&s,&t,&opt1,&opt2,&r);
        cout<<sol(s,t,r)<<endl;
    }
}