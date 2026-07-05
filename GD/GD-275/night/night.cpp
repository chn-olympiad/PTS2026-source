#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<queue>
using namespace std;
typedef long long ll;
const int N=255;
int T,n,m,a[N],b[N];
deque<int>q;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			for(int i=2;i<=n;i++)a[1]^=a[i];
			if(a[1]==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<1<<" ";cout<<"\n";
			}else cout<<"No\n";
		}else{
			bool Flag=0;
			for(int i=0;i<(1<<(n-m));i++){
				while(!q.empty())q.pop_back();
				for(int j=1;j<=n;j++)q.push_back(a[j]);
				for(int j=1;j<=n-m;j++)if((i>>(j-1))&1){
					int x=q.back();q.pop_back();q.push_front(x^q.back());q.pop_back();
				}else{
					int x=q.front();q.pop_front();q.push_back(x^q.front());q.pop_front();
				}
				bool flag=0;
				for(int j=1;j<=m;j++){
					if(q.front()!=b[j])flag=1;
					q.pop_front();
				}
				if(!flag){
					cout<<"Yes\n";Flag=1;
					for(int j=1;j<=n-m;j++)cout<<1+((i>>(j-1))&1)<<" ";cout<<"\n";
					break;
				}
			}
			if(!Flag)cout<<"No\n";
		}
	}
	return 0;
}
