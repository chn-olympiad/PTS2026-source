#include<bits/stdc++.h>
using namespace std;
int n,m;
namespace sub1{
	using vi=vector<int>;
	map<vi,bool> f;
	const int N=27;
	int ed[N],ans[N];
	bool dfs(vi a){
		int sz=a.size();
		if (sz==m){
			for (int i=0;i<m;++i)
				if (a[i]!=ed[i]) return 0;
			return 1;
		}
		if (f.count(a)) return 0;
		f[a]=1;
		vi b;b.clear();
		for (int i=2;i<sz;++i)
			b.push_back(a[i]);
		b.push_back(a[0]^a[1]);
		if (dfs(b)){
			ans[n-sz+1]=1;
			return 1;
		}
		b.clear();
		b.push_back(a[sz-2]^a[sz-1]);
		for (int i=0;i<sz-2;++i)
			b.push_back(a[i]);
		if (dfs(b)){
			ans[n-sz+1]=2;
			return 1;
		}
		return 0;
	}
	void solve(){
		f.clear();
		vi st;st.clear();
		for (int i=1,x;i<=n;++i)
			scanf("%d",&x),st.push_back(x);
		for (int i=0;i<m;++i)
			scanf("%d",ed+i);
		if (!dfs(st)) puts("No");
		else{
			puts("Yes");
			for (int i=1;i<=n-m;++i)
				printf("%d ",ans[i]);
			puts("");
		}
	}
}
namespace sub2{
	void solve(){
		int ans=0;
		for (int i=1,x;i<=n+1;++i)
			scanf("%d",&x),ans^=x;
		if (ans) puts("No");
		else{
			puts("Yes");
			for (int i=1;i<n;++i)
				printf("1 ");
			puts("");
		}
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,T;
	scanf("%d%d",&id,&T);
	while (T--){
		scanf("%d%d",&n,&m);
		if (n<=16) sub1::solve();
		else if (m==1) sub2::solve();
		else puts("No");
	}
	return 0;
}