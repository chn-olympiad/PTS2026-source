#include "starmap.h"
#include<vector>
using namespace std;
const int N=510;
int du[N];
bool bz[N][N],bzz;
void init(int c,int t){;}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
    if(k==2)
    {
        for(int i=1;i<=n;i++) du[i]=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=n;j++)
            {
                bz[i][j]=0;
            }
        }
        int len=u.size();
        for(int i=0;i<len;i++) bz[u[i]][v[i]]=bz[v[i]][u[i]]=1;
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                if(!bz[i][j])
                {
                    vector<int>tmp;
                    tmp.clear(),tmp.push_back(i),tmp.push_back(j);
                    invert(tmp);
                }
            }
        }
        return;
    }
    if(k==3)
    {
        for(int i=1;i<=n;i++) du[i]=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=n;j++)
            {
                bz[i][j]=0;
            }
        }
        for(int i:u) du[i]++;
        for(int i:v) du[i]++;
        int len=u.size();
        for(int i=0;i<len;i++) bz[u[i]][v[i]]=bz[v[i]][u[i]]=1;
        int nw=m;
        vector<int>tmp;
        vector<vector<int>>ans;
        ans.clear();
        bzz=1;
        while(bzz)
        {
            bzz=0;
            for(int i=1;i<=n;i++)
            {
                if(du[i]<n-2)
                {
                    bzz=1;
                    int w1=0,w2=0;
                    for(int j=1;j<=n;j++)
                    {
                        if(i==j) continue;
                        if(!bz[i][j])
                        {
                            if(!w1) w1=j;
                            else if(!w2) w2=j;
                            else break;
                        }
                    }
                    tmp.clear(),tmp.push_back(i),tmp.push_back(w1),tmp.push_back(w2);
                    ans.push_back(tmp);
                    bz[i][w1]^=1,bz[w1][i]^=1;
                    bz[i][w2]^=1,bz[w2][i]^=1;
                    du[i]+=2,du[w1]++,du[w2]++;
                    nw+=2;
                    if(bz[w1][w2]) du[w1]--,du[w2]--,nw--;
                    else du[w1]++,du[w2]++,nw++;
                    bz[w2][w1]^=1,bz[w1][w2]^=1;
                    break;
                }
            }
        }
        report(nw);
        for(auto i:ans)
			invert(i);
        return;
    }
    vector<int>tmp;
    vector<vector<int>>ans;
    ans.clear();
    bzz=1;
    while(bzz)
    {
        bzz=0;
        for(int i=0;i<(1<<n);i++)
        {
            int s=0;
            for(int j=0;j<n;j++) if(i&(1<<j)) s++;
            if(s!=k) continue;
            int s1=0;
            for(int j=1;j<=n;j++)
            {
                for(int k=j+1;k<=n;k++)
                {
                    if((i&(1<<(j-1)))&&(j&(1<<(k-1))))
                    {
                        if(bz[j][k]) s1++;
                        else s1--;
                    }
                }
            }
            if(s1>0)
            {
                for(int j=1;j<=n;j++)
                {
                    for(int k=j+1;k<=n;k++)
                    {
                        if((i&(1<<(j-1)))&&(j&(1<<(k-1))))
                        {
                            bz[j][k]^=1,bz[k][j]^=1;
                        }
                    }
                }
                tmp.clear();
                for(int j=1;j<=n;j++) if(i&(1<<(j-1))) tmp.push_back(j);
                ans.push_back(tmp);
                bzz=1;
                break;
            }
        }
    }
    int s=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=i+1;j<=n;j++) if(bz[i][j]) s++;
    }
    report(s);
    for(auto it:ans) invert(it);
}
