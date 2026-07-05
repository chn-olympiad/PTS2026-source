#include<bits/stdc++.h>
using namespace std;
int C,T,n,k,s[222],a[222],ans[222],minn,m,jz[3333],f[3030][3030],g[3030][3030],sygx[3030][3030],sygy[3030][3030],nowx,nowy;
char _;
vector<int>ve;
bool bj(int l,int r)
{
    for(int i=1;i<=min(r-l+1,n);i++)
    {
        if(s[i]>a[l+i-1])
        {
            return 1;
        }
        if(s[i]<a[l+i-1])
        {
            return 0;
        }
    }
    if(r-l+1>=n)
    {
        return 0;
    }
    return 1;
}
void check(long long x)
{
    if(x>=minn)
    {
        return;
    }
    long long kg=0;
    for(long long i=1;i+n-1<=x;i++)
    {
        long long kgg=0;
        for(long long j=1;j<=n;j++)
        {
            if(s[j]!=a[i+j-1])
            {
                kgg=1;
                break;
            }
        }
        if(kgg==0)
        {
            kg=1;
            break;
        }
    }
    if(kg==0)
    {
        return;
    }
    long long cnt=0;
    for(long long l=1;l<=x;l++)
    {
        for(long long r=l;r<=x;r++)
        {
            cnt+=bj(l,r);
        }
    }
    if(cnt==k)
    {
        minn=x;
        for(long long i=1;i<=x;i++)
        {
            ans[i]=a[i];
        }
    }
}
void dfs(long long x)
{
    if(x>1)
    {
        check(x-1);
    }
    if(x==16)
    {
        return;
    }
    a[x]=0;
    dfs(x+1);
    a[x]=1;
    dfs(x+1);
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>T;
    for(long long qwer=1;qwer<=T;qwer++)
    {
        cin>>n>>k;
        for(long long i=1;i<=n;i++)
        {
            cin>>_;
            s[i]=_-'0';
        }
        if(C<=3)
        {
            minn=1e9;
            dfs(1);
            if(minn==1e9)
            {
                cout<<"Impossible\n";
                continue;
            }
            for(long long i=1;i<=minn;i++)
            {
                cout<<ans[i];
            }
            cout<<endl;
        }
        else if(C<=6)
        {
            if(n==1&&s[1]==0)
            {
                cout<<"Impossible\n";
                continue;
            }
            m=1;
            for(int i=1;i<=k;i++)
            {
                m=i;
                jz[i]=0;
                for(int j=1;j<=min(n-1,i);j++)
                {
                    jz[i]+=i-j+1;
                }
                if(jz[i]>k)
                {
                    break;
                }
            }
            for(long long i=0;i<=m;i++)
            {
                for(long long j=0;j<=k;j++)
                {
                    f[i][j]=1e9;
                    g[i][j]=1e9;
                }
            }
            f[0][0]=0;
            for(long long i=1;i<=m;i++)
            {
                for(long long j=0;j<=k;j++)
                {
                    if(f[i-1][j]<f[i][j])
                    {
                        f[i][j]=f[i-1][j];
                        sygx[i][j]=i-1;
                        sygy[i][j]=j;
                    }
                    if(j>=jz[i])
                    {
                        if(f[i][j-jz[i]]+i+1<f[i][j])
                        {
                            f[i][j]=f[i][j-jz[i]]+i+1;
                            sygx[i][j]=i;
                            sygy[i][j]=j-jz[i];
                        }
                        if(f[i][j-jz[i]]+i+1<g[i][j])
                        {
                            g[i][j]=f[i][j-jz[i]]+i+1;
                        }
                    }
                }
            }
            minn=1e9;
            for(long long i=n;i<=m;i++)
            {
                if(g[i][k]<minn)
                {
                    minn=g[i][k];
                    nowx=i;
                    nowy=k;
                }
            }
            if(minn==1e9)
            {
                cout<<"Impossible\n";
                continue;
            }
            ve.clear();
            ve.push_back(nowx);
            nowy-=jz[nowx];
            while(1)
            {
                if(nowx==0)
                {
                    break;
                }
                if(sygx[nowx][nowy]==nowx)
                {
                    ve.push_back(nowx);
                }
                int xx=nowx,yy=nowy;
                nowx=sygx[xx][yy];
                nowy=sygy[xx][yy];
            }
            for(int i=0;i<ve.size();i++)
            {
                int x=ve[i];
                for(int j=1;j<=x;j++)
                {
                    cout<<0;
                }
                if(i<ve.size()-1)
                {
                    cout<<1;
                }
                
            }
            cout<<endl;
        }
    }
}