#include<bits/stdc++.h>
using namespace std;
long long c,t,o,n,m,a[20],b[20],anss,f[20],ll;
deque<long long>dq;
void dfs(long long xx)
{
	if(xx>o)
	{	
		if(!ll)return ;
		while(!dq.empty())dq.pop_front();
		for(long long i=1;i<=n;i++)dq.push_back(a[i]);

		for(long long i=1;i<=o;i++)
		{
			if(f[i] == 1)
			{
                long long x = dq.front(); dq.pop_front();
                long long y = dq.front(); dq.pop_front();
                dq.push_back(x ^ y);
            } 
            else if (f[i] == 2) {
                long long x = dq.back(); dq.pop_back();
                long long y = dq.back(); dq.pop_back();
                dq.push_front(x ^ y);
            } 
		}
		for(long long i=1;i<=m;i++)
		{
			long long x = dq.front(); dq.pop_front();
			
			if(x!=b[i])
			{
				return ;
			}
		}
			cout<<"Yes"<<endl;
			for(long long i=1;i<=o;i++)
			{
				cout<<f[i]<<" ";
			}
			cout<<endl;
			ll=0;
		return ;
	}
	f[xx]=1;
	dfs(xx+1);
	f[xx]=2;
	dfs(xx+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		//memset(f,0,sizeof(f));
		cin>>n>>m;
		o=n-m;
		ll=1;
		for(long long i=1;i<=n;i++)cin>>a[i];
		for(long long j=1;j<=m;j++)cin>>b[j];
		if(n>16)
		{
			long long ans=a[1],ans2=b[1];
			for(long long i=2;i<=n;i++)ans^=a[i];
			for(long long i=2;i<=m;i++)ans2^=b[i];
			//cout<<ans<<" "<<ans2<<endl;
			if(ans==ans2)
			{
				cout<<"Yes"<<endl;
				for(long long i=1;i<=o;i++)cout<<"1 ";
				cout<<endl;
			}
			else cout<<"No"<<endl;
			continue;
		}
		dfs(1);
		if(ll)cout<<"No"<<endl;
	}
}
