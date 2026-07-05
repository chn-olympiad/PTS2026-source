#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+100;
int c,n,m;
int s,t,ox,oy,r;
int root;
int bin[N];
struct node
{
	int u,v;
}edge[N];
int ran(int aa,int bb)
{
	if(aa != root)
	{
		if(bb == aa)
		{
			return 1;
		}
		else if(bb == root)
		{
			return 2;
		}
		else 
		{
			return 3;
		}
	}
	else
	{
		if(bb == aa)
		{
			return 1;
		}
		else 
		{
			return 2;
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> c;
	cin >> n;
	for(int i = 1;i < n;i++)
	{
		cin >> edge[i].u >> edge[i].v;
		bin[edge[i].u]++;
		bin[edge[i].v]++;
	}
	for(int i = 1;i <= n;i++)
	{
		if(bin[i] == n-1)
		{
			root = i;
			break;
		}
	}
	cin >> m;
	for(int i = 1;i <= m;i++)
	{
		cin >> s >> t >> ox >> oy >> r;
		if(c == 1)
		{
			int res = 0;
			if(ox == 0)
			{
				if(oy == 0)
				{
					if(ran(s,t) <= r)
					{
						cout << 1 << '\n';
					}
					else 
					{
						cout << 0 << '\n';
					}
				}
				else
				{
					if(s == root)
					{
						if(ran(s,s) <= r) res++;
						if(ran(s,t) <= r) res++;
					}
					else
					{
						if(ran(s,s) <= r) res++;
						if(ran(s,root) <= r) res++;
						if(ran(s,t) <= r) res++;
					}
					cout << res << '\n';
				}
			} 
			else
			{
				if(oy == 0)
				{
					if(t == root)
					{
						if(ran(s,t) <= r) res++;
						if(ran(t,t) <= r) res++;
					}
					else
					{
						if(ran(s,t) <= r) res++;
						if(ran(t,t) <= r) res++;
						if(ran(root,t) <= r) res++;
					}
					cout << res << '\n';
				}
				else
				{
					if(s == root && t == root)
					{
						if(ran(root,root) <= r) res++;
					}
					else if(s == root)
					{
						if(ran(t,t) <= r) res++;
						if(ran(t,root) <= r) res++;
						if(ran(root,root) <= r) res++;
						if(ran(root,t) <= r) res++;
					}
					else if(t == root)
					{
						if(ran(s,s) <= r) res++;
						if(ran(s,root) <= r) res++;
						if(ran(root,root) <= r) res++;
						if(ran(root,s) <= r) res++;
					}
					else
					{
						if(ran(s,s) <= r) res++;
						if(ran(t,t) <= r) res++;
						if(ran(s,t) <= r) res++;
						if(ran(s,root) <= r) res++;
						if(ran(t,s) <= r) res++;
						if(ran(t,root) <= r) res++;
						if(ran(root,root) <= r) res++;
						if(ran(root,s) <= r) res++;
						if(ran(root,t) <= r) res++;
					}
					cout << res << '\n';
				}
			}
		}
		if(c == 2)
		{
			if(ox == oy && ox == 0)
			{
				if(s == t) cout << 1 << '\n';
				else cout << 0 << '\n';
			}
			else if(ox == 0 && oy == 1)
			{
				cout << 1 << '\n';
			}
			else if(ox == 1 && oy == 0)
			{
				cout << 1 << '\n';
			}
			else
			{
				if(s == t) cout << 1 << '\n';
				else if(s == root || t == root) cout << 2 << '\n';
				else cout << 3 << '\n';
			}
		}
	}
	return 0;
}
/*
2
3
1 2
2 3
6
1 2 1 1 1
1 3 1 1 1
2 3 1 1 1
2 1 1 1 1
3 1 1 1 1
3 2 1 1 1
*/
