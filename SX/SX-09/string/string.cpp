#include<bits/stdc++.h>
#define N 210
using namespace std;
int a[N];
int n,k;
namespace _1_3_{
	int b[20];
	bool find(int m){
		for(int i=0;i<1<<m;++i){
			for(int j=1;j<=m;++j) b[j]=(i>>(j-1)&1);
			bool sub=0;
			for(int l=1;l+n-1<=m;++l){
				bool v=1;
				for(int r=l;r<=l+n-1;++r) if(b[r]!=a[r-l+1]) v=0;
				sub|=v;
			}
			if(!sub) continue;
			int cnt=0;
			for(int l=1;l<=m;++l){
				for(int r=l;r<=m;++r){
					if(r-l+1>n) break;
					if(b[r]==a[r-l+1]){
						if(r-l+1<n) cnt++;
						continue;
					}
					else{
						if(b[r]<a[r-l+1]) cnt+=m-r+1;
						break;
					}
				}
			}
			if(cnt==k){
				for(int j=1;j<=m;++j) cout<<b[j];cout<<'\n';
				return 1;
			}
		}
		return 0;
	}
	void solve(){
		cin>>n>>k;
		for(int i=1;i<=n;++i){
			char ch;
			cin>>ch;
			a[i]=ch^'0';
		}
		for(int i=n;i<=15;++i){
			if(find(i)) return;
		}
		cout<<"Impossible\n";
	}
}
namespace _4_6_{
	const int inf=1e8;
	int f[3005],g[3005],w[3005];
	stack<int> st;
	void solve(){
		cin>>n>>k;
		for(int i=1;i<=n;++i){
			char ch;
			cin>>ch;
			a[i]=ch^'0';
		}
		int m;
		for(m=1;;++m){
			if(m<=n-1) w[m]=m*(m+1)/2;
			else w[m]=n*(n-1)/2+(m-n+1)*(n-1);
			if(w[m]>k) break;
		}
		m--;
		for(int i=0;i<=k;++i) f[i]=inf;
		for(int i=n;i<=m;++i) f[w[i]]=i+1,g[w[i]]=i;
		for(int i=1;i<=m;++i){
			for(int j=w[i];j<=k;++j){
				if(f[j-w[i]]+i+1<f[j]){
					f[j]=f[j-w[i]]+i+1;
					g[j]=i;//i*0
				}
			}
		}
		if(f[k]==inf){
			cout<<"Impossible\n";
			return;
		}
		int x=k;
		while(x){
			st.push(1);
			for(int i=1;i<=g[x];++i) st.push(0);
			x-=w[g[x]];
		}
		while(st.size()>1){
			cout<<st.top();
			st.pop();
		}
		st.pop();
		cout<<'\n';
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,T;
	cin>>c>>T;
	if(c<=3){
		using namespace _1_3_;
		while(T--) solve();
	}
	if(4<=c&&c<=6){
		using namespace _4_6_;
		while(T--) solve();
	}
	return 0;
}