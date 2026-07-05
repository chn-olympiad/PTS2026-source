#include<bits/stdc++.h>
using namespace std;
int c,n,m,root,tot,ans[100005];
stack<int> sta;
vector<int> g[100005];
string s[100005];
struct node{
	string key;
	int pri,ch[2],sz;
}t[200005];
int newnode(string key)
{
	int now;
	if(sta.empty()) now = ++tot;
	else
	{
		now = sta.top();
		sta.pop();
	}
	t[now].key = key;
	t[now].pri = rand();
	t[now].ch[0] = t[now].ch[1] = 0;
	t[now].sz = 1;
	return now;
}
void push_up(int p)
{
	t[p].sz = t[t[p].ch[0]].sz + t[t[p].ch[1]].sz + 1;
}
void split1(int p,string x,int &l,int &r)
{
	if(!p)
	{
		 l = r = 0;
		 return;
	}
	if(t[p].key < x) l = p,split1(t[p].ch[1],x,t[p].ch[1],r);
	else r = p,split1(t[p].ch[0],x,l,t[p].ch[0]);
	push_up(p);
}
void split2(int p,string x,int &l,int &r)
{
	if(!p)
	{
		 l = r = 0;
		 return;
	}
	if(t[p].key <= x) l = p,split2(t[p].ch[1],x,t[p].ch[1],r);
	else r = p,split2(t[p].ch[0],x,l,t[p].ch[0]);
	push_up(p);
}
int merge(int l,int r)
{
	if(!l || !r) return l + r;
	if(t[l].pri > t[r].pri)
	{
		t[l].ch[1] = merge(t[l].ch[1],r);
		push_up(l);
		return l;
	}
	else
	{
		t[r].ch[0] = merge(l,t[r].ch[0]);
		push_up(r);
		return r;
	}
}
void insert(string x)
{
	int l,r;
	split1(root,x,l,r);
	root = merge(merge(l,newnode(x)),r);
}
void del(string x)
{
	int l,r,p;
	split1(root,x,l,r);
	split2(r,x,p,r);
	sta.push(p);
	p = merge(t[p].ch[0],t[p].ch[1]);
	root = merge(l,merge(p,r));
}
vector<string> son[100005];
bool cmp(string x,string y)
{
	return x > y;
}
void dfs1(int u,int fa)
{
	s[u] = "2";
	for(int v : g[u])
	{
		if(v == fa) continue;
		dfs1(v,u);
		son[u].push_back(s[v]);
	}
	sort(son[u].begin(),son[u].end(),cmp);
	for(string t : son[u]) s[u] += t; 
	s[u] += "0";
}
struct query{
	int v,r,id;
};
vector<query> q[100005];
void calc(int u)
{
//	cout << u << ":\n"; 
//	for(int i = 1; i <= n; i++) cout << s[i] << " ";
//	cout << endl;
	for(query now : q[u])
	{
//		cout << u << " " << now.v << " " << s[now.v] << " ";
		int l,r;
		split2(root,s[now.v],l,r);
		int rnk = t[r].sz+1;
		root = merge(l,r);
//		cout << rnk << endl;
		ans[now.id] += (rnk <= now.r);
	}
}
void dfs2(int u,int fa)
{
	calc(u);
	for(int v : g[u])
	{
		if(v == fa) continue;
		string lu = s[u],lv = s[v];
		del(lu);
		del(lv);
		son[u].clear();
		s[u] = "2";
		for(int tv : g[u])
		{
			if(tv == v) continue;
			son[u].push_back(s[tv]);
		}
		sort(son[u].begin(),son[u].end(),cmp);
		for(string t : son[u]) s[u] += t;
		s[u] += "0";
		son[v].clear();
		s[v] = "2";
		for(int tv : g[v])
		{
			son[v].push_back(s[tv]);
		}
		sort(son[v].begin(),son[v].end(),cmp);
		for(string t : son[v]) s[v] += t;
		s[v] += "0";
		insert(s[u]);
		insert(s[v]);
		dfs2(v,u);
		del(s[u]);
		del(s[v]);
		s[u] = lu,s[v] = lv;
		insert(s[u]);
		insert(s[v]);
	}
}
int fa[100005],dep[100005];
void f(int u,int father)
{
	fa[u] = father;
	dep[u] = dep[fa[u]]+1;
	for(int v : g[u])
	{
		if(v == fa[u]) continue;
		f(v,u);
	}
}
vector<int> get(int s,int t)
{
	vector<int> res;
	while(s != t)
	{
		if(dep[s] < dep[t]) swap(s,t);
		res.push_back(s);
		s = fa[s];
	}
	res.push_back(s);
	return res;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> c;
	cin >> n;
	for(int i = 1; i < n; i++)
	{
		int u,v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin >> m;
	f(1,0);
	for(int i = 1; i <= m; i++)
	{
		int s,t,ox,oy,r;
		cin >> s >> t >> ox >> oy >> r;
		vector<int> X,Y;
		if(ox == 0)
		{
			X.push_back(s);
		}
		else
		{
			X = get(s,t);
		}
		if(oy == 0)
		{
			Y.push_back(t);
		}
		else
		{
			Y = get(s,t);
		}
		for(int x : X)
		{
			for(int y : Y)
			{
				q[x].push_back({y,r,i});
			}
		}
	}
	dfs1(1,0);
	for(int i = 1; i <= n; i++) insert(s[i]);
	dfs2(1,0);
	for(int i = 1; i <= m; i++) cout << ans[i] << '\n';
	return 0;
}
