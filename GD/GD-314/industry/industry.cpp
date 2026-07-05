#include <bits/stdc++.h>
#define psb push_back

using namespace std;

const int N=100010;
int n,m;
int h[N],e[N<<1],ne[N<<1],idx;
void add(int u,int v) { e[idx]=v,ne[idx]=h[u],h[u]=idx++; }
int deg[N];

namespace Subtask1
{
	void work()
	{
		int rt;
		for (int i=1;i<=n;i++) if (deg[i]==n-1) rt=i; 
		
		auto fun = [&](int x,int y)
		{
			if (x==y) return 1;
			if (x==rt && y!=rt) return 2;
			if (x!=rt && y==rt) return 2;
			if (x!=rt && y!=rt) return 3;
		};

		int Q; cin >> Q;
		while (Q--)
		{
			int s,t,ox,oy,r;
			cin >> s >> t >> ox >> oy >> r;
			vector<int> sx, sy;
			if (!ox || s==t) sx.psb(s);
			else 
			{
				if (s==rt || t==rt) sx.psb(s),sx.psb(t);
				else sx.psb(s),sx.psb(rt),sx.psb(t);
			}
			if (!oy || s==t) sy.psb(t);
			else 
			{
				if (s==rt || t==rt) sy.psb(s),sy.psb(t);
				else sy.psb(s),sy.psb(rt),sy.psb(t);
			}
		
			int ans=0; 
			for (int x : sx)
				for (int y : sy)
					ans+=(fun(x,y)<=r);
			cout << ans << "\n";
		}
	}
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	int cid; cin >> cid;
	cin >> n; memset(h,-1,sizeof(h));
	for (int i=1;i<n;i++)
	{
		int u,v; cin >> u >> v;
		add(u,v), add(v,u);
		deg[u]++,deg[v]++;
	}
	
	if (cid==1) Subtask1::work();
	
	return 0;
}
