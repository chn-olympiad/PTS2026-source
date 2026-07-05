// Why so hard to me?

#include <bits/stdc++.h>
#define fr(x)\
	freopen(#x".in","r",stdin);\
	freopen(#x".out","w",stdout);

using std::cin;
typedef long long ll;
constexpr int N=300,K=2001;
int n,k;
std::string s;

namespace T13
{
	std::string t,ans;
	inline bool check()
	{
		bool sub=false;
		std::string u;
		int cnt=0;
		for(int i=0;i+s.size()<=t.size();i++)
		{
			u=t.substr(i,s.size());
			if(u==s)sub=true;
			// if(u<s)cnt++;
		}
		for(int i=0;i<t.size();i++)
		{
			for(int j=1;i+j<=t.size();j++)
			{
				if(t.substr(i,j)<s)cnt++;
			}
		}
		return sub&&cnt==k;
	}
	void dfs()
	{
		if(t.size()>=ans.size())return;
		if(t.size()>=s.size()&&check())
		{
			if(ans.size()>t.size())ans=t;
			return;
		}
		t.push_back('0');
		dfs();
		t.back()='1';
		dfs();
		t.pop_back();
	}
	void Main()
	{
		cin>>n>>k>>s;
		ans="xxxxxxxxxxxxxxxx";
		dfs();
		// t="10";
		// fprintf(stderr,"%d\n",check());
		if(ans[0]=='x')puts("Impossible");
		else printf("%s\n",ans.c_str());
	}
}

namespace T46
{
	int val[K*2],f[K],g[K];
	void Main()
	{
		cin>>n>>k>>s;
		// fprintf(stderr,"%d %d\n",n,k);
		// all 0
		std::fill(val,val+K*2,0);
		for(int i=1;i<=k*2&&val[i-1]<=k;i++)
		{
			val[i]=0;
			int l=std::max(i-n+2,0);
			val[i]=(l+i)*(i-l+1)/2;
			// fprintf(stderr,"%d:%d\n",i,val[i]);
		}
		f[0]=0;
		
		for(int i=1;i<=k;i++)
		{
			f[i]=0x3f3f3f3f;
			for(int j=1;j<=k*2&&val[j];j++)
			{
				// fprintf(stderr,"%d %d\n",i,j);
				if(i-val[j]>=0&&f[i]>=f[i-val[j]]+j+1)
				{
					f[i]=f[i-val[j]]+j+1;
					g[i]=j;
				}
			}
		}
		// fprintf(stderr,"%d\n",f[k]);
		if(f[k]>=k*2)return puts("Impossible"),void();
		bool ok=false;
		std::string ans;
		for(int i=k;i;i-=val[g[i]])
		{
			// fprintf(stderr,"*%d ",i);
			if(i!=k)ans.push_back('1');
			for(int j=1;j<=g[i];j++)ans.push_back('0');
			if(g[i]>=n)ok=true;
		}
		if(!ok)return puts("Impossible"),void();
		printf("%s\n",ans.c_str());
	}
}

int main()
{
	fr(string)
	cin.tie(nullptr)->sync_with_stdio(false);
	int C=0,T=0;
	cin>>C>>T;
	while(T--)
	{
		if(C<=3)T13::Main();
		else if(C<=6)T46::Main();
		else puts("Impossible");
	}
	return 0;
}