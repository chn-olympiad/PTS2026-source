#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 998244353;

int qpow(int n,int k)
{
	int res=1;
	while(k)
	{
		if(k&1)res=res*n%MOD;
		n=n*n%MOD;
		k>>=1;
	}
	return res;
}

namespace solver
{
	void solvelevel(int m,vector<vector<int>>lenp,vector<int>&p,vector<int>&finallen)
	{
		int n=lenp.size();
		auto calc=[&](const vector<int>&tmp,int pnow)
		{
			int sum=0;
			for(auto x:tmp)sum+=x;
			sum%=MOD;
			int inv=qpow(sum,MOD-2);
			for(int i=0;i<n;i++)
			{
				p[i]+=tmp[i]*inv%MOD*pnow%MOD;
				if(p[i]>=MOD)p[i]-=MOD;
				finallen[tmp[i]+1]+=tmp[i]*inv%MOD*pnow%MOD;
				if(finallen[tmp[i]+1]>=MOD)finallen[tmp[i]+1]-=MOD;
			}
		};
		function<void(int,int,vector<int>&)> dfs=[&](int dep,int pnow,vector<int>&tmp)
		{
			if(dep==n)
			{
				calc(tmp,pnow);
				return ;
			}
			for(int i=1;i<=m;i++)
			{
				if(lenp[dep][i]==0)continue;
				tmp.push_back(i);
				dfs(dep+1,pnow*lenp[dep][i]%MOD,tmp);
				tmp.pop_back();
			}
		};
		
		vector<int>tmp;
		dfs(0,1,tmp);
	}
	void solve(int n)
	{
		vector<vector<int>>vec(n+1);
		for(int i=1;i<n;i++)
		{
			int x,y;
			cin>>x>>y;
			vec[x].push_back(y);
			vec[y].push_back(x);
		}
		vector<int>p(n+1);
		vector<vector<int>>lenp(n+1,vector<int>(n+1));
		function<void(int,int)>dfs1=[&](int now,int fa){
			vector<int>sonid;
			vector<vector<int>>lenpnow;
			for(auto to:vec[now])
			{
				if(to==fa)continue;
				dfs1(to,now);
				sonid.push_back(to);
				lenpnow.push_back(lenp[to]);
			}
			if(sonid.size()==0)
			{
				lenp[now][1]=1;
				return ;
			}
			vector<int>pnow(sonid.size());
			vector<int>lenpres(n+1);
			solvelevel(n,lenpnow,pnow,lenpres);
			for(int i=0;i<sonid.size();i++)
			{
//				cout<<pnow[i]<<"!!!\n";
				p[sonid[i]]=pnow[i];
			}
			for(int i=1;i<=n;i++)lenp[now][i]=lenpres[i];
		};
		dfs1(1,0);
//		for(int i=1;i<=n;i++)cout<<p[i]<<' ';
//		cout<<endl;
		int ans=0;
		function<void(int,int,int)>dfs=[&](int now,int fa,int res){
//			cout<<now<<' '<<res<<"!!!\n";
			ans+=res;
			if(ans>=MOD)ans-=MOD;
			for(auto to:vec[now])
			{
				if(to==fa)continue;
				dfs(to,now,(res+1+MOD-p[to])%MOD);
			}
		};
		dfs(1,0,0);
		cout<<ans<<endl;
	}
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		int n;
		cin>>n;
		if(n<=20)
		solver::solve(n);
		else cout<<0<<endl;
	}
}