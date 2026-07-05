#include <bits/stdc++.h>
#define pii pair<int,int>
#define pb emplace_back
#define mk make_pair
#define ll long long
#define se second
#define fi first
#ifdef int
#define inf (int)(1e18+10)
#else
#define inf (int)(1e9+10)
#endif
using namespace std;
const int Max=2e5+10;
const int mod=998244353;
const double eps=1e-9;

int read(){
	int res=0,v=1;char c=getchar();
	while(c<'0'||c>'9'){v=(c=='-'?-1:1);c=getchar();}
	while(c>='0'&&c<='9'){res=(res<<1)+(res<<3)+(c^48);c=getchar();}
	return res*v;
}


int C,T,n,m,a[Max],b[Max];

namespace Baoli{
	
	int tag=0,ans[Max];
	int num;deque<int>x;
	
	void chk(){
		x.clear();
		for(int i=1;i<=n;++i)x.push_back(a[i]);
		for(int i=1;i<=num;++i){
			int A,B;
			if(ans[i]==1){
				A=x.front();x.pop_front();
				B=x.front();x.pop_front();
				x.push_back(A^B);
			}else{
				A=x.back();x.pop_back();
				B=x.back();x.pop_back();
//				cout << A << ' ' << B << '\n';
				x.push_front(A^B);
			}
		}
		int tot=0;
		for(auto p:x){
			++tot;
			if(b[tot]!=p)return;
		}
		tag=1;
	}
	
	void dfs(int dep){
		if(tag)return;
		if(dep==num+1){
			chk();return;
		}
		ans[dep]=1;dfs(dep+1);
		if(tag)return;
		ans[dep]=2;dfs(dep+1);
	}
	
	void work(){
		num=n-m;
		tag=0;if(n==m)tag=1;
		dfs(1);
		if(tag){
			cout << "Yes\n";
			for(int i=1;i<=num;++i){
				cout << ans[i] << ' ';
			}
			cout << '\n';
		}else{
			cout << "No\n";
		}
		
	}
	
}


namespace SubA{
	
	int sum[Max];
	
	
	
	void work(){
		for(int i=1;i<=n;++i){
			sum[i]=sum[i-1]^a[i];
		}
		for(int l=1;l<=n;++l){
			for(int r=l;r<=n;++r){
				if((sum[r]^sum[l-1])==b[1]){
					cout << "Yes\n";
					for(int i=1;i<=n-m;++i){
						cout << 1 << ' ';
					}
					cout << "\n";
					return;
				}
				if((sum[r]^sum[l-1])==a[1]){
					cout << "Yes\n";
					for(int i=1;i<=n-m;++i){
						cout << 1 << ' ';
					}
					cout << "\n";
					return;
				}
			}
		}
		cout << "No\n";
	}
	
}

void work(){
	n=read();m=read();int A=0,B=0;
	for(int i=1;i<=n;++i)a[i]=read(),A^=a[i];
	for(int j=1;j<=m;++j)b[j]=read(),B^=b[j];
	if(A!=B){cout << "No\n";return;}
	if(n<=16)Baoli::work();
	else{
		if(m==1){
			cout << "Yes\n";
			for(int i=1;i<=n-m;++i)cout << 1 << ' ';
			cout << '\n';
		}else{
			if(m==2){
				SubA::work();
				return;
			}
			if(n%3==0){
				cout << "Yes\n";
				for(int i=1;i<=n-m;++i){
					cout << 1 << ' ';
				}
				cout << '\n';
			}else{
				cout << "No\n";
			}
		}
	}
	
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=read();T=read();
	while(T--)work();
	
	
	return 0;
}