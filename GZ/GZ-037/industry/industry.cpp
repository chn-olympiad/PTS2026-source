//GZ-037 毕节七星关东辰实验学校 张碧昊 
#include<bits/stdc++.h>
#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long ll;
struct node
{
	ll val;
	ll pla;
}size[100000];
ll qx[1000000],qy[1000000];
ll n,m;
ll ans=0;
ll cnt[100000];
ll pa[100000];
ll e=1;
ll vis=0;
ll go[100000];
vector<ll> tree[100000];
bool cmp(node a,node b)
{
	return a.val>=b.val;
}
void dfs(ll x,ll fa,ll qwq)
{
	size[x].pla=x;
	size[x].val=1;
	for(int i=0;i<tree[x].size();i++)
	{
		ll v=tree[x][i];
		if(v==fa)continue;
		dfs(v,x,qwq);
		size[x].val+=size[v].val;

	}
	cnt[size[x].val]++;
	
	return ;
}
void find(ll s,ll t,ll x,ll fa)
{
	
	if(x==t&&go[x]==0)
	{
		pa[e]=x;
		e++;
		vis=1;
		go[x]=1;
		return;
	}
	for(int i=0;i<tree[x].size();i++)
	{
		ll v=tree[x][i];
		if(v==fa)continue;
		if(vis==0)
		find(s,t,v,x);
		else
		break;
	}
	if(vis==1&&go[x]==0)
	{
		pa[e]=x;
		e++;
		go[x]=1;
		return;
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	cin>>n;
	for(int i=1;i<=n-1;i++)
	{
		ll u,v;
		cin>>u>>v;
		tree[u].push_back(v);
		tree[v].push_back(u);

	}
	for(int i=1;i<=n;i++)
	{
		
		qy[i]=i*17;
	}
	for(int i=1;i<=n;i++)
	{
		memset(cnt,0,sizeof(cnt));
		dfs(i,0,i);
		
		sort(size+1,size+1+n,cmp);
		
		for(int j=1;j<=n;j++)
		{
			if(cnt[size[j].val]==1)
			{
				qx[i*43+(size[j].pla*13)]=qy[size[j].pla]+j;
			
			}
			else
			{
				for(int k=j;k<=j+cnt[size[j].val]-1;k++)
				{
					qx[i*43+(size[k].pla*13)]=qy[size[k].pla]+j;
				
					
				}
				j=j+cnt[size[j].val]-1;
				
			}
			
			
		}
	}
	cin>>m;
	ll s,t,ox,oy,r;
	for(int qw=1;qw<=m;qw++)
	{
		memset(go,0,sizeof(go));
		e=1;
		vis=0;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0)
		{
			if(qx[s*43+(t*13)]-qy[t]<=r)
			cout<<1<<endl;
			else
			cout<<0<<endl;
			continue;
		}
		find(s,t,s,s);
	
		if(ox!=0&&oy!=0)
		{
			for(int i=1;i<=e-1;i++)
			{
				for(int j=1;j<=e-1;j++)
				{
					if(qx[pa[i]*43+(pa[j]*13)]-qy[pa[j]]<=r)
					{
						ans++;
					}
				}
			}
			cout<<ans<<endl;
			ans=0;
		}
		if(ox==0&&oy!=0)
		{
			for(int i=1;i<=e-1;i++)
			{
			
				if(qx[s*43+(pa[i]*13)]-qy[pa[i]]<=r)
				{
					ans++;
				}
			}
			cout<<ans<<endl;
			ans=0;
		}
		if(ox!=0&&oy==0)
		{
			for(int i=1;i<=e-1;i++)
			{
				
				if(qx[pa[i]*43+(t*13)]-qy[t]<=r)
				{
					ans++;
				}
			}
			cout<<ans<<endl;
			ans=0;
		}
	}
	return 0;
}
