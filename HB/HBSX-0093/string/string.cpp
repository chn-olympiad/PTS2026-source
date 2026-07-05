#include<bits/stdc++.h>
using namespace std;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int c,T;
	cin>>c;
	cin>>T;
	if(4<=c&&c<=6){
		while(T--){
			int n,k;
			cin>>n>>k;
			string s;
			cin>>s;
			int ans=n*(n+1)/2-1;
			k-=ans;
			if(k<0){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=n;i++){
				cout<<"0";
			}
			for(int i=1;i<=k/(n-1);i++){
				cout<<"0";
			}
			k=k%(n-1);
			if(k!=0) k+=n-1;
			while(k!=0){
				int tmp=(int)floor(sqrt(k*2));
				if(tmp*(tmp+1)/2>k){
					tmp--;
				}
				cout<<"1";
				for(int i=1;i<=tmp;i++){
					 cout<<"0";
				}
				k-=tmp*(tmp+1)/2;
			}
			cout<<"\n";
		}
	}
}
