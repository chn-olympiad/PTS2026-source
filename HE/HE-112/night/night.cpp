#include<bits/stdc++.h>
#include<vector>
#include<queue>
using namespace std;
#define int long long
const int man=255;  
int c,T,n,m;
int a[man],b[man];
int ansl[man*man];
void ans3(){
	int ans=a[1];
	for(int i=2;i<=n;i++) ans^=a[i];
	if(ans==b[1]){
		cout<<"Yes"<<endl;
		for(int i=1;i<n;i++) cout<<1<<' ';
		cout<<endl;
	}else cout<<"No"<<endl;
	return;
}
void ans46(){
	int ans=a[1];
	for(int i=2;i<=n;i++) ans^=a[i];
	if(ans==b[1]^b[2]){
		cout<<"Yes"<<endl;
//		cout<<ans<<' '<<(b[1]^b[2])<<endl;
		for(int i=1;i<n;i++) cout<<1<<' ';
		cout<<endl;
	}else cout<<"No"<<endl;
	return;
}
bool check(int x){
	int kkk=x;
	deque<int> q;
	for(int i=1;i<=n;i++) q.push_back(a[i]);
	for(int i=1;i<=(n-m);i++){
//		cout<<!(x%2)+1<<' ';
		if(x%2==1){
			int aa=q.front();q.pop_front();
			int bb=q.front();q.pop_front();
			q.push_back(aa^bb);
		}else{
			int aa=q.back();q.pop_back();
			int bb=q.back();q.pop_back();
			q.push_front(aa^bb);
		}
		x/=2;
	}
//	cout<<endl;
	int num[man];
	for(int i=0;i<m;i++){
		num[i]=q.front();q.pop_front();
//		if(kkk>=0&&kkk<=16)cout<<num[i]<<' ';
	}
//	if(kkk>=0&&kkk<=16)cout<<endl;
	for(int i=0;i<m;i++){
		bool fi=1;
		for(int j=0;j<m;j++){
			if(num[(i+j)%m]!=b[j+1]){
				fi=0;
				break;
			}
//			cout<<"..."<<i<<' '<<j<<' '<<(i+j)%m<<endl;		
		}
		if(fi) return fi;
	}
	return 0;
}
void ans12(){
	if(n==m){
		for(int i=0;i<m;i++){
			bool fi=1;
			for(int j=0;j<m;j++){
				if(a[(i+j)%m+1]!=b[j+1]){
					fi=0;
//					break;
				}
//				cout<<"..."<<i+1<<' '<<j+1<<' '<<(i+j)%m+1<<endl;		
			}
			if(fi){
				cout<<"Yes"<<endl<<endl;
				return;
			}
		}
		cout<<"No"<<endl;
		return;
	}
	for(int i=0;i<=(1<<(n-m-1))+1;i++){
//		cout<<i<<"*\n";
		if(check(i)){
			int tt=i;
			cout<<"Yes"<<endl;
			for(int j=1;j<=(n-m);j++){
				cout<<!(tt%2==1)+1<<' ';
				tt/=2 ;
			}
			cout<<endl;
			return;
		}
	}
	cout<<"No"<<endl;	
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);	
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(c==3){
			ans3();
			continue;
		}
		if(c>=4&&c<=6){
			ans46();
			continue;
		}
		if(c>=1&&c<=2){
			ans12();
		}
	}
	return 0;
} 
//我常常追忆过去 
