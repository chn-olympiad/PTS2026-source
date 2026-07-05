#include<bits/stdc++.h>
using namespace std;
deque <long long> q;
long long n,m; 
long long a[20];
long long b[20];
stack <long long> ans;
stack <long long> final_ans;
bool dfs (long long w)
{
	long long i,j;
	if (w==m)
	{
		for (i=0;i<q.size();i++)
		{
			if (q[i]!=b[i+1]) return false;
		}
		return true;
	}
	long long l1,l2,r1,r2;
	if (!q.empty()) l1=q.front();
	if (!q.empty()) q.pop_front(); 
	if (!q.empty()) l2=q.front();
	if (!q.empty()) q.pop_front();
	q.push_back(l1^l2);
	ans.push(1);
	if (dfs(w-1)) return true;
	ans.pop();
	q.push_front(l2);
	q.push_front(l1);
	if (!q.empty()) q.pop_back(); 
	if (!q.empty()) r1=q.back();
	if (!q.empty()) q.pop_back(); 
	if (!q.empty()) r2=q.back(); 
	if (!q.empty()) q.pop_back(); 
	q.push_front(r1^r2);
	ans.push(2);
	if (dfs(w-1)) return true;
	ans.pop();
	q.push_back(r2);
	q.push_back(r1);
	if (!q.empty()) q.pop_front(); 
	return false;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	long long T;
	cin>>T>>T;
	while (T--)
	{
		long long i,j;
		cin>>n>>m;
		for (i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for (i=1;i<=n;i++)
		{
			q.push_back(a[i]);
		}
		for (i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		if (m==1)
		{
			long long k=0;
			for (i=1;i<=n;i++) k^=a[i];
			if (k==b[1])
			{
				cout<<"Yes"<<endl;
				for (j=1;j<=n-m;j++)
				{
					cout<<"1 ";
				}
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
			continue;
		}
		if (dfs(n))
		{
			cout<<"Yes"<<endl;
			while (!ans.empty())
			{
				final_ans.push(ans.top());ans.pop();
			}
			while (!final_ans.empty())
			{
				cout<<final_ans.top()<<" ";final_ans.pop();
			}
			cout<<endl;
		}
		else
		{
			cout<<"No"<<endl;
		}
		while (!ans.empty())
		{
			ans.pop();
		}
		while (!final_ans.empty())
		{
			final_ans.pop();
		}
		while (!q.empty())
		{
			q.pop_back();
		}
	}
	return 0;
}

