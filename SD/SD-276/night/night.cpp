#include<bits/stdc++.h>
using namespace std;
const int N=300;
int c,T;
int n,m;
int a[N],b[N];
int ans[N];
void sub1(){
	cin>>n>>m;
	vector<int>vec;
	vector<int>vec2;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i]; 
	for(int k=0;k<(1<<(n-m));k++){
		int p=k;
		for(int i=n-m;i>=1;i--){
			ans[i]=p&1;
			p>>=1;
		}
		vec.clear();vec2.clear();
		for(int i=1;i<=n;i++)vec.push_back(a[i]);
		for(int i=1;i<=n-m;i++){
			//if(ans[n-m]==1){
				//for(int i=0;i<vec.size();i++)cout<<vec[i]<<" ";
				//cout<<"\n";
			//}
			vec2.clear();
			if(ans[i]==0){
				int p=vec.size();
				for(int j=2;j<p;j++){
					vec2.push_back(vec[j]);
				}
				vec2.push_back(vec[0]^vec[1]);
			}
			if(ans[i]==1){
				int p=vec.size();
				vec2.push_back(vec[p-1]^vec[p-2]);
				for(int j=0;j<p-2;j++){
					vec2.push_back(vec[j]);
				}
			}
			vec.clear();
			for(int i=0;i<vec2.size();i++)vec.push_back(vec2[i]);
		}
		bool fl=1;
		for(int i=0;i<vec2.size();i++){
			if(vec2[i]!=b[i+1]){
				fl=0;
				break;
			}
		}
		if(fl==1){
			//cout<<vec2.size()<<"\n";
			//for(int i=0;i<vec2.size();i++)cout<<vec2[i]<<" ";
			//cout<<"\n";
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<ans[i]+1<<" ";
			}
			cout<<"\n";
			return;
		}
	}
	cout<<"No\n";
	return;
}
void sub2(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	cin>>b[1];
	int ans=0;
	for(int i=1;i<=n;i++)ans^=a[i];
	if(ans==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<n;i++)cout<<"1 ";
		cout<<"\n";
	}
	else cout<<"No\n";
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	if(c<=2){
		while(T--)sub1();
		return 0;
	}
	if(c==3){
		while(T--)sub2();
		return 0;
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
