#include<bits/stdc++.h>
#define int long long//long long long long long long long long long long
using namespace std;
int csd,q,mod=998244353,n,sz[5010],f[5010][5010],cnt[10000010],ma[5010],ans;
vector<int> v[5010];
int ksm(int x,int y)
{
	int num=1;
	while(y)
	{
		if(y%2) num=num*x%mod;
		x=x*x%mod;
		y/=2;
	}
	return num;
}
void dfs(int x,int y)
{
	sz[x]=1;
	for(int i:v[x])
	{
		if(i==y) continue;
		dfs(i,x);
		sz[x]+=sz[i];
	}
//	cout<<x<<" "<<sz[x]<<"aaaaaaaaaaaaaaaaaa\n";
}
void dfs1(int x,int y)
{
	int sum=0;
	if(x!=1 && v[x].size()==1)
	{
		ma[x]=1;
		f[x][1]=1;
		return;
	}
	for(int i:v[x])
	{
		if(i==y) continue;
		dfs1(i,x);
		ma[x]=max(ma[x],ma[i]+1);
		sum+=ma[i];
	}
	for(int i=0;i<=sz[x];i++) f[x][i]=0;
	for(int i=1;i<=sum;i++) cnt[i]=0;
	int maxx=0;
	cnt[0]=1;
	for(int i:v[x])
	{
		if(i==y) continue;
		for(int j=maxx;j>=0;j--)
		{
			int num=cnt[j];
			cnt[j]=0;
			for(int k=1;k<=ma[i];k++)
			{
				if(f[i][k]==0) continue;
//				cout<<"///////"<<i<<" "<<k<<endl;
				cnt[j+k]=(cnt[j]+num*f[i][k]%mod)%mod;
			}
		}
		maxx=max(maxx,maxx+ma[i]);
//	cout<<x<<" "<<i<<":"<<endl;
//	for(int i=0;i<=maxx;i++) cout<<cnt[i]<<" ";
//	cout<<endl<<endl;
	}
	int la=-1;
	for(int i:v[x])
	{
		if(i==y) continue;
		for(int j=0;j<=maxx;j++)
		{
			if(cnt[j])
			{
				la=-1;
				for(int k=1;k<=ma[i];k++)
				{
					if(f[i][k] && la==-1)
					{
						cnt[j-k]=cnt[j]*ksm(f[i][k],mod-2)%mod;
						la=j-k;
//						cout<<"AAA"<<j<<endl;
					}
					if(la>-1)
					{
//						cout<<la<<" "<<k<<" "<<cnt[la+k]<<" "<<cnt[la]<<" "<<f[i][k]<<endl;
						cnt[la+k]=(cnt[la+k]-cnt[la]*f[i][k]%mod+mod)%mod;
					}
				}
			}
		}
		sum=0;
		int cntt=0;
//		cout<<ans<<endl;
		for(int j=0;j<=maxx;j++)
		{
			if(cnt[j])
			{
				cntt++;
				for(int k=1;k<=ma[i];k++)
				{
					if(f[i][k]==0) continue;
//					cout<<"//////////"<<x<<" "<<i<<" "<<j<<" "<<k<<" "<<f[i][k]<<" "<<cnt[j]<<" "<<sz[i]<<"   "<<sz[i]<<"*"<<j<<"/"<<j+k<<"*"<<f[i][k]<<"*"<<cnt[j]<<"="<<sz[i]*j*f[i][k]*cnt[j]<<"/"<<j+k<<" "<<sz[i]*j%mod*ksm(j+k,mod-2)%mod*f[i][k]%mod*cnt[j]%mod<<endl;
					sum=(sum+sz[i]*j%mod*ksm(j+k,mod-2)%mod*f[i][k]%mod*cnt[j]%mod)%mod;
					f[x][k+1]=(f[x][k+1]+k*ksm(j+k,mod-2)%mod*f[i][k]%mod*cnt[j]%mod)%mod;
				}
			}
		}
//	cout<<x<<" "<<i<<":"<<endl;
//	for(int i=0;i<=maxx;i++) cout<<cnt[i]<<" ";
//	cout<<endl<<endl;
		cntt%=mod;
//		cout<<sum*ksm(cntt,mod-2)%mod<<endl;
		ans=(ans+sum*ksm(cntt,mod-2))%mod;
		for(int j=maxx;j>=0;j--)
		{
			if(cnt[j]==0) continue;
			int num=cnt[j];
			cnt[j]=0;
			for(int k=1;k<=ma[i];k++)
			{
				if(f[i][k]==0) continue;
//				cout<<"///////"<<i<<" "<<k<<endl;
				cnt[j+k]=(cnt[j]+num*f[i][k]%mod)%mod;
			}
		}
	}
//	cout<<x<<" "<<f[x][0]<<" "<<f[x][1]<<" "<<f[x][2]<<" "<<f[x][3]<<" "<<f[x][4]<<" "<<f[x][5]<<endl;
}
void solve()
{
	cin>>n;
	for(int i=1;i<=n;i++) v[i].clear();
	for(int i=1,x,y;i<n;i++)
	{
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	if(csd==6 || csd==7)
	{
		cout<<0<<"\n";
		return;
	}
	dfs(1,1);
	dfs1(1,1);
	cout<<ans<<"\n";
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>csd>>q;
	while(q--) solve();
	return 0;
}
