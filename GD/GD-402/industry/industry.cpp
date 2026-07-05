#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
struct node
{
	int v,nxt;
}ed[200005];
int head[100005],tot;
void addedge(int u,int v)
{
	tot++;
	ed[tot].v=v;
	ed[tot].nxt=head[u];
	head[u]=tot;
}
int dep[100005];
int a[100005];
vector<int>ss[100005];
int fa[100005];
void dfs(int u,int fat)
{
//	cout<<" "<<u<<" "<<fat<<endl;
	dep[u]=1;
	fa[u]=fat;
	for(int i = head[u]; i; i=ed[i].nxt )
	{
		int v=ed[i].v;
		if(v==fat)continue;
		dfs(v,u);
		if(dep[u]<dep[v]+1)
		{
			dep[u]=dep[v]+1;
//			siz[u]=1;
		}
//		else if(dep[u]==dep[v]+1)
//		{
//			siz[u]++;
//		}
	}	
	
}
bool cmp(int p,int q)
{
	return dep[p]<dep[q];
}
bool cmp2(int p,int q)
{
	int szp=ss[p].size(),szq=ss[q].size();
	int mx=min(szp,szq);
	for(int k = 0; k < mx; k++ )
	{
		if(ss[p][k]!=ss[q][k])
		{
			return ss[p][k]<ss[q][k];
		}
	}
	return szp<szq;
}
bool check(int p,int q)
{
//	cout<<p<<" "<<q<<endl;
	int szp=ss[p].size(),szq=ss[q].size();
	int mx=min(szp,szq);
//	cout<<szp<<" "<<szq<<endl;
	for(int k = 0; k < mx; k++ )
	{
		if(ss[p][k]!=ss[q][k])
		{
			return 1;
		}
	}
	return (szp!=szq);
}
int pm[100005];
int s,t,ox,oy,r;
int n;
int ans;
void solve(int x)
{
//	cout<<x<<endl;
	dfs(x,0);
	sort(a+1,a+n+1,cmp);
	int la=1;
	int tot=0;
	for(int i = 1; i <= n; i++ )
	{
		pm[i]=1;
		ss[i].clear();
	}
	for(int j = 2; j <= n+1; j++ )
	{
		if(dep[a[j]]!=dep[a[j-1]])
		{
//					cout<<j<<" "<<a[j]<<endl;
			if(dep[a[j-1]]==1)
			{
				
				la=j;
				continue;
			}
			for(int lj = la; lj < j; lj++ )
			{
				for(int k = head[a[lj]]; k; k=ed[k].nxt )
				{
					int v = ed[k].v;
					if(v==fa[a[lj]])continue;
					ss[a[lj]].push_back(pm[v]);
//							cout<<a[lj]<<" "<<v<<" "<<pm[v]<<endl;
				}
				sort(ss[a[lj]].begin(),ss[a[lj]].end());
			}
			sort(a+la,a+j,cmp2);
//					cout<<la<<" "<<j<<" "<<a[la]<<endl;
			for(int k = la; k < j; k++ )
			{
				if(check(a[k-1],a[k]))
				{
					pm[a[k]]=pm[a[k-1]]+1;
				}
			}
			la=j;
		}
		
	}
	int kk=pm[a[n]];
	for(int i = 1; i <= n; i++ )
	{
		pm[i]=kk-pm[i]+1;
		
	}
//			cout<<endl;
	if(oy==0)
	{
		if(pm[t]<=r)
		{
			ans+=1;
		}
	}
	else
	{
		int kkk=t;
		while(kkk)
		{
			if(pm[kkk]<=r)
			{
				ans++;
			}
			if(kkk==s)break;
			kkk=fa[kkk];
		}
//		cout<<ans<<endl;
	}
}
int faa[100005];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c;
	cin>>c;
	
	cin>>n;
	for(int i = 1; i < n; i++ )
	{
		int u,v;
		cin>>u>>v;
		addedge(u,v);
		addedge(v,u);
	}
	int m;
	cin>>m;
	for(int i = 1; i <= n; i++ )
	{
		a[i]=i;
	}
	for(int i = 1; i <= m ; i++ )
	{
		
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0)
		{
			ans=0;
			solve(s);
			cout<<ans<<endl;
		}
		else
		{
			ans=0;
			solve(s);
			for(int j = 1; j <= n; j++ )
			{
				faa[j]=fa[j];
			}
			int kkk = t;
			while(kkk!=s)
			{
				solve(kkk);
				kkk=faa[kkk];
			}
			cout<<ans<<endl;
		}
	}
}
