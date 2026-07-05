#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,n,m,uu,vv,uul,vvl,x,mxdeep=0;
ll s,t,ox,oy,r,fa[100100][25],deep[100100];
bool flag=true;
vector<ll> g[100100],v[100100];
void dfs(ll x,ll fax)
{
    for(int i=0;i<g[x].size();i++)
    {
        ll to=g[x][i];
        if(to==fax) continue;
        deep[to]=deep[x]+1;
        dfs(to,x);
        mxdeep=max(mxdeep,deep[to]);
        fa[to][0]=x;
        v[x].push_back(to);
    }
}
ll cmp(ll x,ll y)
{
    if(deep[x]<deep[y]) swap(x,y);
    ll f=deep[x]-deep[y],ans=f+1,i=0;
//    cout<<deep[x]<<" "<<deep[y]<<endl;
    while(f)
    {
        if((f&1))
        {
            x=fa[x][i];
        }
        f>>=1;
        i++;
    }
    if(x==y) return ans;
    for(i=20;i>=0;i--)
    {
        if(fa[x][i]!=fa[y][i])
        {
            ans+=(1<<(i+1));
            x=fa[x][i];y=fa[y][i];
        }
    }
    if(fa[x][0]==fa[y][0]) ans+=2;
    return ans;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        cin>>uu>>vv;
        g[uu].push_back(vv);
        g[vv].push_back(uu);
        if(i==2)
        {
            if(uu==uul) x=uu;
            else if(uu==vvl) x=uu;
            else if(vv==uul) x=vv;
            else if(vv==vvl) x=vv;
            else flag=false;
        //    cout<<x<<endl;
        }
        if(flag==true&&i>2)
        {
            if(uu!=x&&vv!=x)
            {
             //   cout<<uu<<" "<<vv<<" "<<x<<endl;
                flag=false;
            }
        }
        uul=uu,vvl=vv;
    }
    if(flag==true)
    {
        cin>>m;
        while(m--)
        {
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0)
            {
                ll py;
                if(s==x&&t!=x) py=2;
                if(s==x&&t==x) py=1;
                if(s!=x&&t==x) py=2;
                else if(s!=x&&t!=s) py=3;
                else if(s!=x&&t==s) py=1;
                if(py<=r) cout<<1<<endl;
                else cout<<0<<endl;
            }
            if(ox==0&&oy==1)
            {
                if(s==x)
                {
                    if(t==x) cout<<1<<endl;
                    else
                    {
                        if(r==1) cout<<1<<endl;
                        else cout<<2<<endl;
                    }
                }
                else
                {
                    if(t==x)
                    {
                        if(r==1) cout<<1<<endl;
                        else cout<<2<<endl;
                    }
                    else
                    {
                        if(r==1) cout<<1<<endl;
                        else if(r==2) cout<<2<<endl;
                        else cout<<3<<endl;
                    }
                }
            }
            if(ox==1&&oy==0)
            {
                if(t==x)
                {
                    if(s==x) cout<<1<<endl;
                    else
                    {
                        if(r==1) cout<<1<<endl;
                        else cout<<2<<endl;
                    }
                }
                else
                {
                    if(s==x)
                    {
                        if(r==1) cout<<1<<endl;
                        else cout<<2<<endl;
                    }
                    else
                    {
                        if(r==1) cout<<1<<endl;
                        else if(r==2) cout<<2<<endl;
                        else cout<<3<<endl;
                    }
                }
            }
            if(ox==1&&oy==1)
            {
                if(s==x&&t==x) cout<<1<<endl;
                if(s==x&&t!=x)
                {
                    if(r==1) cout<<2<<endl;
                    else cout<<4<<endl;
                }
                if(s!=x&&t==x)
                {
                    if(r==1) cout<<2<<endl;
                    else cout<<4<<endl;
                }
                if(s!=x&&t!=x)
                {
                    if(r==1) cout<<3<<endl;
                    else if(r==2) cout<<7<<endl;
                    else cout<<9<<endl;
                }
            }
        }
        return 0;
    }
    deep[1]=1;
    dfs(1,0);
 //   for(int i=1;i<=n;i++) cout<<deep[i]<<" ";

    for(int j=1;(1<<j)<=mxdeep;j++)
    {
        for(int i=1;i<=n;i++)
        {
            fa[i][j]=fa[fa[i][j-1]][j-1];
        }
    }
    cin>>m;
    while(m--)
    {
        cin>>s>>t>>ox>>oy>>r;
        if(r==1)
        {
            if(ox==0&&oy==0)
            {
                if(s==t) cout<<1<<endl;
                else cout<<0<<endl;
            }
            if(ox==1&&oy==0)
            {
                cout<<1<<endl;
            }
            if(ox==0&&oy==1)
            {
                cout<<1<<endl;
            }
            if(ox==1&&oy==1)
            {
                cout<<cmp(s,t)<<endl;
            }
        }
        if(r>=2)
        {
            if(ox==0&&oy==0)
            {
                ll len=cmp(s,t)-1;
                if(len<=r) cout<<1<<endl;
                else cout<<0<<endl;
            }
            if(ox==0&&oy==1)
            {
                ll len=cmp(s,t)-1;
                cout<<len<<endl;
            }
            if(ox==1&&oy==0)
            {
                ll len=cmp(s,t)-1;
                cout<<len<<endl;
            }
            if(ox==1&&oy==1)
            {
                ll len=cmp(s,t)-1;
                cout<<len*len<<endl;
            }
        }
    }
    return 0;
}
