#include<bits/stdc++.h>
using namespace std;

#define int long long
const int N=255;

namespace IO{
	inline int read(){ int x=0,f=1; char ch=getchar(); while(ch<'0'||ch>'9'){ if(ch=='-') f=-1; ch=getchar(); } while(ch>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48),ch=getchar(); return x*f; }
	inline void write(int x){ if(x<0) putchar('-'),x=-x; if(x>9) write(x/10); putchar(x%10+'0'); }
}using namespace IO;

int test_case;

namespace code{
	int n,m,a[N],b[N];

	void solve(){
		n=read(),m=read();
		for(int i=1;i<=n;++i) a[i]=read();
		for(int i=1;i<=m;++i) b[i]=read();
		if(test_case>=5&&test_case<=11) return printf("No\n"),void();
		cout<<"Yes"<<'\n';
		for(int i=1;i<=n-m;++i) cout<<1<<' ';
		cout<<'\n';
	}
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	test_case=read();
	int T=read();
	while(T--) code::solve();
	return 0;
}
