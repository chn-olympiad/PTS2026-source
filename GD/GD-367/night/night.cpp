#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=260,mod=998244353;
int tn;
int n,m,a[N],b[N];
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(tn<=2){
		for(int mask=0;mask<(1<<(n-m));mask++){
			deque<int>q;
			for(int i=1;i<=n;i++)q.push_back(a[i]);
			for(int i=0;i<n-m;i++){
				if((mask>>i)&1){
					int s=q.back();
					q.pop_back();
					int t=q.back();
					q.pop_back();
					q.push_front(s^t);
				}
				else{
					int s=q.front();
					q.pop_front();
					int t=q.front();
					q.pop_front();
					q.push_back(s^t);
				}
			}
			bool flag=1;
			for(int i=1;i<=m;i++){
				if(q.front()!=b[i])flag=0;
				q.pop_front();
				if(!flag)break;
			}
			if(flag){
				puts("Yes");
				for(int i=0;i<n-m;i++)cout<<((mask>>i)&1)+1<<' ';
				puts("");
				return;
			}
		}
		puts("No");
		return;
	}
	if(m==1){
		int sum=0;
		for(int i=1;i<=n;i++)sum^=a[i];
		if(sum!=b[1]){
			puts("No");
			return;
		}
		puts("Yes");
		for(int i=1;i<=n-m;i++)cout<<"1 ";
		puts("");
	}
	puts("No");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int _;
	cin>>tn>>_;
	while(_--)solve();
	return 0;
}
