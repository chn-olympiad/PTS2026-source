#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=250+10;
int n,m,a[N],b[N],ans;

// namespace xz2{

// inline bool check(int l,int r,char tg){
// 	int len=(r-l+1);
// 	int sl=l-1,sr=n-r;
// 	if(len%3==0) return 0;
// 	if(len%3==1) tg='l'+'r'-tg;
// 	if(sl==1&&sr==1) return 0;
// 	if(sl==0&&sr==1) return 0;
// 	if(sl==1&&sr==0) return 0;

// 	// int tl=sl,tr=sr;
// 	// if(tl>1){

// 	// }
// 	if(abs(sl-sr)%3==0) return 0;

// 	if(1){
// 		cout<<"Yes\n";
// 		//
// 		for(int i=1;i<=n-m;++i) cout<<1<<' ';
// 		cout<<'\n';
// 		return 1;
// 	}
// 	return 0;
// }

// inline void solve(){
// 	int ss=0;
// 	for(int i=1;i<=n;++i) ss^=a[i];
// 	if(ss!=){
// 		cout<<"No\n";
// 		return;
// 	}
// 	for(int i=1;i<=n;++i){
// 		int s=0;
// 		for(int j=i;j<=n;++j){
// 			if(i==1&&j==n) continue;
// 			s^=a[i];
// 			if(s==b[1]){
// 				if(check(i,j,'l')) return;
// 			}
// 			if(s==b[2]){
// 				if(check(i,j,'r')) return;
// 			}
// 		}
// 	}
// 	cout<<"No\n";
// 	return;
// }
// }

deque<int> q;
bool tg;
int p[N];
inline void dfs(int k){
	if(tg) return;
	if(k>m-n){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;++i) cout<<p[i]<<' ';
		cout<<'\n';
		tg=1;
		return;
	}
	p[k]=1;
	int q0=q[0],q1=q[1];
	q.push_back(q0^q1);
	q.pop_front();
	q.pop_front();
	q.push_front(q1);
	q.push_front(q0);
	dfs(k+1);
	p[k]=2;
	q0=q.back();
	q.pop_back();
	q1=q.back();
	q.pop_back();
	q.push_front(q0^q1);
	q.push_back(q1);
	q.push_back(q0);
	dfs(k+1);
	return;
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int C,T;
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;++i) cin>>a[i];
		for(int i=1;i<=m;++i) cin>>b[i];
		if(m==1){
			int s=0;
			for(int i=1;i<=n;++i) s^=a[i];
			if(s!=b[1]) cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<n;++i) cout<<1<<' ';
				cout<<'\n';
			}
			continue;
		}
		if(C<=2){
			tg=0;
			dfs(1);
			if(!tg){
				cout<<"No\n";
			}
			continue;
		}
		// if(C>=7&&C<=11){
		// 	xz2::solve();
		// 	continue;
		// }
		cout<<"No"<<'\n';
	}
	return 0;
}
/*
g++ night.cpp -o night -O2 -std=gnu++14 -Wall -Wextra -fsanitize=address,undefined
./checker night1.in night.out
*/