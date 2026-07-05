#include<bits/stdc++.h>
#define N 100005
using namespace std; 
int n,s,t,ox,oy,r,core;
vector<int>G[N];
vector<int>::iterator it,it2;
int f1(int x,int y)
{
	if(x==core&&y!=core)return 2;
	if(x==core&&y==core)return 1;
	if(x!=core&&y==core)return 2;
	if(x!=core&&y!=core&&x!=y)return 3;
	return 1;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;cin>>c>>n;
	if(c!=1)
	{
		for(int i=1;i<n;i++)
		{
			int u,v;cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
	}
	else
	{
		int a,b,aa,bb;cin>>a>>b>>aa>>bb;
		if(a==aa||a==bb)core=a;
		if(b==aa||b==bb)core=b;
		for(int i=3;i<n;i++)cin>>a>>b;
	}
	int q;cin>>q;
	if(c==1)
	{
		//for(int i=1;i<=n;i++)if(G[i].size()==n-1)core=i;
		while(q--)
		{
			cin>>s>>t>>ox>>oy>>r;
			int cnt=0;
			vector<int>X,Y;
			if(!ox)X.push_back(s);
			else 
			{
				X.push_back(s),X.push_back(t);
				if(X[0]!=core&&X[1]!=core)X.push_back(core);
			}
			if(!oy)Y.push_back(t);
			else 
			{
				Y.push_back(s),Y.push_back(t);
				if(Y[0]!=core&&Y[1]!=core)Y.push_back(core);
			}
			//printf("%d %d %d %d %d:\n",s,t,ox,oy,r);
			for(it=X.begin();it!=X.end();it++)
			{
				for(it2=Y.begin();it2!=Y.end();it2++)
				{
					//printf("%d %d,f(x,y)=%d,cnt=%d\n",*it,*it2,f1(*it,*it2),cnt);
					if(f1(*it,*it2)<=r)cnt++;
				}
			}
			cout<<cnt<<endl;
		}
		return 0;
	}
	return 0;
}

