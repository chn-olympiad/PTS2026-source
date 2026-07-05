//SN-0053 陈和骏 西安高新第一中学 
#include<bits/stdc++.h>
using namespace std;
#define il inline
#define int long long
struct IO
{
	static const int Size=1<<21;
	char buf[Size],*p1,*p2;
	int st[105],Top;
	~IO(){clear();}
	il void clear(){fwrite(buf,1,Top,stdout);Top=0;}
	il char gc(){return p1==p2&&(p2=(p1=buf)+fread(buf,1,Size,stdin),p1==p2)?EOF:*p1++;}
	il void pc(const char c){Top==Size&&(clear(),0);buf[Top++]=c;}
	il IO& operator >>(char& c){while(c=gc(),c==' ' || c=='\n' || c=='\r');return *this;}
	template<typename T>il IO& operator >>(T& x)
	{
		x=0;bool f=0;char c=gc();
		while(!isdigit(c)){if(c=='-') f=1;c=gc();}
		while(isdigit(c)){x=(x<<1)+(x<<3)+(c^48);c=gc();}
		f?x=-x:0;return *this;
	}
	il IO& operator >>(string& s)
	{
		s="";char c=gc();
		while(c==' ' || c=='\n' || c=='\r') c=gc();
		while(c!=' ' && c!='\n' && c!='\r' && c!=EOF) s+=c,c=gc();
		return *this;
	}
	il IO& operator <<(const char c){pc(c);return *this;}
	template<typename T>il IO& operator <<(T x)
	{
		if(x<0) pc('-'),x=-x;
		do st[++st[0]]=x%10,x/=10;while(x);
		while(st[0]) pc(st[st[0]--]^48);
		return *this;
	}
	il IO& operator <<(const string s){for(auto c:s) pc(c);return *this;}
	il IO& operator <<(const char* c){for(int i=0;c[i];i++) pc(c[i]);return *this;}
} fin,fout;
const int N=210,inf=1e18;
int dp[3010],w[3010],val[3010];
string s;
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;fin>>c>>t;
	if(c>=4 && c<=6)
	{
		while(t--)
		{
			int n,k;fin>>n>>k;
			string s;fin>>s;
			if(n==1 || k<n*(n+1)/2-1)
			{
				fout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<n-1;i++) val[i]=i*(i+1)/2;
			int idx=0;
			for(int i=n-1;;i++)
			{
				if(val[i-1]+n-1>k) break;
				val[i]=val[i-1]+n-1;
				idx=i;
			}
			for(int i=0;i<=k;i++) dp[i]=inf;
			for(int i=n;i<=idx;i++) dp[val[i]]=i,w[val[i]]=i;
			for(int i=1;i<=k;i++)
			{
				for(int j=1;j<=idx;j++)
				{
					if(val[j]>=i) continue;
					if(dp[i-val[j]]+j+1<dp[i])
					{
						dp[i]=dp[i-val[j]]+j+1;
						w[i]=j;
					}
				}
			}
			int iii=k;
			string ans="";
			while(iii)
			{
				for(int i=1;i<=w[iii];i++) ans+='0';
				if(iii!=val[w[iii]]) ans+='1';
				iii-=val[w[iii]];
			}
			reverse(ans.begin(),ans.end());
			fout<<ans<<"\n";
		}
		return 0;
	}
	while(t--)
	{
		int n,k;fin>>n>>k;
		fin>>s;
		string ans="";
		for(int i=n;i<=15;i++)
		{
			for(int j=0;j<(1<<i);j++)
			{
				string t="";
				for(int k=0;k<i;k++) t+=char((j>>k&1)+'0');
				int fl=0;
				for(int k=0;k<i-n+1;k++)
				{
					if(t.substr(k,n)==s) fl=1;
				}
//				cout<<t<<" "<<fl<<"\n";
				if(!fl) continue;
				int cnt=0;
				for(int k=0;k<i;k++)
				{
					for(int f=k;f<=min(i-1,k+n-1);f++)
					{
						if(t[f]>s[f-k]) break;
						else if(t[f]<s[f-k])
						{
							cnt+=i-f;
							break;
						}
						if(f!=k+n-1) cnt++;
					}
				}
//				cout<<t<<" "<<cnt<<"\n";
				if(cnt==k)
				{
					ans=t;
//					fout<<t<<"\n";
					break;
				}
			}
			if(ans!="") break;
		}
		if(ans=="") fout<<"Impossible\n";
		else fout<<ans<<"\n";
	}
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

0 5
5 24
00000
5 25
00000
5 26
00000
5 27
00000
5 28
00000

4 1
3 10
000
*/
