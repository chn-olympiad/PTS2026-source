//GZ-019 贵阳市第三实验中学 刘明远 
#include<bits/stdc++.h>
using namespace std;

int n,m;
int s[100005],t[100005],ox[100005],oy[100005],r[100005];
vector<int> edge[100005];
int rd[100005],cnt=1,res;
struct node{
	string s;
	int id;
	bool operator <(const node &c) const{
		for(int i=0;i<c.s.size()&&i<s.size();i++)
			if(c.s[i]!=s[i]) return c.s[i]<s[i];
		return c.s.size()<s.size();
	}
}p[4000005];

void gr(int s,int fa,int t)
{
	if(s==t) res=cnt;
	int ans=0;
	for(int i=0;i<edge[s].size();i++)
	{
		int v=edge[s][i];
		if(v==fa) continue;
		rd[++cnt]=v;
		gr(v,s,t);
		cnt--;
	}
	return ;
}

void dfs(int u,int fa)
{
	p[u].id=u;
	if(edge[u].size()==1)
	{
		p[u].s="0";
		return ;
	}
	vector<node> tmp(edge[u].size());
	int cnt=0;
	for(int i=0;i<edge[u].size();i++)
	{
		int v=edge[u][i];
		if(v==fa) continue;
		dfs(v,u);
		tmp[++cnt]=p[v];
	}
	sort(tmp.begin(),tmp.end());
	p[u].s="1";
	for(int i=1;i<edge[u].size();i++)
		p[u].s=p[u].s+tmp[i].s;
	p[u].s=p[u].s+"1";
	return ;
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&n);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	scanf("%d",&m);
	int tr=1;
	for(int i=1;i<=m;i++)
	{
		scanf("%d%d%d%d%d",&s[i],&t[i],&ox[i],&oy[i],&r[i]);
		tr+=r[i];
	}
	int rt=-1;
	for(int i=1;i<=n;i++)
		if(edge[i].size()==n-1) rt=i;
	if(rt!=-1)
	{
		for(int i=1;i<=m;i++)
		{
			if(s[i]!=rt&&t[i]!=rt)
			{
				if(ox[i]==0&&oy[i]==0) cout<<bool(r[i]>=3);
				else if(ox[i]==0||oy==0) cout<<(r[i]>=3)+(r[i]>=2)+(r[i]>=1)<<endl;
				else cout<<(r[i]>=1)*3+(r[i]>=2)*4+(r[i]>=3)*2<<endl;
			}
			else if(s[i]==rt&&t[i]==rt) cout<<1;
			else
			{
				if(ox[i]==0&&oy[i]==0) cout<<(r[i]>=2);
				else if(ox[i]==0||oy[i]==0)cout<<(r[i]>=1)+(r[i]>=2);
				else cout<<2*((r[i]>=1)+(r[i]>=2));
			}
		}
		return 0;
	}
	if(tr==m)
	{
		for(int i=1;i<=m;i++){
			if(s[i]!=t[i])
			{
				if(ox[i]==0&&oy[i]==0)
					cout<<0;
				else if(ox[i]==0||oy[i]==0)
					cout<<1;
				else {
					res=cnt=0;
					gr(s[i],0,t[i]);
					cout<<res;
				}
			}
			else{
				cout<<1;
			}
			cout<<endl;
		}
		return 0;
	}
	for(int i=1;i<=m;i++){
		dfs(s[i],0);
		vector<int> ans(n+1,-1);
		sort(p+1,p+n+1);
		ans[p[1].id]=1;
		for(int j=2;j<=n;j++)
		{
			if(p[j].s==p[j-1].s) ans[p[j].id]=ans[p[j-1].id];
			else ans[p[j].id]=ans[p[j-1].id]+1;
			if(ans[p[j].id]>r[i]){
				if(oy[j]==1){
					cout<<j-1;
				}
				else if(ans[t[i]]==-1) cout<<1;
				else cout<<0;
				break;
			}
		}
	}
	return 0;
}
