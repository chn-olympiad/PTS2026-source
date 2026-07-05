#include<bits/stdc++.h>
using namespace std;
long long c,t,n,m,a[310],b[310],q[310],d[1010],f = 0;
long long ans[310];
inline void dfs(long long top){
	if(f) return;
	if(top==n-m){
		for(int i = n+1;i<=2*n;i++) d[i] = a[i-n];
		int head = n+1,tail = 2*n;
		for(int i = 1;i<=top;i++){
			if(q[i]==1) d[++tail] = d[head]^d[head+1],head+=2;
			else d[--head] = d[tail]^d[tail-1],tail-=2; 
		}
		bool ok = 1;
		for(int i = head;i<=tail;i++){
			if(d[i]!=b[i-head+1]) ok = 0;
		}
		if(ok){
			f = 1;
			for(int i = 1;i<=top;i++){
				ans[i] = q[i];
			}
		}
		return;
	}
	q[top+1] = 1;
	dfs(top+1);
	q[top+1] = 2;
	dfs(top+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld %lld",&c,&t);
	while(t--){
		scanf("%lld %lld",&n,&m);
		for(int i = 1;i<=n;i++){
			scanf("%lld",&a[i]);
		}
		bool ok = 1;
		for(int i = 1;i<=m;i++){
			scanf("%lld",&b[i]);
			if(b[i]!=a[i]) ok = 0;
		}
		if(ok){
			cout<<"Yes\n\n";
			continue;
		}
		if(m==1){
			long long sum = 0;
			for(int i = 1;i<=n;i++){
				sum^=a[i];
			}
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i = 1;i<=n-m;i++) cout<<1<<" ";
				cout<<endl;
			}
			else{
				cout<<"No\n";
			}
		}
		else{
			if(c<=2){
				f = 0;
				dfs(0);
				if(f){
					cout<<"Yes\n";
					for(int i = 1;i<=n-m;i++){
						cout<<ans[i]<<" ";
					}
					cout<<endl;
				}
				else cout<<"No\n";
			}
			else{
				cout<<"No\n";
			}
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
