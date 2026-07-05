#include<bits/stdc++.h>
using namespace std;
const int N=210,INF=0x3f3f3f3f,M=5e3+10;
int n,k;
string s; 
string ans;
void dfs(string t)
{
	if(t.size()>15) return ;
	int cnt=0;
	bool f=false;
	for(int l=0;l<t.size();l++)
	{
		string s1;
		for(int r=l;r<t.size();r++)
		{
			s1.push_back(t[r]);
			if(s1<s) cnt++;
			if(s1==s) f=true;
		}
	}
	if(f&&cnt==k&&(t.size()<ans.size()||ans=="")) ans=t;
	t.push_back('0');
	dfs(t);
	t.pop_back();
	t.push_back('1');
	dfs(t);
}
void solve()
{
	ans.clear();
	cin>>n>>k;
	cin>>s;
	dfs("");
	if(ans.size()==0) cout<<"Impossible"<<endl;
	else cout<<ans<<endl;
}
int get(int x,int mx)
{
	if(x<mx) return x*(x+1)/2;
	else return mx*(mx-1)/2+(x-mx+1)*mx-1; 
}
int f[M],pre[M];
void solve1()
{
	cin>>n>>k>>s;
	int mx=s.size()-1;
	k-=mx*(mx+1)/2+mx;
	if(k<0) return cout<<"Impossible"<<endl,void();
	if(k==0) return cout<<s<<endl,void();
	memset(f,0x3f,sizeof(f));
	f[0]=0;
	for(int i=1;i<=k;i++)
	{
		for(int j=1;get(j,mx)<=i;j++)
		{
			if(f[i-get(j,mx)]+j+1<=f[i])
			{
				f[i]=f[i-get(j,mx)]+j+1;
				pre[i]=j; 
			}
		}
	}
	int res=INF,mi=0;
	for(int i=1;i*mx<=k;i++)
	{
		if(res>i+f[k-i*mx]) res=i+f[k-i*mx],mi=i;
	}
	for(int i=1;i<=mi;i++) s.push_back('0');
	s.push_back('1');
	int now=k-mi*mx;
	while(now)
	{
		for(int i=1;i<=pre[now];i++) s.push_back('0');
		s.push_back('1');
		now-=get(pre[now],mx); 
	}
	s.pop_back();
	cout<<s<<endl;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if(4<=c&&c<=6) while(t--)solve1();
	else while(t--) solve();
	return 0;
}
