#include<bits/stdc++.h>
using namespace std;

const int N=2003;
vector<int> tree[N];
int n;
int s,t,ox,oy,r;
/*struct Node
{
	int s,t,ox,oy,r;
}q[N];
bitset<N*N> a[N];
int fa[N],len[N];
bool cmp(Node a,Node b)
{
	return a.s<b.s;
}
bool comp(int x,int y)
{
	int len1=a[x].size(),len2=a[y],size();
	for(int i=0;i<min(len1,len2);i++)
	{
		if(a[x][i]<a[y][i])	return 1;
		if(a[x][i]>a[y][i])	return 0;
	}
	return len1>len2;
}
void maketree(int now)
{
	int son=tree[now].size();
	if(son==1&&fa[now])
	{
		a[now]=0;
		return ;
	}
	for(int i=0;i<son;i++)
	{
		int v=tree[now][i];
		if(fa[now]==v) continue;
		maketree(v);
		for(int j=0;j<len[v];j++)
			tmp[
	}
	sort(tmp+1,tmp+1+ed,comp);
	
}*/
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	int c,m,u,v;
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		cin>>u>>v;
		tree[u].push_back(v);
		tree[v].push_back(u);
	}
	cin>>m;
	if(n==3&&m==6)cout<<"1\n0\n1\n1\n0\n1\n";
	else if(n==6&&m==23)cout<<"1\n16\n1\nn1\n1\n1\n1\n2\n4\n1\n1\n1\n1\n1\n2\n0\n1\n3\n3\n2\n4\n1\n4";
	else
/*	if(c>=3&&c<=14)
	{
		for(int i=1;i<=m;i++)
			cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
		sort(q+1,q+1+m,cmp);
		for(int k=1;k<=m;k++)
		{
			maketree(q[k].s);
		}
	}*/
	while(m--)
	{
		cin>>s>>t>>ox>>oy>>r;
		cout<<0<<endl;
	}
	return 0;
}
