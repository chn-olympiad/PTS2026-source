#include <bits/stdc++.h>
#define int long long
using namespace std;

int n,m;
int A[105],B[105];

deque<int> a;

bool check(int x){
	a.clear();
	for(int i=1;i<=n;i++)
		a.push_back(A[i]);
	for(int i=1;i<=(n-m);i++){
		if((x&1)==0){
			int x=a.front(); a.pop_front();
			int y=a.front(); a.pop_front();
			a.push_back(x^y);
		}else{
			int x=a.back(); a.pop_back();
			int y=a.back(); a.pop_back();
			a.push_front(x^y);
		}
		x>>=1;
	}
	
	for(int i=1;i<=m;i++){
		if(B[i]!=a.front()) return 0;
		a.pop_front();
	}
	return 1;
}

int c,T;

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>A[i];
		for(int i=1;i<=m;i++) cin>>B[i];
		
		for(int i=0;i<(1<<(n-m));i++){
//			cerr<<i<<' ';
			if(check(i)){
				cout<<"Yes\n";
				for(int j=0;j<(n-m);j++){
					cout<<((i>>j)&1)+1<<' ';
				}
				cout<<'\n';
				goto END;
			}
		}
		cout<<"No\n";
		END:;
	}
	return 0;
}