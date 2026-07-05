#include "starmap.h"
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<math.h>
using namespace std;
const int NR=5e2+5;
int CC;
void init(int CCCC, int t) {
	CC=CCCC;
    return;
}
namespace sol3
{
	int in[NR];
	bool fl[NR][NR];
	void solve(int n, int m, int k, int p, vector<int> &u,vector<int> &v)
	{
		memset(fl,0,sizeof(fl));
		for(int i=1;i<=n;++i) in[i]=n-1;
		for(int i=0;i<m;++i)
		{
			--in[u[i]],--in[v[i]];
			fl[u[i]][v[i]]=fl[v[i]][u[i]]=1;
		}
		int ct=0;
		int lst;
		for(int i=1;i<=n;++i)
		{
			if(in[i]%2)
			{
				++ct;
				if(ct%2==0) fl[lst][i]^=1,fl[i][lst]^=1;
				lst=i;
			}
		}
		report(n*(n-1)/2-ct/2);
		//printf("%d\n",ct);
		for(int i=1;i<=n-2;++i)
		{
			int lst=-1;
			for(int j=i+1;j<=n;++j)
			{
				if(!fl[i][j])
				{
					if(lst==-1) lst=j;
					else invert(vector<int>{i,lst,j}),fl[i][j]=fl[j][i]=fl[i][lst]=fl[lst][i]=1,fl[lst][j]^=1,fl[j][lst]^=1,lst=-1;
				}
			}
		}
	}
}
namespace sol1
{
	bool fl[NR][NR];
	int p[NR];
	bool cz[(1<<18)+5];
	bool ans2[(1<<18)+5];
	void solve(int n, int m, int k, int P, vector<int> &u,vector<int> &v)
	{
		memset(fl,0,sizeof(fl));
		memset(cz,0,sizeof(cz));
		memset(ans2,0,sizeof(ans2));
		for(int i=0;i<m;++i)
		{
			fl[u[i]][v[i]]=fl[v[i]][u[i]]=1;
		}
		int res=m;
		int ans=m;
		for(int i=1;i<=n;++i) p[i]=i;
		for(int T=1;T<=10000000;++T)
		{
			for(int i=n;i>=1;--i) swap(p[i],p[rand()%i+1]);
			int cha=0;
			for(int i=1;i<=k;++i)
				for(int j=i+1;j<=k;++j)
				{
					int x=p[i],y=p[j];
					if(fl[x][y]) --cha;
					else ++cha;
				}
			if(cha>0||pow(1.5,cha)>=(double)rand()/2147483647)
			{
				res+=cha;
				for(int i=1;i<=k;++i)
					for(int j=i+1;j<=k;++j)
					{
						int x=p[i],y=p[j];
						fl[x][y]^=1,fl[y][x]^=1;
					}
				int s=0;
				for(int i=1;i<=k;++i) s+=(1<<p[i]-1);
				cz[s]^=1;
			if(res>ans)
			{
				//printf("%d %d\n",res,T);
				ans=res;
				for(int i=0;i<(1<<n);++i) ans2[i]=cz[i];
			}
				//printf("%d\n",s);
			}
			//printf("%d %d\n",res,ans);
		}
		report(ans);
		int ctt=0;
		for(int i=0;i<(1<<n);++i) if(ans2[i])
		{
			vector<int> ve;
			for(int j=0;j<n;++j) if(i>>j&1) ve.push_back(j+1);
			//printf("%d\n",ve.size());
			//for(int j=0;j<ve.size();++j) printf("%d ",ve[j]);
			//puts("");
			++ctt;
			if(ctt>P) break;
			invert(ve);
		}
		
	}
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
   if(k==3)
   //if(0)
    {
    	//printf("%d\n",n);
    	sol3::solve(n,m,k,p,u,v);
    	return;
    }
    sol1::solve(n,m,k,p,u,v);
}