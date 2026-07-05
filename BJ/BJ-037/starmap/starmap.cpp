#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

void init(int c,int t)
{

}

const int N=505;

bitset<N> a[N];
int du[N], dist[N], pre[N], res;

int calc(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    if(k%2==0)
    {
        if(k%4==2 || (n*(n-1)/2-m)%2==0)
            return n*(n-1)/2;
        else
        {
            a[1][2].flip(), a[2][1].flip();
            return n*(n-1)/2-1;
        }
    }
    else if(k%4==3)
    {
        memset(du,0,sizeof(du));
        for(int i=0;i<m;i++)
            du[u[i]]++, du[v[i]]++;

        int ans=0;
        vector<int> vec;
        for(int i=1;i<=n;i++)
            if((n-1-du[i])%2==0)
                ans += n-1;
            else
            {
                ans += n-2;
                vec.push_back(i);
            }

        for(int i=0;i<vec.size();i+=2)
            a[vec[i]][vec[i+1]].flip(), a[vec[i+1]][vec[i]].flip();
        return ans/2;
    }
    else
    {
        memset(du,0,sizeof(du));
        for(int i=0;i<m;i++)
            du[u[i]]++, du[v[i]]++;

        int ans=0;
        vector<int> vec;
        for(int i=1;i<=n;i++)
            if((n-1-du[i])%2==0)
                ans += n-1;
            else
            {
                ans += n-2;
                vec.push_back(i);
            }

        for(int i=0;i<vec.size();i+=2)
            a[vec[i]][vec[i+1]].flip(), a[vec[i+1]][vec[i]].flip();

        ans /= 2;
        if(ans%2==m%2)
            return ans;
        else if(ans==n*(n-1)/2)
        {
            a[1][2].flip(), a[1][3].flip(), a[2][3].flip(), a[3][2].flip(), a[3][1].flip(), a[2][1].flip();
            return ans-3;
        }
        else
        {
            int x;
            for(int i=1;i<=n;i++)
                if(i!=vec[0] && i!=vec[1])
                    x=i;

            a[vec[0]][vec[1]].flip(), a[vec[1]][vec[0]].flip();
            a[vec[0]][x].flip(), a[x][vec[0]].flip();
            a[vec[1]][x].flip(), a[x][vec[1]].flip();
            return ans-1;
        }
    }
}

void upd(vector<int> vec)
{
    bitset<N> F;
    for(auto x:vec)
        F[x]=1;

    for(auto x:vec)
    {
        F[x]=0;
        a[x] ^= F;
        F[x]=1;
    }

    invert(vec);
}

void dfs(int n,int needdeg,int k)
{
    if(needdeg==n-1)
        return;

    int cntno=pre[needdeg], cntyes=k-1-pre[needdeg];
    vector<int> vec;
    vec.push_back(n);
    for(int i=1;i<n;i++)
    {
        if(a[i][n])
        {
            if(cntyes)
                cntyes--, vec.push_back(i);
        }
        else
        {
            if(cntno)
                cntno--, vec.push_back(i);
        }

        if(!cntyes && !cntno)
            break;
    }
    upd(vec);
    dfs(n,needdeg+pre[needdeg]*2-k+1,k);
}

int q[N];
bool can[N][N];

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    vector<int> point;
    for(int i=1;i<=n;i++)
        point.push_back(i);

    for(int i=0;i<=n+1;i++)
        a[i].reset();

    for(int i=0;i<m;i++)
        a[u[i]][v[i]]=a[v[i]][u[i]]=1;

    report(calc(n,m,k,p,u,v));

    int yuann=n;
    while(n>k+2)
    {
        int needdeg=0;
        for(int i=1;i<n;i++)
            needdeg += a[i][n];

        memset(dist,0x3f,sizeof(dist));
        int l=1, r=0;
        q[++r]=n-1, dist[n-1]=0;
        while(l<=r)
        {
            int x=q[l++];
            for(int i=0;i<k;i++)
                if(i<=x && k-i<=n-x && dist[x-i*2+k-1]==0x3f3f3f3f)
                {
                    dist[x-i*2+k-1]=dist[x]+1, pre[x-i*2+k-1]=i, q[++r]=x-i*2+k-1;
                    if(q[r]==needdeg)
                        break;
                }
        }

        dfs(n,needdeg,k);
        n--;
    }

    for(int totedge=0;totedge<=1;totedge++)
    {
        for(int i=1;i<=n;i++)
        {
            int tot=0;
            for(int j=1;j<=n;j++)
                if(i!=j)
                {
                    tot ^= totedge;
                    if(!a[i][j])
                        tot ^= 1;
                }
            du[i]=tot;
        }

        int sum=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
            {
                can[i][j]=(a[i][j]^1^du[i]^du[j]^totedge);
                sum += can[i][j];
            }

        if(sum%2!=totedge)
            continue;

        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                if(can[i][j])
                {
                    vector<int> vec;
                    for(int k=1;k<=n;k++)
                        if(k!=i && k!=j)
                            vec.push_back(k);
                    invert(vec);
                }
        break;
    }
}