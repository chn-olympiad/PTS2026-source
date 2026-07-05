#include <bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N],s[N],n,m,ans[N];
deque <int> p;
bool dfs(){
	if (p.size()==m){
		int op=p.size();
		for (int _=1;_<=op;++_){
			int x=p.front();
			p.pop_front();
			p.push_back(x);
			if (x!=b[_]) return 0;
		}
		return 1;
	} 
	int x=p.front(),y;
	p.pop_front();
	y=p.front();
	p.pop_front();
	p.push_back(x^y);ans[n-p.size()]=1;
	if (dfs()) return 1;
	p.pop_back();
	p.push_front(y);
	p.push_front(x);
	x=p.back();
	p.pop_back();
	y=p.back();
	p.pop_back();
	p.push_front(x^y);ans[n-p.size()]=1;
	if (dfs()) return 1;
	p.pop_front();
	p.push_back(y);
	p.push_back(x);
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin >>c>>t;
	while (t--){
		cin >>n>>m;
		p.clear();
		for (int i=1;i<=n;++i) cin >>a[i],s[i]=s[i-1]^a[i],p.push_back(a[i]);
		for (int j=1;j<=m;++j) cin >>b[j];
		if (m==1){
			if (s[n]==b[1]){
				cout <<"Yes\n";
				for (int i=1;i<n;++i) cout <<"1 ";
			}else cout <<"No\n";
		}
		else{
			if (dfs()){
				cout <<"Yes\n";
				for (int i=1;i<=n-m;++i) cout <<ans[i]<<' ';
				cout <<endl;
			}else cout <<"No\n";
		}
//		else if (m==2){
//			bool flag=0;
//			for (int i=1;i<=n;++i){
//				for (int j=i;j<=n;++j){
//					if ((s[j]^s[i-1])==b[1]){
//						if (i==2) 
//						cout <<"Yes\n";
//						
//					}
//				}
//				if (flag) break;
//			}
//			if (!flag) cout <<"NO\n";
//		}
		
	}
	return 0;
}
