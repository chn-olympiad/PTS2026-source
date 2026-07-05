#include <iostream>
#include <string>
#define re register
#define short unsigned short
using namespace std;
namespace Case1 {
	int k;
	string s;
	inline string Getstr(short n,short s)
	{
		string res="";
		while(n--) res+=s&1?'1':'0',s>>=1;
		return res;
	}
	inline bool check(const string& t)
	{
		const short len=t.size();
		int cnt=0;
		for(re short i=1;i<=len;++i)
			for(re short j=0;i+j<=len;++j)
				if(t.substr(j,i)<s) ++cnt;
		return cnt==k;
	}
	inline void solve()
	{
		int n; cin>>n>>k>>s;
		short ans=33; string t="";
		for(re short i=0;i<=15-n;++i)
			for(re short ss1=0;ss1<(1<<i);++ss1)
			{
				string S=Getstr(i,ss1)+s;
				for(re short j=0;j<=15-n-i;++j)
					for(re short ss2=0;ss2<1<<j;++ss2)
					{
						const string s=S+Getstr(j,ss2);
						if(check(s) && i+j<ans)
							ans=i+j,t=s;
					}
			}
			
		if(ans!=33) cout<<t<<'\n';
		else cout<<"Impossible\n";
	}
	void main()
	{
		short t; cin>>t;
		while(t--) solve();
	}
}
namespace Case2 {
	inline void solve()
	{
		short n,k; cin>>n>>k;
		string s; cin>>s;
		if(k<((1+n)*n>>1)-1) {cout<<"Impossible\n"; return;}
		k-=((1+n)*n>>1)-1;
		cout<<s;
		for(re short i=0;i!=k;++i) cout<<"10";
		cout<<'\n';
	}
	void main()
	{
		short t; cin>>t;
		while(t--) solve();
	}
}
namespace Case3 {
	inline void solve()
	{
		short n,k,p; cin>>n>>k;
		string s; cin>>s;
		++k;
		for(re short i=0;i!=n;++i)
		{
			if(s[i]=='1') {p=i; break;}
			if(k<n-i) {cout<<"Impossible\n"; return;}
			k-=n-i;
		}
		cout<<s;
		string base="";
		for(re short i=0;i!=n;++i) base+='1'; base+='0';
		for(re short i=0;i!=k;++i) cout<<base;
		cout<<'\n';
	}
	void main()
	{
		short t; cin>>t;
		while(t--) solve();
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false),
	cin.tie(0),cout.tie(0);
	short c; cin>>c;
	if(c<4) Case1::main();
	else if(c<7) Case2::main();
	else Case3::main();
	return 0;
}
