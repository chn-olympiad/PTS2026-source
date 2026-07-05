#include<bits/stdc++.h>
using namespace std;
int a[1010],b[1010];
deque<int>q;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(c==3){
			int sum=0;
			for(int i=1;i<=n;i++){
				sum^=a[i];
			}
			if(sum!=b[0])cout<<"No"<<endl;
			else{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)cout<<1<<' ';
				cout<<endl;
			}
		}else if(c<=2){
			int ans=0;
			for(int i=0;i<(1<<n-m);i++){
				for(int i=1;i<=n;i++)q.push_back(a[i]);
				for(int j=1;j<=n-m;j++){
					if((i>>j-1)&1){
						int x=q.front();
						q.pop_front();
						int y=q.front();
						q.pop_front();
						q.push_back(x^y);
					}else{
						int x=q.back();
						q.pop_back();
						int y=q.back();
						q.pop_back();
						q.push_front(x^y);
					}
				}
				int f=0;
				for(int j=1;j<=m;j++){
					if(b[j]!=q.front()){
						f=1;
						break;
					}
					q.pop_front();
				}
				if(!f){
					ans=1;
					cout<<"Yes"<<endl;
					for(int j=1;j<=n-m;j++){
						if((i>>j-1)&1)cout<<1<<' ';
						else cout<<2<<' ';
					} 
					cout<<endl;
					break;
				}
				while(!q.empty())q.pop_front();
			}
			if(!ans)cout<<"No"<<endl;
		}
	}
	return 0;
}

