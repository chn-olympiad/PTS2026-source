#include<bits/stdc++.h>
using namespace std;
int c,n,u[100100],v[100100],m,s,t,ox,oy,rr,x,ans,num[100100],b[100100],l,r,f[100100][20],dep[100100],d[25],e,maxx;
bool use[100100];
vector<int> a[100100];
int rat(int a,int b)
{
	if(a==x)
	{
		if(b==x)
			return 1;
		else
			return 2;
	}
	else
	{
		if(b==a)
			return 1;
		else if(b==x)
			return 2;
		else
			return 3;
	}
}
void bfs()
{
	l=0;r=1;b[1]=1;
	while(l<r)
	{
		l++;
		for(int i=0;i<num[b[l]];i++)
		{
			if(a[b[l]][i]!=f[b[l]][0])
			{
				dep[a[b[l]][i]]=dep[b[l]]+1;
				f[a[b[l]][i]][0]=b[l];
				r++;
				b[r]=a[b[l]][i];
			}
		}
	}
	maxx=dep[b[r]];
}
int dis(int a,int b)
{
	int re=1,re1=0,k;
	if(dep[a]<dep[b])
		swap(a,b);
	if(dep[a]>dep[b])
	{
		k=dep[a]-dep[b];
		for(int i=e;i>=0;i--)
			if(k>=d[i])
			{
				re+=d[i];
				a=f[a][i];
				k-=d[i];
			}
	}
	if(a==b)
		return re;
	k=e;
	while(k>=0)
	{
		if(f[a][k]!=f[b][k])
		{
			re1+=d[k];
			a=f[a][k];
			b=f[b][k];
		}
		k--;
	}
	re1++;
	return re+2*re1;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		cin>>u[i]>>v[i];
	}
	if(c==1)
	{
		for(int i=1;i<n;i++)
		{
			if(use[u[i]])
			{
				x=u[i];
				break;
			}
			if(use[v[i]])
			{
				x=v[i];
				break;
			}
			use[u[i]]=1;
			use[v[i]]=1;
		}
	}
	if(c==2)
	{
		for(int i=1;i<n;i++)
		{
			num[u[i]]++;
			num[v[i]]++;
			a[u[i]].push_back(v[i]);
			a[v[i]].push_back(u[i]);
		}
		bfs();
		d[0]=1;
		for(int i=1;i<=20;i++)
		{
			d[i]=d[i-1]*2;
			if(d[i]>maxx)
			{
				e=i-1;
				break;
			}
		}
		for(int i=1;i<=e;i++)
			for(int j=1;j<=n;j++)
				f[j][i]=f[f[j][i-1]][i-1];
	}
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		cin>>s>>t>>ox>>oy>>rr;
		if(c==1)
		{
			ans=0;
			if((ox==0&&oy==0)||s==t)
			{
				if(rat(s,t)<=rr)
					ans++;
			}
			else if(ox==0&&oy==1)
			{
				if(rat(s,s)<=rr)
					ans++;
				if(rat(s,t)<=rr)
					ans++;
				if(s!=x&&t!=x)
					if(rat(s,x)<=rr)
						ans++;
			}
			else if(ox==1&&oy==0)
			{
				if(rat(s,t)<=rr)
					ans++;
				if(rat(t,t)<=rr)
					ans++;
				if(s!=x&&t!=x)
					if(rat(x,t)<=rr)
						ans++;
			}
			else
			{
				if(s==t)
				{
					if(rat(s,t)<=rr)
						ans++;
				}
				else if(s==x||t==x)
				{
					if(rat(s,t)<=rr)
						ans++;
					if(rat(t,t)<=rr)
						ans++;
					if(rat(s,s)<=rr)
						ans++;
					if(rat(t,s)<=rr)
						ans++;
				}
				else
				{
					if(rat(s,t)<=rr)
						ans++;
					if(rat(t,t)<=rr)
						ans++;
					if(rat(s,s)<=rr)
						ans++;
					if(rat(t,s)<=rr)
						ans++;
					if(rat(s,x)<=rr)
						ans++;
					if(rat(t,x)<=rr)
						ans++;
					if(rat(x,x)<=rr)
						ans++;
					if(rat(x,s)<=rr)
						ans++;
					if(rat(x,t)<=rr)
						ans++;
				}
			}
			cout<<ans<<endl;
		}
		if(c==2)
		{
			if(ox==0||oy==0)
				cout<<1<<endl;
			else
				cout<<dis(s,t)<<endl;
		}
	}
	return 0;
}
