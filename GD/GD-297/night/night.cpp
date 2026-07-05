#include<bits/stdc++.h>
using namespace std;
int ha,ti,a[1010],b[1010],li[1010],nx[1010],la[1010],p,c,t,n,m;

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);cout.tie(nullptr);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		bool fla=0;
		for(int s=0;s<(1<<(n-m));s++){
			p=0;
			for(int i=1;i<=n;i++){
				li[++p]=a[i];
				la[p]=p-1;
				nx[p-1]=p;
			}
			ha=1,ti=p;
			nx[0]=0;
			la[1]=1;
			for(int i=0;i<n-m;i++){
				if((s>>i)&1){
					int now=li[ti];
					ti=la[ti];
					now^=li[ti];
					ti=la[ti];
					la[ha]=++p;
					li[p]=now;
					ha=la[ha];
				}else{
					int now=li[ha];
					ha=nx[ha];
					now^=li[ha];
					ha=nx[ha];
					nx[ti]=++p;
					li[p]=now;
					ti=nx[ti];
				}
			}
			int fg=1;
			for(int i=ha,j=1;i!=ti&&j<=m;i=nx[i],j++){
				if(li[i]!=b[j]){
					fg=0;
					break;
				}
			}
			if(fg){
				fla=1;
				cout<<"Yes\n";
				for(int i=0;i<n-m;i++){
					if((s>>i)&1){
						cout<<2<<' ';
					}else{
						cout<<1<<' ';
					}
				}
				cout<<'\n';
			}
		}
		if(!fla){
			cout<<"No\n";
		}
	}
}
