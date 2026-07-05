#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=300,M=3e3+10;
int c,n,k,v[M],w[M],cnt;
pair<int,int> f[M];
string s,ans="";
bool chk(string t)
{
	int cnt=0;
	bool flag=0;
	for(int i=0;i<(int)t.size();i++)
	{
		string tmp="";
		for(int j=i;j<(int)t.size();j++)
		{
			tmp+=t[j];
			if(j-i+1==(int)s.size()&&tmp==s) flag=1;
			if(tmp<s) cnt++;
		}
	}
	return flag&&cnt==k;
}
void solve()
{
	ans="";
	scanf("%d%d",&n,&k);
	cin>>s;
	if(c>=4&&c<=6)
	{
		k-=n*(n+1)/2-1;
		if(k<0) return puts("Impossible"),void();
		while(k>=(n-1)*100) k-=n-1,s+='0';
		if(k==0) return cout<<s<<'\n',void();
		cnt=0;
		for(int i=1;1;i++)
		{
			v[++cnt]=i+1;
			if(i<n) w[cnt]=i*(i+1)/2;
			else if(i==n) w[cnt]=i*(i+1)/2-1;
			else w[cnt]=n*(n+1)/2-1+(i-n)*(n-1);
			if(w[cnt]>k) break;
		}
//		cerr<<-1<<endl;
		for(int h=0;h*(n-1)<=k;h++)
		{
			string tmp=s;int kk=k;
			for(int j=1;j<=h;j++) tmp+='0',kk-=n-1;
			f[0]={0,0};
			for(int i=1;i<=k;i++) f[i]={1e9+10,0};
			for(int i=1;i<=cnt;i++)
				for(int j=w[i];j<=k;j++)
					if(f[j].first>f[j-w[i]].first+v[i]) f[j]={f[j-w[i]].first+v[i],i};
//			cerr<<kk<<endl;
			while(kk)
			{
				int i=f[kk].second;
				tmp+='1';
				for(int j=1;j<v[i];j++) tmp+='0';
				kk-=w[f[kk].second];
			}
			if(ans=="") ans=tmp;
			else if(tmp.size()<ans.size()) ans=tmp;
		}
		cout<<ans<<"\n";
		return;
	}
	else if(n<=15)
	{
		for(int len=n;len<=15;len++)
			for(int i=0;i<(1<<len);i++)
			{
				string t="";
				for(int j=0;j<len;j++) t+=(char)((i>>j&1)^48);
				if(chk(t)) return cout<<t<<'\n',void();
			}
			cout<<"Impossible\n";
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;scanf("%d%d",&c,&T);
	while(T--) solve();
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/
