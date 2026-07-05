#include<bits/stdc++.h>
using namespace std;
#define N 255
int a[N],b[N],s[N],n,m;
map<int,int> ps;
bool chk(int pre,int suf,bool to1)
{
	//cout<<pre<<' '<<suf<<' '<<to1<<'\n';
	vector<pair<int,int>> op;
	int rem=n-pre-suf;
	if(rem%3==0) return 0;
	while(pre>1||suf>1)
	{
		suf+=pre/2;
		op.push_back({1,pre/2});
		pre%=2;
		pre+=suf/2;
		op.push_back({2,suf/2});
		suf%=2;
	}
	if(pre==1&&suf==1) return 0;
	if(pre==1)
	{
		if(rem%3==1&&to1)
		{
			cout<<"Yes\n";
			for(pair<int,int> x:op)
			{
				for(int i=1;i<=x.second;++i)
					cout<<x.first<<' ';
			}
			for(int i=1;i<=(rem-1)/3;++i) cout<<"2 2 1 ";
			cout<<'\n';
			return 1;
		}
		if(rem%3==2&&!to1)
		{
			cout<<"Yes\n";
			for(pair<int,int> x:op)
			{
				for(int i=1;i<=x.second;++i)
					cout<<x.first<<' ';
			}
			for(int i=1;i<=(rem-2)/3;++i) cout<<"2 2 1 ";
			cout<<"2\n";
			return 1;
		}
		else return 0;
	}
	if(rem%3==1&&!to1)
	{
		cout<<"Yes\n";
		for(pair<int,int> x:op)
		{
			for(int i=1;i<=x.second;++i)
				cout<<x.first<<' ';
		}
		for(int i=1;i<=(rem-1)/3;++i) cout<<"1 1 2 ";
		cout<<'\n';
		return 1;
	}
	if(rem%3==2&&to1)
	{
		cout<<"Yes\n";
		for(pair<int,int> x:op)
		{
			for(int i=1;i<=x.second;++i)
				cout<<x.first<<' ';
		}
		for(int i=1;i<=(rem-2)/3;++i) cout<<"1 1 2 ";
		cout<<"1\n";
		return 1;
	}
	return 0;
}
bool ok;
deque<int> dq;
int op[N],len;
void dfs(int lev)
{
	//for(int x:dq) cout<<x<<'-';
	//cout<<dq.size()<<'\n';
	if(lev==0)
	{
		int i=1;
		for(int x:dq)
		{
			if(x!=b[i++]) return;
		}
		cout<<"Yes\n";
		for(int i=1;i<=len;++i) cout<<op[i]<<' ';
		cout<<'\n';
		ok=1;
		return;
	}
	op[++len]=1;
	int x,y;
	x=dq.front(),dq.pop_front(),y=dq.front(),dq.pop_front();
	dq.push_back(x^y);
	dfs(lev-1);
	dq.pop_back(),dq.push_front(y),dq.push_front(x);
	if(ok) return;
	op[len]=2;
	x=dq.back(),dq.pop_back(),y=dq.back(),dq.pop_back();
	dq.push_front(x^y);
	dfs(lev-1);
	dq.pop_front(),dq.push_back(y),dq.push_back(x);
	--len;
	//cout<<len<<'\n';
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;++i)
			cin>>a[i];
		for(int i=1;i<=m;++i)
			cin>>b[i];
		if(n-m<=16)
		{
			len=ok=0;
			for(int i=1;i<=n;++i) dq.push_back(a[i]);
			dfs(n-m);
			if(!ok) cout<<"No\n";
			dq.clear();
		}
		else if(m==1)
		{
			int x=0;
			for(int i=1;i<=n;++i) x^=a[i];
			if(x==b[1])
			{
				cout<<"Yes\n";
				for(int i=1;i<n;++i) cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
		}
		else if(m==2)
		{
			bool fin=0;
			for(int i=1;i<=n;++i)
			{
				ps[s[i-1]]=i-1;
				s[i]=s[i-1]^a[i];
				if(ps.count(s[i]^b[1]))
				{
					fin|=chk(ps[s[i]^b[1]],n-i,0);
					if(fin) break;
				}
				if(ps.count(s[i]^b[2]))
				{
					fin|=chk(ps[s[i]^b[2]],n-i,1);
					if(fin) break;
				}
			}
			if(!fin) cout<<"No\n";
			ps.clear();
		}
		else cout<<"No\n";
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
