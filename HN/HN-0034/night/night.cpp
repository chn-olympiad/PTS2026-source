#include<bits/stdc++.h>
using namespace std;
const int N=55;
int c,t,n,m,a[N],b[N],dp[N][N],sum[N],pre[N][N];
int get(int l,int r)
{
    return sum[r]^sum[l-1];
}
int culc(int x)
{
    x%=3;
    x+=3;
    x%=3;
    return x;
}
bool check(int l,int r,int l1,int r1)
{
    for(int i=0;i<=r-l;i++)
    {
        if(b[l1+i]!=a[l+i])
        return 0;
    }
    return 1;
}
void solve(int l,int r,int typ)
{
    if(l+r==1)
    return;
    if(l>=2&&culc(l-2-(r+1))==typ)
    {
        cout<<1<<" ";
        solve(l-2,r+1,typ);
    }
    else
    {
        cout<<2<<" ";
        solve(l+1,r-2,typ);
    }
    return;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    int id=0;
    while(t--)
    {
        id++;
        rrr=id;
        cin>>n>>m;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            sum[i]=sum[i-1]^a[i];
        }
        for(int i=1;i<=m;i++)
        {
            cin>>b[i];
        }
        bool flag=0;
        for(int i=0;i<=n;i++)
        {
            for(int j=i+1;j<=n+1;j++)
            {
                if(flag==1)
                break;
                if(i==0&&j==n+1)
                continue;
                int l=i+1,r=j-1;
                if(r-l+1<m-1)
                {
                    continue;
                }
                int num1=l-1,num2=n-r;
                int us=culc(num1-num2);
                int val=get(1,l-1)^get(r+1,n);
                if(us==0)
                continue;
                if(us==1)//left
                {
                    for(int k=1;k<=m;k++)
                    {
                        if(b[k]==val)
                        {
                            //onlyleft
                            memset(dp,0,sizeof(dp));
                            dp[k][r+1]=1;
                            for(int h=k-1;h>=1;h--)
                            {
                                for(int z=r;z>=l;z--)
                                {
                                    for(int from=z+1;from<=r+1;from++)
                                    {
                                        if(culc(z-from)==1&&get(z,from-1)==b[h])
                                        {
                                            dp[h][z]|=dp[h+1][from];
                                            if(dp[h+1][from]==1)
                                            pre[h][z]=from;
                                        }
                                        
                                    }
                                }
                            }
                            for(int z=l;z<=r+1;z++)
                            {
                                if(dp[1][z]==1)
                                {
                                    if(m==k)
                                    {
                                        if(z==l)
                                        {
                                            flag=1;
                                            cout<<"Yes"<<'\n';
                                            solve(num1,num2,1);
                                            vector<int>vec;
                                            int nw=z;
                                            for(int us=1;us<k;us++)
                                            {
                                                int cc=pre[us][nw]-nw;
                                                nw=pre[us][nw];
                                                vec.push_back(cc);
                                            }
                                            reverse(vec.begin(),vec.end());
                                            for(int i=0;i<vec.size();i++)
                                            {
                                                solve(0,vec[i],1);
                                            }
                                            cout<<'\n';
                                            break;
                                        }
                                        continue;
                                    }
                                    if((z-l)==(m-k))
                                    {
                                        if(check(l,z-1,k+1,m)==1)
                                        {
                                            flag=1;
                                            cout<<"Yes"<<'\n';
                                            solve(num1,num2,1);
                                            vector<int>vec;
                                            int nw=z;
                                            for(int us=1;us<k;us++)
                                            {
                                                int cc=pre[us][nw]-nw;
                                                nw=pre[us][nw];
                                                vec.push_back(cc);
                                            }
                                            reverse(vec.begin(),vec.end());
                                            for(int i=0;i<vec.size();i++)
                                            {
                                                solve(0,vec[i],1);
                                            }
                                            cout<<'\n';
                                            break;
                                        }
                                    }
                                    else if((z-1-l+1)>(m-k))
                                    {
                                        if(check(l,(l+m-k-2),k+1,m-1)==1&&get(l+m-k-1,z-1)==b[m]&&culc(-(z-l-m+k+1))==2)
                                        {
                                            flag=1;
                                            cout<<"Yes"<<'\n';
                                            solve(num1,num2,1);
                                            vector<int>vec;
                                            int nw=z;
                                            for(int us=1;us<k;us++)
                                            {
                                                int cc=pre[us][nw]-nw;
                                                nw=pre[us][nw];
                                                vec.push_back(cc);
                                            }
                                            reverse(vec.begin(),vec.end());
                                            for(int i=0;i<vec.size();i++)
                                            {
                                                solve(0,vec[i],1);
                                            }
                                            solve(0,z-1-(l+m-k-1)+1,2);
                                            cout<<'\n';
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if(us==2)//right
                {
                    for(int k=1;k<=m;k++)
                    {
                        if(b[k]==val)
                        {
                            //onlyright
                            memset(dp,0,sizeof(dp));
                            dp[k][l-1]=1;
                            for(int h=k+1;h<=m;h++)
                            {
                                for(int z=l;z<=r;z++)
                                {
                                    for(int from=z-1;from>=l-1;from--)
                                    {
                                        if(culc(z-from)==2&&get(from+1,z)==b[h])
                                        {
                                            dp[h][z]|=dp[h-1][from];
                                            if(dp[h-1][from]==1)
                                            pre[h][z]=from;
                                        }
                                    }
                                }
                            }
                            for(int z=l-1;z<=r;z++)
                            {
                                if(dp[m][z]==1)
                                {
                                    if(1==k)
                                    {
                                        if(z==r)
                                        {
                                            flag=1;
                                            cout<<"Yes"<<'\n';
                                            solve(num1,num2,2);
                                            vector<int>vec;
                                            int nw=z;
                                            for(int us=m;us>k;us--)
                                            {
                                                int cc=nw-pre[us][nw];
                                                nw=pre[us][nw];
                                                vec.push_back(cc);
                                            }
                                            reverse(vec.begin(),vec.end());
                                            for(int i=0;i<vec.size();i++)
                                            {
                                                solve(vec[i],0,2);
                                            }
                                            cout<<'\n';
                                            break;
                                        }
                                        continue;
                                    }
                                    if((r-z)==(k-1))
                                    {
                                        if(check(z+1,r,1,k-1)==1)
                                        {
                                            flag=1;
                                            cout<<"Yes"<<'\n';
                                            solve(num1,num2,2);
                                            vector<int>vec;
                                            int nw=z;
                                            for(int us=m;us>k;us--)
                                            {
                                                int cc=nw-pre[us][nw];
                                                nw=pre[us][nw];
                                                vec.push_back(cc);
                                            }
                                            reverse(vec.begin(),vec.end());
                                            for(int i=0;i<vec.size();i++)
                                            {
                                                solve(vec[i],0,2);
                                            }
                                            cout<<'\n';
                                            break;
                                        }
                                    }
                                    else if((r-z)>(k-1))
                                    {
                                        if(check(r-(k-2)+1,r,2,k-1)==1&&get(z+1,r-(k-2))==b[1]&&culc(r-(k-2)-z)==1)
                                        {
                                            flag=1;
                                            cout<<"Yes"<<'\n';
                                            solve(num1,num2,2);
                                            vector<int>vec;
                                            int nw=z;
                                            for(int us=m;us>k;us--)
                                            {
                                                int cc=nw-pre[us][nw];
                                                nw=pre[us][nw];
                                                vec.push_back(cc);
                                            }
                                            reverse(vec.begin(),vec.end());
                                            for(int i=0;i<vec.size();i++)
                                            {
                                                solve(vec[i],0,2);
                                            }
                                            solve(r-(k-2)-(z+1)+1,0,1);
                                            cout<<'\n';
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if(flag==0)
        {
            cout<<"No"<<'\n';
        }
    }
    return 0;
}