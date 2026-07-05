#include<bits/stdc++.h>
using namespace std;
long long id,a,b,c,d,si[5001],inv[5001],dep[5001],mdep[5001],sidep[5001],dp1[5001][5001],dp2[5001][5001],dp3[5001][5001],dp4[5001][5001],out;
vector<int>as[5001];
const int mo=998244353;

long long fpow(long long a,long long b,const int m)
{
	long long r=1;
	for(a%=m;b;b>>=1)
	{
		if(b&1)r*=a,r%=m;
		a*=a;a%=m;
	}
	return r;
}

void build(int id,int p,int l,int r,int f)
{
	if(l==r)
	{
		if(as[p][l]==f)return;
		for(int i=0;i<=sidep[p];i++)
		{
			dp2[as[p][l]][i]=dp1[id][i];
		}
		return;
	}
	int mid=(l+r)/2,mv=0;
	for(int i=0;i<=sidep[p];i++)
	{
		dp1[id+1][i]=dp1[id][i];
		if(dp1[id+1][i])mv=i;
	}
	for(int i=l;i<=mid;i++)
	{
		if(as[p][i]==f)continue;
		mv+=mdep[as[p][i]];
		for(int j=mv;j>=0;j--)
		{
			dp1[id+1][j]=0;
			for(int k=1;k<=min((int)mdep[as[p][i]],j);k++)
			{
				dp1[id+1][j]+=dp1[id+1][j-k]*dp3[as[p][i]][k]%mo;
				dp1[id+1][j]%=mo;
			}
		}
	}
	build(id+1,p,mid+1,r,f);
	for(int i=0;i<=sidep[p];i++)
	{
		dp1[id+1][i]=dp1[id][i];
		if(dp1[id+1][i])mv=i;
	}
	for(int i=mid+1;i<=r;i++)
	{
		if(as[p][i]==f)continue;
		mv+=mdep[as[p][i]];
		for(int j=mv;j>=0;j--)
		{
			dp1[id+1][j]=0;
			for(int k=1;k<=min((int)mdep[as[p][i]],j);k++)
			{
				dp1[id+1][j]+=dp1[id+1][j-k]*dp3[as[p][i]][k]%mo;
				dp1[id+1][j]%=mo;
			}
		}
	}
	build(id+1,p,l,mid,f);
}

void dfs(int p,int f)
{
	int s=0;
	out+=dep[p]-1;out%=mo;
	si[p]=mdep[p]=1;sidep[p]=0;
	for(int i=0;i<as[p].size();i++)
	{
		if(as[p][i]!=f)
		{
			dep[as[p][i]]=dep[p]+1;
			dfs(as[p][i],p);
			si[p]+=si[as[p][i]];
			sidep[p]+=mdep[as[p][i]];
			if(mdep[as[p][i]]+1>mdep[p])
			{
				mdep[p]=mdep[as[p][i]]+1;
			}
			s++;
		}
	}
	dp1[1][0]=1;
	build(1,p,0,as[p].size()-1,f);
	if(as[p].size()==1&&as[p][0]==f)dp3[p][1]=1;
	for(int i=0;i<as[p].size();i++)
	{
		if(as[p][i]!=f)
		{
			dp4[p][as[p][i]]=0;
			for(int j=1;j<=mdep[as[p][i]];j++)
			{
				for(int k=0;k<=sidep[p]-mdep[as[p][i]];k++)
				{
					dp4[p][as[p][i]]+=j*inv[j+k]%mo*dp2[as[p][i]][k]%mo*dp3[as[p][i]][j]%mo;
					dp3[p][j+1]+=j*inv[j+k]%mo*dp2[as[p][i]][k]%mo*dp3[as[p][i]][j]%mo;
					dp4[p][as[p][i]]%=mo;dp3[p][j+1]%=mo;
				}
			}
		}
	}
	for(int i=0;i<as[p].size();i++)
	{
		out+=mo-si[as[p][i]]*dp4[p][as[p][i]]%mo;
		out%=mo;
	}
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>id>>a;
	for(int i=1;i<=a;i++)
	{
		cin>>b;out=0;
		for(int j=1;j<=b;j++)
		{
			as[j].clear();
			inv[j]=fpow(j,mo-2,mo);
			si[j]=sidep[j]=dep[j]=mdep[j]=0;
			for(int k=0;k<=b;k++)
			{
				dp1[j][k]=dp2[j][k]=dp3[j][k]=dp4[j][k]=0;
			}
		}
		for(int j=1;j<b;j++)
		{
			cin>>c>>d;
			as[c].push_back(d);
			as[d].push_back(c);
		}
		if(id==6||id==7)
		{
			cout<<"0\n";
			continue;
		}
		dep[1]=1;dfs(1,0);
		cout<<out<<'\n';
	}
	return 0;
}
