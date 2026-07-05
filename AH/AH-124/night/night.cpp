#include<bits/stdc++.h>
using namespace std;
int c,T,n,m;
const int N=300;
int a[N],b[N];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(c<=2){
		/*
			int op=0,ans;
			for(int sta=0;sta<(1<<(n-m));sta++){
				if(check(sta)){
					op=1;
					ans=sta;
					break;
				}
			}
			if(op){
				Ot(sta);
			}else{
				cout<<"No\n";
			}
			continue;
			*/
		}else{
			if(c<=3){
				int h=0;
				for(int i=1;i<=n;i++){
					h^=a[i];
				}
				if(h==b[1]){
					cout<<"Yes\n";
					for(int i=1;i<=n-m;i++){
						cout<<1<<' ';
					}
					cout<<'\n';
				}else{
					cout<<"No\n";
				}
			}
		}
	}
	return 0;
}
