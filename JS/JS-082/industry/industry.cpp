#include<bits/stdc++.h>
using namespace std;
int c,n,m,x,y,ox,oy,r,dx[4],dy[4],rx,ry,ans,lc[100010][19],dep[100010],mdep[100010],msiz[100010],ms2[100010],siz[100010],f[100010],tot;
vector<int> v[100010],son[100010];
unordered_map<int,bool> mp[100010];
void dfs(int p,int fa)
{
    lc[p][0]=fa;
    dep[p]=dep[fa]+1;
    for(int i=1;i<=18;i++)
        lc[p][i]=lc[lc[p][i-1]][i-1];
    for(int to:v[p])
        if(to!=fa)dfs(to,p);
    return;
}
inline int lca(int p,int q)
{
    if(dep[p]<dep[q])swap(p,q);
    for(int i=18;i>=0;i--)
        if(dep[lc[p][i]]>=dep[q])p=lc[p][i];
    if(p==q)return p;
    for(int i=18;i>=0;i--)
        if(lc[p][i]!=lc[q][i])p=lc[p][i],q=lc[q][i];
    return lc[p][0];
}
inline bool cmp(int p,int q)
{
    if(mdep[p]!=mdep[q])return mdep[p]>mdep[q];
    if(mdep[p]==1)return 0;
    sort(son[p].begin(),son[p].end(),cmp);
    sort(son[q].begin(),son[q].end(),cmp);
    for(int i=0;i<min(son[p].size(),son[q].size());i++)
    {
        int sp=son[p][i],sq=son[q][i];
        if(cmp(sp,sq))return 1;
        if(mdep[sp]!=mdep[sq]||siz[p]!=siz[q]||msiz[p]!=msiz[q]||ms2[p]!=ms2[q])return 0;
    }
    return son[p].size()>son[q].size();
}
void dfs2(int p,int fa)
{
    f[p]=fa;
    dep[p]=dep[fa]+1;
    siz[p]=mdep[p]=1;
    msiz[p]=0;ms2[p]=INT_MAX;
    son[p].clear();
    for(int to:v[p])
        if(to!=fa)dfs2(to,p),mdep[p]=max(mdep[p],mdep[to]+1),msiz[p]=max(msiz[p],siz[to]),ms2[p]=min(ms2[p],siz[to]),siz[p]+=siz[to],son[p].push_back(to);
    return;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
        mp[x][y]=mp[y][x]=1;
    }
    cin>>m;
    if(c==1){
        int root;
        for(int i=1;i<=n;i++)
        if(v[i].size()!=1){root=i;break;}
        while(m--)
        {
            cin>>x>>y>>ox>>oy>>r;
            if(x==y)ox=oy=0;
            if(!ox)rx=1,dx[1]=x;
              else if(x==root||y==root)rx=2,dx[1]=x,dx[2]=y;
                else rx=3,dx[1]=x,dx[2]=y,dx[3]=root;
            if(!oy)ry=1,dy[1]=y;
              else if(x==root||y==root)ry=2,dy[1]=x,dy[2]=y;
                else ry=3,dy[1]=x,dy[2]=y,dy[3]=root;
            ans=0;
            for(int i=1;i<=rx;i++)
                for(int j=1;j<=ry;j++)
                {
                    if(dx[i]==root){
                        if(dy[j]==root&&r>=1)ans++;
                        if(dy[j]!=root&&r>=2)ans++;
                    }else{
                        if(dy[j]==dx[i]&&r>=1)ans++;
                        if(dy[j]==root&&r>=2)ans++;
                        if(dy[j]!=root&&dy[j]!=dx[i]&&r>=3)ans++;
                    }
                }
            cout<<ans<<'\n';
        }
    }if(c==2){
        dfs(1,0);
        while(m--)
        {
            cin>>x>>y>>ox>>oy>>r;
            if(!ox){
                if(x==y||oy)cout<<"1\n";
                  else cout<<"0\n";
            }else{
                if(!oy)cout<<"1\n";
                  else cout<<dep[x]+dep[y]-2*dep[lca(x,y)]+1<<'\n';
            }
        }
    }if(c==3&&c==4){
        dfs(1,0);
        while(m--)
        {
            cin>>x>>y>>ox>>oy>>r;
            if(!mp[x][y])cout<<"0\n";
              else if(dep[y]<dep[x])cout<<"1\n";
                  else cout<<"0\n";

        }
    }if(c>=5&&c<=8){
        while(m--){
            cin>>x>>y>>ox>>oy>>r;
            dfs2(x,0);
            int rak=1;
            for(int i=1;i<=n;i++)
                if(i!=y&&cmp(i,y))rak++;
            if(rak<=r)cout<<"1\n";
              else cout<<"0\n";
        }

    }

}
