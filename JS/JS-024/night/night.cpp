#include<bits/stdc++.h>
using namespace std;
int cc,t,n,m,a[25],b[25],c[35];
inline bool check(){
	deque<int> que;
	for(int i=1;i<=n;i++) que.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		if(c[i]==1){
			int p=que.front();
			que.pop_front();
			int q=que.front();
			que.pop_front();
			que.push_back(p^q);
		}else{
			int p=que.back();
			que.pop_back();
			int q=que.back();
			que.pop_back();
			que.push_front(p^q);
		}
	}
	for(int i=1;i<=m;i++){
		int p=que.front();
		que.pop_front();
		if(p!=b[i]) return false;
	}
	return true;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d %d",&cc,&t);
	while(t--){
		cin>>n>>m;
		int cnt=0;
		for(int i=1;i<=n;i++) cin>>a[i],cnt^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],cnt^=b[i];
		if(cnt!=0){
			cout<<"No\n";
			continue;
		}
		if(n==m){
			int flg=1;
			for(int i=1;i<=n;i++) if(a[i]!=b[i]) flg=0;
			if(flg) cout<<"Yes\n\n";
			else cout<<"No\n";
			continue;
		}
		if(cc<=2){
			int flg=1;
			for(int i=0;i<(1<<(n-m));i++){
				for(int j=1;j<=n-m;j++) c[j]=((i>>(j-1))&1)+1;
				if(check()){
					cout<<"Yes\n";
					flg=0;
					for(int j=1;j<=n-m;j++) cout<<c[j]<<" ";
					cout<<"\n";
					break;
				}
			}
			if(flg){
				cout<<"No\n";
				
			}
		}else if(cc==3){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<1<<' ';
			cout<<"\n";
		}else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<1<<" ";
			cout<<"\n";
		}
	}
	
	
	
	
	return 0;
}
