#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t)
{
    return;
}
int cnt[505];
bool cmp(int x,int y){return cnt[x]>cnt[y];}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v)
{
	if(k==3)
	{
		const int N=505;
		bool G[N][N];
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				G[i][j]=0;
		for(int i=0;i<m;i++)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
	    vector<vector<int>> ans;
		for(int i=1;i<=n;i++)
	    {
	    	for(int j=i+1;j<n;j++)
	    	{
	    		if(!G[i][j])
	    		{
	    			ans.push_back({i,j,n});
	    			G[i][j]=G[j][i]=1;
	    			G[i][n]^=1,G[n][i]^=1,G[j][n]^=1,G[n][j]^=1;
				}
			}
		}
		vector<int> vc;
		for(int i=1;i<n;i++)
		{
			if(!G[i][n])vc.push_back(i);
		}
		for(int i=0;i+1<vc.size();i+=2)
		{
			ans.push_back({vc[i],vc[i+1],n});
			G[vc[i]][vc[i+1]]^=1,G[vc[i+1]][vc[i]]^=1;
			G[vc[i]][n]^=1,G[n][vc[i]]^=1;
			G[vc[i+1]][n]^=1,G[n][vc[i+1]]^=1;
		}
		int ANS=0;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(G[i][j])ANS++;
		report(ANS);
		for(int i=0;i<ans.size();i++)invert(ans[i]);
	}
/*	else if(n<=18)
	{
		const int N=505;
		bool G[N][N];
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				G[i][j]=0;
		for(int i=0;i<m;i++)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
		vector<vector<int>> vc;
		int U=(1<<n);
		for(int S=0;S<=U;S++)
		{
			int cnt=0;
			for(int i=1;i<=n;i++)
				if(S&(1<<(i-1)))cnt++;
			if(cnt==k)
			{
				vector<int> now;
				for(int i=1;i<=n;i++)
					if(S&(1<<(i-1)))now.push_back(i);
				vc.push_back(now);
			}
		}
		srand(time(0));
		int ans=0;
		vector<vector<int>> ANS;
		for(int i=1;i<=((n<=8)?10000:100);i++)
		{
			random_shuffle(vc.begin(),vc.end());
			int now=0;
			vector<vector<int>> NOW;
			for(int j=1;j<=n;j++)
				for(int k=j+1;k<=n;k++)
					if(G[j][k])now++;
			for(int j=1;j<=min(p,(int)vc.size()-1);j++)
			{
				if(ans<now)ans=now,ANS=NOW;
				for(auto x:vc[j])
				{
					for(auto y:vc[j])
					{
						if(x<y)continue;
						if(G[x][y])now--;
						else now++;
						G[x][y]^=1,G[y][x]^=1;
					}
				}
				NOW.push_back(vc[j]);
			}
		}
		report(ans);
		for(int i=0;i<ANS.size();i++)invert(ANS[i]);
	}*/
	else
	{
		const int N=505;
		bool G[N][N];
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				G[i][j]=0;
		for(int i=0;i<m;i++)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
	    vector<vector<int>> ans;
	    int op=0;
		for(int i=1;i<=n;i++)
	    {
	    	for(int j=i+1;j+k-2<=n;j++)
	    	{
	    		if(!G[i][j])
	    		{
	    			vector<int> now;
	    			now.push_back(i),now.push_back(j);
	    			for(int l=n-k+3;l<=n;l++)now.push_back(l);
	    			ans.push_back(now);
	    			op^=1;
	    			G[i][j]^=1,G[j][i]^=1;
	    			for(int l=n-k+3;l<=n;l++)G[i][l]^=1,G[l][i]^=1,G[l][j]^=1,G[j][l]^=1;
				}
			}
		}
		if(op)
		{
			for(int i=n-k+3;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					G[i][j]^=1,G[j][i]^=1;
		}
		op=0;
		for(int i=k-1;i<=n;i++)
	    {
	    	for(int j=i+1;j<=n;j++)
	    	{
	    		if(!G[i][j])
	    		{
	    			vector<int> now;
	    			now.push_back(i),now.push_back(j);
	    			for(int l=1;l<=k-2;l++)now.push_back(l);
	    			ans.push_back(now);
	    			op^=1;
	    			G[i][j]^=1,G[j][i]^=1;
	    			for(int l=1;l<=k-2;l++)G[i][l]^=1,G[l][i]^=1,G[l][j]^=1,G[j][l]^=1;
				}
			}
		}
		vector<int> vc;
		for(int i=k-1;i<=n;i++)
		{
			cnt[i]=0;
			for(int j=1;j<=k-2;j++)
			{
				if(!G[i][j])cnt[i]++;
				else cnt[i]--;
			}
			if(cnt[i]>0)vc.push_back(i);
		}
		sort(vc.begin(),vc.end(),cmp);
		for(int i=0;i+1<vc.size();i+=2)
		{
			vector<int> now;
	    	now.push_back(vc[i]),now.push_back(vc[i+1]);
	    	for(int l=1;l<=k-2;l++)now.push_back(l);
	   		ans.push_back(now);
	    	op^=1;
	    	G[vc[i]][vc[i+1]]^=1,G[vc[i+1]][vc[i]]^=1;
	    	for(int l=1;l<=k-2;l++)G[vc[i]][l]^=1,G[l][vc[i]]^=1,G[l][vc[i+1]]^=1,G[vc[i+1]][l]^=1;
		}
		if(op)
		{
			for(int i=1;i<=k-2;i++)
				for(int j=i+1;j<=k-2;j++)
					G[i][j]^=1,G[j][i]^=1;
		}
		int CNT;
		for(int i=1;i<=k-2;i++)
			for(int j=i+1;j<=k-2;j++)
				if(!G[i][j])CNT++;
				else CNT--;
		int x=n,y=n-1;;
		if(vc.size()>=1)x=vc[vc.size()-1];
		if(vc.size()>=2)y=vc[vc.size()-2];
		
		int w=0;
		if(G[x][y])w--;
		else w++;
		for(int i=1;i<=k-2;i++)
			if(G[x][i])w--;
			else w++;
		for(int i=1;i<=k-2;i++)
			if(G[y][i])w--;
			else w++;
		w+=CNT;
		if(w>0)
		{
			vector<int> now;
	    	now.push_back(x),now.push_back(y);
	    	for(int l=1;l<=k-2;l++)now.push_back(l);
	   		ans.push_back(now);
	    	G[x][y]^=1,G[x][y]^=1;
	    	for(int l=1;l<=k-2;l++)G[x][l]^=1,G[l][x]^=1,G[l][y]^=1,G[y][l]^=1;
	    	for(int l=1;l<=k-2;l++)
	    		for(int i=l+1;i<=k-2;i++)
	    			G[l][i]^=1,G[i][l]^=1;
		}
		int ANS=0;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(G[i][j])ANS++;
		report(ANS);
		for(int i=0;i<ans.size();i++)invert(ans[i]);
	}
}
