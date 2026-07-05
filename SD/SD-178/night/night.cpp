#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=1e5+5;
int C,T,n,m,a[N],b[N],c[N];
deque<int>q;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(C==3){
			int p=1;
			for(int i=1;i<=n;i++){
				p=p^a[i];
			}
			if(p==b[1]){
				cout<<"Yes"<<endl;
				for(int i=1;i<n;i++){
					cout<<1<<" ";
				}
				cout<<endl;
			}else{
				cout<<"No"<<endl;
			}
			continue;
		}
		int p=(n-m);
		bool ddd=1;
		for(int s=0;s<(1<<p);s++){
			for(int i=0;i<p;i++){
				if(s&(1<<i)){
					c[i+1]=1;
				}else{
					c[i+1]=2;
				}
			}
			q.clear();
			for(int i=1;i<=n;i++){
				q.push_back(a[i]);
			}
			for(int i=1;i<=p;i++){
				if(c[i]==1){
					int aa=q.front();
					q.pop_front();
					int ab=q.front();
					q.pop_front();
					aa=aa^ab;
					q.push_back(aa);
				}else{
					int aa=q.back();
					q.pop_back();
					int ab=q.back();
					q.pop_back();
					aa=aa^ab;
					q.push_front(aa);
				}
			}
			bool dd=1;
			for(int i=1;i<=m;i++){
				if(b[i]!=q[i-1]){
					dd=0;
					break;
				}
			}
			if(dd){
				cout<<"Yes"<<endl;
				for(int i=1;i<=p;i++){
					cout<<c[i]<<" ";
				}
				cout<<endl;
				ddd=0;
				break;
			}
		}
		if(ddd){
			cout<<"No"<<endl;
		}
	}
	return 0;
}
//Win@2026SX_Day1#AK!
