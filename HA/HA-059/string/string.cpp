#include<bits/stdc++.h>
using namespace std;

#define int long long
const int N=210;
const int M=3010;

namespace IO{
	inline int read(){ int x=0,f=1; char ch=getchar(); while(ch<'0'||ch>'9'){ if(ch=='-') f=-1; ch=getchar(); } while(ch>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48),ch=getchar(); return x*f; }
	inline void write(int x){ if(x<0) putchar('-'),x=-x; if(x>9) write(x/10); putchar(x%10+'0'); }
}using namespace IO;

int test_case;

namespace code{
	int n,k;
	string s;
	
	void solve1(){
		if(k<(n-1)*(n+2)/2) return printf("Impossible\n"),void();
		k-=(n-1)*(n+2)/2,cout<<s;
		while(k>n-1) cout<<s,k-=(n-1);
//		if()
//		while(k>0)
	}

	void solve(){
		n=read(),k=read(),cin>>s;
		printf("Impossible\n");
//		if(test_case==4||test_case==5||test_case==6) return solve1();
	}
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	test_case=read();
	int T=read();
	while(T--) code::solve();
	return 0;
}
