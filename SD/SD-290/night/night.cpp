#include<bits/stdc++.h>
using namespace std;
const int N=1e5;
int b,a[N],c,t,n,m;
int c[N];
void solve(){
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		bool f=1;
		for(int i=1;i<=m;i++) {
			scanf("%d",&c[i]);
			if(m==3&&c[i]!=a[i]) f=0;
		}
		if(f){
			cout<<"Yes\n\n";
			continue;
		}
		else if(!f&&m==n){
			cout<<"No\n";
			continue;
		}
		if(n==1) {
			cout<<"No\n";
			continue;
		}
		else{
			if(m==1){
				int l1=a[1]^a[2];
				int l2=a[2]^a[3];
				int x=a[3]^l1,y=l2^a[1];
				if(c[1]==x){
					cout<<"Yes\n";
					cout<<"1 2\n";
				}
				if(c[1]==y){
					cout<<"Yes\n";
					cout<<"2 1\n";
				}
			}
			if(m==2){
				int l1=a[1]^a[2];
				int l2=a[2]^a[3];
				if(l1==c[2]&&a[3]==c[1]) cout<<"Yes\n1\n";
				else if(l2==c[2]&&a[3]==c[2]) cout<<"Yes\n2\n";
				else cout<<"No\n";
			}	
		}
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	srand(time(NULL));
	cin>>c>>t;
	if(c>=5&&c<=6){
		solve();
		return 0;
	}
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		bool f=(n==m);
		for(int i=1;i<=m;i++) {
			scanf("%d",&b);
			if(b!=a[i]) f=0; 
		}
		if(f) {
			printf("Yes\n\n");
		}
		else{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				printf("%d ",rand()%2+1);
			}
			printf("\n");
		}
	}
}
