//西北工业大学附属中学 SN-0036 田昊 
#include<bits/stdc++.h>
using namespace std;
int n,m;
bool f=0;
int b[55],ans[55];
deque<int>q;
stack<int>qq;
void outq()
{
	for(int i=0;i<q.size();i++)cout<<q[i]<<" ";
}
bool check()
{
	bool fl=1;
	for(int i=0;i<m;i++)
	{
		if(q[i]!=b[i+1])fl=0;
	}
	return fl;
}
void reset(int dep)
{
	//printf("reset:\ndep:%d %d   number:%d\n",dep,ans[dep],qq.top());
	if(ans[dep]==1)
	{
		int x=q.back();
		int y=qq.top();
		qq.pop();q.pop_back();
		q.push_front(x^y);
		q.push_front(y);
	}
	else
	{
		int x=q.front();
		int y=qq.top();
		qq.pop();q.pop_front();
		q.push_back(y);
		q.push_back(x^y);
		
	}
	return;
}
void dfs(int type,int dep)
{
	//outq();
	//printf("     %d %d %d\n",type,dep,f);
	if(f)return;
	if(dep==n-m)
	{
		if(check())f=1;
		return;
	}
	ans[dep]=type;
	int x,y;
	if(type==1)
	{
		x=q.front();q.pop_front();
		y=q.front();q.pop_front();
		q.push_back(x^y);	
		qq.push(x);
	}
	else
	{
		x=q.back();q.pop_back();
		y=q.back();q.pop_back();
		q.push_front(x^y);
		qq.push(x);
	}
	dfs(1,dep+1);
	dfs(2,dep+1);
	reset(dep);
	//outq();
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		q.clear();
		memset(ans,0,sizeof(ans));f=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			int x;cin>>x;
			q.push_back(x);
		}
		for(int i=1;i<=m;i++)cin>>b[i];
		//for(int i=0;i<n;i++)cout<<q[i]<<" ";
		if(n==m)
		{
			bool flag=1;
			for(int i=0;i<m;i++)if(q[i]!=b[i+1])flag=0;
			if(flag)cout<<"Yes"<<endl;
			else cout<<"No"<<endl;
			cout<<endl;
			continue;
		}
		dfs(1,0);
		dfs(2,0);
		if(f)
		{
			cout<<"Yes"<<endl;
			for(int i=0;i<n-m;i++)cout<<ans[i]<<" ";
		}
		else cout<<"No";
		cout<<endl;
	}
	return 0;
}

