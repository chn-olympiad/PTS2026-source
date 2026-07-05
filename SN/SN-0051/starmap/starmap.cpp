#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

struct node
{
	int vul,u,v,w;
	node()
	{
		
	}
	node(int VUL,int X,int Y,int Z)
	{
		vul = VUL,u = X,v = Y,w = Z;
	}
	bool operator<(const node &other)const
	{
		return vul < other.vul;
	}
	bool operator==(const node &other)const 
	{
		return vul == other.vul && u == other.u && v == other.v & w == other.w;
	}
};

int C,stt[100000],top;
bool falg[510][510];
set<node> st;

void init(int c, int t)
{
	C = c;
    return;
}

inline void add(int n,int u,int v,int vul)
{
	if(u>v)
	{
		swap(u,v);
	}
	for(int w = 1;w<=n;w++)
	{
		if(w==u||w==v)
		{
			continue;
		}
		int U = u,V = v,W = w;
		if(U>W)
		{
			swap(U,W);
		}
		if(V>W)
		{
			swap(V,W);
		}
		int sum = (int)(falg[U][V]==1) + (int)(falg[U][W]==1) + (int)(falg[V][W]==1);
		st.erase(node(sum,U,V,W));
		falg[u][v] = (vul==1)?(1):(0);
		sum = (int)(falg[U][V]==1) + (int)(falg[U][W]==1) + (int)(falg[V][W]==1);
		falg[u][v] = (vul==1)?(0):(1);
		st.insert(node(sum,U,V,W));
	}
	falg[u][v] = (vul==1)?(1):(0);
}

inline int pc(int x)
{
	int cnt = 0;
	while(x)
	{
		cnt += (x & 1);
		x >>= 1;
	}
	return cnt;
}

inline int get(int vul,int n)
{
	int cnt = 0;
	for(int i = 0;i<n;i++)
	{
		for(int j = i+1;j<n;j++)
		{
			if(((vul>>i)&1)&&((vul>>j)&1))
			{
				cnt += falg[i+1][j+1];
			}
		}
	}
	return cnt;
}

inline vector<int> FIL(int vul,int n)
{
	vector<int> q;
	for(int i = 0;i<n;i++)
	{
		if((vul>>i)&1)
		{
			q.push_back(i+1);
			for(int j = i+1;j<n;j++)
			{
				if((vul>>j)&1)
				{
					falg[i+1][j+1] ^= 1;
				}
			}	
		}
	}
	return q;
}

//inline void report(int x)
//{
//	cout<<x<<endl;
//}
//
//inline void invert(vector<int> a)
//{
//	for(int i = 0;i<a.size();i++)
//	{
//		cout<<a[i]<<' ';
//	}
//	cout<<endl;
//}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	if(C==1||C==2||C==3||C==4)
	{
		for(int i = 0;i<m;i++)
		{
			falg[u[i]][v[i]] = 1;
		}
		for(int i = 0;i<(1ll<<n);i++)
		{
			if(pc(i)==k)
			{
				stt[++top] = i;
			}
		}
		int lim = k * (k - 1) / 2,cnt = 0;
		vector<vector<int> > ans;
		while(1)
		{
			bool f = 0;
			for(int i = 1;i<=top;i++)
			{
				if(2*get(stt[i],n)<lim)
				{
					ans.push_back(FIL(stt[i],n));
					f = 1;
					break;
				}
			}
			if(!f)
			{
				break;
			}
		}
		for(int i = 1;i<=n;i++)
		{
			for(int j = i + 1;j<=n;j++)
			{
				cnt += falg[i][j];
			}
		}
		report(cnt);
		for(int i = 0;i<ans.size();i++)
		{
			invert(ans[i]);
		}
		for(int i = 1;i<=n;i++)
		{
			for(int j = 1;j<=n;j++)
			{
				falg[i][j] = 0;
			}
		}
		top = 0,st.clear();
		return ;
	}
	else if(C==5||C==6||C==7)
	{
		for(int i = 1;i<=n;i++)
		{
			for(int j = i+1;j<=n;j++)
			{
				for(int k = j + 1;k<=n;k++)
				{
					st.insert(node(0,i,j,k));
				}
			}
		}
		for(int i = 0;i<m;i++)
		{
			add(n,u[i],v[i],1);
		}
		vector<node> ans;
		while(1)
		{
			set<node>::iterator it = st.begin();
			if(it->vul>=2)
			{
				break ;
			}
			ans.push_back(*it);
			int u = it->u,v = it->v,w = it->w;
			add(n,u,v,(falg[u][v]?-1:1));
			add(n,v,w,(falg[v][w]?-1:1));
			add(n,u,w,(falg[u][w]?-1:1));
		}
		int cnt = 0;
		for(int i = 1;i<=n;i++)
		{
			for(int j = i + 1;j<=n;j++)
			{
				cnt += falg[i][j];
			}
		}
		report(cnt);
		for(int i = 0;i<ans.size();i++)
		{
			vector<int> tmp;
			tmp.push_back(ans[i].u);
			invert(tmp);
		}
		for(int i = 1;i<=n;i++)
		{
			for(int j = 1;j<=n;j++)
			{
				falg[i][j] = 0;
			}
		}
		top = 0,st.clear();
		return ;
	}
	else
	{
		report(n*(n-1));
	}
	return ;
}

//int main()
//{
//	C = 5;
//	int n,m,k,p;
//	cin>>n>>m>>k>>p;
//	vector<int> u,v;
//	for(int i = 0;i<m;i++)
//	{
//		int U,V;
//		cin>>U>>V;
//		u.push_back(U),v.push_back(V);
//	}
//	starmap(n,m,k,p,u,v);
//}
