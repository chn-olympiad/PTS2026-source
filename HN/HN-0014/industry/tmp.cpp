#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
vector<int> a[N];
int c,n;
int fa[N],d[N];
string val[N];
bool cmp(int x,int y){return val[x]>val[y];}
void dfs(int x)
{
    d[x]=d[fa[x]]+1;
    vector<int> son;
    for(int to:a[x]) if(to!=fa[x]) fa[to]=x,dfs(to),son.emplace_back(to);
    sort(son.begin(),son.end(),cmp);
    val[x]="1";
    for(int i:son) val[x]+=val[i];
    val[x]+="000000000";
}
int p[N],rk[N];
struct node{int id,x,r;};
vector<node> ask[N];
int ans[N];
int main()
{
    freopen("industry12.in","r",stdin);
    freopen("1.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        int x,y;
        cin>>x>>y;
        a[x].emplace_back(y);
        a[y].emplace_back(x);
    }
    int q;
    cin>>q;
    for(int i=1;i<=q;i++)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        ask[s].push_back({i,t,r});
        ans[i]=-1;
    }
    // for(int rt=1;rt<=n;rt++)
    int rt=1869;
    {
        fa[rt]=0,dfs(rt);
        for(int i=1;i<=n;i++) p[i]=i;
        sort(p+1,p+1+n,cmp);
        for(int i=1,j=0;i<=n;i++)
            if(i==1||val[p[i-1]]!=val[p[i]]) rk[p[i]]=++j;
            else rk[p[i]]=j;
        for(auto i:ask[rt]) 
        {
            ans[i.id]=rk[i.x]<=i.r;
            cerr<<i.id<<' '<<rk[i.x]<<' '<<i.r<<'\n';
        }
        // for(int i=1;i<=n;i++) cerr<<rk[i]<<" ";
        // cerr<<'\n';
    }
    for(int i=1;i<=q;i++) cout<<ans[i]<<'\n';
    return 0;
}