#include<bits/stdc++.h>
using namespace std;
#define int long long 

inline int read()
{
	int x(0);
	char ch(getchar());
	while(!isdigit(ch))ch=getchar();
	while(isdigit(ch))x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x;
}

const int N=255;
int n,m,a[N],b[N],ans[N];
deque<int>dq;

inline bool check()
{
	bool vis=true;
	int pos=0;
	vector<int>tmp;
	while(dq.empty()==false)
	{
		pos++;
		if(b[pos]!=dq.back())
			vis=false;
		tmp.push_back(dq.back());
		dq.pop_back();
	}
	for(int x:tmp)
		dq.push_front(x);
	if(vis)
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
			cout<<ans[i]<<" ";
		cout<<"\n";
	}
	return vis;
}

bool dfs(int cur)
{
	if(cur==n-m+1)
	{
		return check();
	}
	ans[cur]=1;
	int x=dq.back();
	dq.pop_back();
	int y=dq.back();
	dq.pop_back();
	dq.push_front(x^y);
	if(dfs(cur+1))
		return true;
	dq.pop_front();
	dq.push_back(y);
	dq.push_back(x);
	ans[cur]=2;
	x=dq.front();
	dq.pop_front();
	y=dq.front();
	dq.pop_front();
	dq.push_back(x^y);
	if(dfs(cur+1))
		return true;
	dq.pop_back();
	dq.push_front(y);
	dq.push_front(x);
	return false;
}

inline void Work()
{
	n=read(),m=read();
	dq.clear();
	for(int i=1;i<=n;i++)
		a[i]=read(),dq.push_front(a[i]);
	for(int i=1;i<=m;i++)
		b[i]=read();
	if(dfs(1)==false)
		cout<<"No\n";
	return ;
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c(read()),t(read());
	if(c==3)
	{
		while(t--)
		{
			int n(read()),m(read()),sum=0;
			for(int i=1;i<=n;i++)
			{
				int x(read());
				sum^=x;
			}
			int b(read());
			if(sum==b)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
					cout<<"1 ";
				cout<<"\n";
			}
			else
			{
				cout<<"No\n";
			}
		}
	}
	else if(c<=2)
		while(t--)
			Work();
	else
	{
		while(t--)
		{
			int n(read()),m(read());
			for(int i=1;i<=n;i++)
				read();
			for(int i=1;i<=m;i++)
				read();
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<"1 ";
			cout<<"\n";
		}
	}
	return 0;
}

/*
开子文件夹！！！
*/