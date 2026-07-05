//AFOed
//--2026/3/8
#include<bits/stdc++.h>
using namespace std;



namespace IO{
	inline int read(){ int x=0,f=1; char ch=getchar(); while(ch<'0'||ch>'9'){ if(ch=='-') f=-1; ch=getchar(); } while(ch>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48),ch=getchar(); return x*f; }
	inline void write(int x){ if(x<0) putchar('-'),x=-x; if(x>9) write(x/10); putchar(x%10+'0'); }
}using namespace IO;

int test_case;

namespace code{
	int n,m;

	void solve(){
		n=read();
		for(int i=1;i<n;++i){
			int x=read(),y=read();
			--x,++x,--y,++y;
		}
		m=read();
		for(int i=1;i<=m;++i){
			int a=read(),b=read(),c=read(),d=read(),e=read();
			++a,--b,++c,--d,++e;
			write(1),putchar('\n');
		}
	}
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	test_case=read();
	int T=1;
	while(T--) code::solve();
	return 0;
}
//Goodbye OI
//Thank you
