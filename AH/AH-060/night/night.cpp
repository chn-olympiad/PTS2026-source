#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,m;
int a[255],b[255];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(C==3){
			int x=0;
			for(int i=1;i<=n;i++) x^=a[i];
			if(x==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<1<<' ';
				cout<<'\n';
			}else cout<<"No\n";
			continue; 
		}
		if(C<=2){
			bool pd=0;
			deque<int> x,y,z;
			for(int i=1;i<=n;i++) x.push_back(a[i]);
			for(int i=1;i<=m;i++) z.push_back(b[i]);
			for(int k=0;k<(1<<(n-m));k++){
				y=x;
				for(int i=1;i<=n-m;i++){
					if(((k>>i-1)&1)==0){
						int p=y.front();y.pop_front();
						int q=y.front();y.pop_front();
						y.push_back(p^q);
					}else{
						int p=y.back();y.pop_back();
						int q=y.back();y.pop_back();
						y.push_front(p^q);
					}
				}
				if(y==z){
					cout<<"Yes\n";
					cerr<<k<<'\n';
					for(int i=1;i<=n-m;i++){
						if(((k>>i-1)&1)==0) cout<<1<<' ';
						else cout<<2<<' ';
					}
					cout<<'\n';
					pd=1;
					break;
				}
//for(int v:y) cerr<<v<<' ';
				//cerr<<'\n';
			}
			if(!pd) cout<<"No\n";
			continue;
		}
	}
	return 0;
}
