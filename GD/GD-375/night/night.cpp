#include<bits/stdc++.h>
#define int long long 
using namespace std;

int n,m;
int a[310],b[310];
int c,t,sum[50];

signed main( ){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		bool F=0;
		cin>>n>>m;
		int sqq=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			sqq^=a[i];
		} 
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n==m){
			bool qzx=0;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					cout<<"No"<<endl;
					qzx=1;
					break;
				}
			}
			if(!qzx){
				cout<<"Yes"<<endl<<endl;
			}
			continue;
		}
		if(m==1){
			if(b[1]==sqq){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-1;i++) cout<<1<<" ";
				continue;
			}
			else{
				cout<<"No"<<endl;
				continue;
			}
		}
		for(int i=0;i<(1<<(n-m));i++){
			deque<int>q;
			for(int j=1;j<=n;j++) q.push_back(a[j]);
			for(int j=n-m-1;j>=0;j--){
				if(!(1&(i>>j))){
					int x=q.front();
					q.pop_front();
					int y=q.front();
					q.pop_front();
					q.push_back(x^y);
				}
				else{
					int x=q.back();
					q.pop_back();
					int y=q.back();
					q.pop_back();
					q.push_front(x^y);
				}
			}
			bool flag=1;
			for(int j=1;j<=m;j++){
//				cout<<q.front()<<" "<<b[j]<<endl; 
				if(q.front()==b[j]){
					q.pop_front();
				}
				else{
					flag=0;
					break;
				}	
			}
			if(flag){
				cout<<"Yes"<<endl;
				for(int j=n-m-1;j>=0;j--){
					if(1&(i>>j)){
						cout<<2<<" ";
					}
					else{
						cout<<1<<" ";
					}
				}cout<<endl;
				F=1;
			}
			if(F==1) break;
		}
		if(F==0){
			cout<<"No"<<endl;
		}
	}
	
	return 0;
}
/*
0 5
3 2
3 4 2
6 3
*/
