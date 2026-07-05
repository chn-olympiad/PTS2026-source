#include<bits/stdc++.h>
using namespace std;
namespace force
{
	void solve()
	{
		int n,k;
		cin>>n>>k;
		string s;
		cin>>s;
		string anst;
		auto calc=[&](string t)
		{
			int m=t.size();
			bool issub=0;
			for(int i=0;i<=m-n;i++)
			{
				bool flg=1;
				for(int j=0;j<n;j++)
				{
					if(s[j]!=t[i+j])flg=0;
				}
				if(flg)issub=1;
			}
			if(!issub)return ;
			int cnt=0;
			for(int i=0;i<t.size();i++)
				for(int j=i;j<t.size();j++)
				{
					string sub;
					for(int k=i;k<=j;k++)sub.push_back(t[k]);
					if(sub<s)cnt++;
				}
			if(cnt==k)
			{
				if(anst.empty())anst=t;
				else if(anst.size()>t.size())anst=t;
			}
		};
		function<void(string)>dfs=[&](string res)
		{
			if(res.size()==15)
			{
				calc(res);
				return ;
			}
			if(res.size())
			calc(res);
			res.push_back('1');
			dfs(res);
			res.back()='0';
			dfs(res);
		};
		dfs("");
		if(anst.empty())cout<<"Impossible\n";
		else cout<<anst<<'\n';
	}
}

namespace solveall0
{
	string calc(int n,int k)
	{
		int left=0;
		int nowc=0;
		for(int i=1;i<=100;i++)
		{
			int cnt=0;
			for(int len=1;len<n;len++)
			{
				cnt+=max(0,i-len+1);
			}
			if(cnt>k)break;
			left=k-cnt;
			nowc=i;
		}
		string ans=string(nowc,'0');
		if(!left)return ans;
		return ans+"1"+calc(n,left);
	}
	void solve()
	{
		int n,k;
		cin>>n>>k;
		string s;
		cin>>s;
		int st=0;
		int left=0;
		for(int i=n;i<=2000;i++)
		{
			int cnt=0;
			for(int len=1;len<n;len++)
			{
				cnt+=i-len+1;
			}
			if(cnt>k)break;
			left=k-cnt;
			st=i;
		}
		if(!st)
		{
			cout<<"Impossible\n";
			return ;
		}
//		cout<<"!!!\n";
		string ans=string(st,'0');
		if(left==0)
		{
			cout<<ans<<'\n';
			return ;
		}
		ans.push_back('1');
		ans+=calc(n,left);
		for(int x=st-1;x>=max(st-n,1);x--)
		{
			int cnt=0;
			for(int len=1;len<n;len++)
			{
				cnt+=x-len+1;
			}
			int left=k-cnt;
			string res=string(x,'0');
			res.push_back('1');
			res+=calc(n,left);
			if(res.size()<ans.size())ans=res;
		}
		cout<<ans<<endl;
	}
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		if(c<=3)
		force::solve();
		else
		{
			solveall0::solve();
		}
	}
	
}