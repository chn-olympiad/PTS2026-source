#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,m,a[500],b[500];
bool suc;
void dfs(string s)
{
	if(suc) return ;
	if(s.size()==n-m)
	{
		deque<int>dq;
		for(int i=1;i<=n;i++) dq.push_back(a[i]);
		for(int i=0;i<n-m;i++)
		{
			if(s[i]=='1') 
			{
				int x=dq.front();
				dq.pop_front();
				int y=dq.front();
				dq.pop_front();
				dq.push_back(x^y);
			} 
			else
			{
				int x=dq.back();
				dq.pop_back();
				int y=dq.back();
				dq.pop_back();
				dq.push_front(x^y);				
			}
		}
		int flag=0;
		int len=1;
		while(!dq.empty())
		{
			int now=dq.front();dq.pop_front();
			if(now!=b[len]){flag=1;break;}
			len++;
		}
		if(!flag) 
		{
			suc=1;
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++) cout<<s[i]<<" ";
			cout<<"\n";
		}
		return ;
	}
	dfs(s+'1');
	dfs(s+'2');
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		string str="";
		suc=0;
		dfs(str);
		if(!suc) cout<<"No\n";
	}
	return 0;
} 
//Win@2026SX_Day1#AK!
//0 5
//2 2
//1 2
//1 2
//3 2
//3 4 2
//6 3
//5 3
//2 3 4 5 6
//6 1 1
//6 1
//1 2 3 4 5 6
//0
//7 2
//3 3 5 6 1 2 8
//11 3
