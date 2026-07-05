#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=255;
int a[N];
int b[N];
deque<int> dq;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int bh,T;
	cin>>bh>>T;
	while(T--){
		int n,m;
		cin>>n>>m;
		int Snoozing_QwQ=0;
		int Snoozing_QaQ=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			Snoozing_QwQ^=a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
			Snoozing_QaQ^=b[i];
		}
		if(Snoozing_QwQ!=Snoozing_QaQ){
			cout<<"No\n";
			continue;
		}
		if(m==1){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<"1 ";
			}
			cout<<"\n";
			continue;
		}
		bool haveans=0;
		for(int s=0;s<(1<<(n-m));s++){
			for(int i=1;i<=n;i++) dq.push_back(a[i]);
			for(int p=0;p<n-m;p++){
				if((s>>p)&1){
					int u=dq.front();
					dq.pop_front();
					int v=dq.front();
					dq.pop_front();
					dq.push_back(u^v);
				}else{
					int u=dq.back();
					dq.pop_back();
					int v=dq.back();
					dq.pop_back();
					dq.push_front(u^v);
				}
			}
			bool flag=true;
			for(int i=1;i<=m;i++){
				if(dq.front()!=b[i]){
					flag=false;
					break;
				}
				dq.pop_front();
			}
			if(flag){
				cout<<"Yes\n";
				haveans=1;
				for(int p=0;p<n-m;p++){
					cout<<((s>>p)&1 ? 1 : 2)<<" ";
				}
				cout<<"\n";
				break;
			}
		}
		if(!haveans){
			cout<<"No\n";
		}
		
	}
}
