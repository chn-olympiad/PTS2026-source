#include<iostream>
using namespace std;
const int N=255;
int c,t,n,m,a[N],b[N],f[N];
void YES(){
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++) cout<<"1 ";
	cout<<endl;
}
void solve1(){
	for(int s=0;s<(1<<n-m);s++){
		for(int i=1;i<=n;i++) f[i+n]=a[i];
		int l=n+1,r=2*n,ok=1;
		for(int i=0;i<n-m;i++){
			if(s>>i&1) f[++r]=f[l]^f[l+1],l+=2;
			else f[--l]=f[r]^f[r-1],r-=2;
		}
		for(int i=1;i<=m;i++){
			if(b[i]!=f[i+l-1]) ok=0; 
		}
		if(ok){
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++){
				if(s>>i&1) cout<<"1 ";
				else cout<<"2 ";
			}
			cout<<"\n";
			return;
		}
	}
	cout<<"No\n";
}
void solve2(){
	for(int i=1;i<=n;i++) b[1]^=a[i];
	if(b[1]) cout<<"No\n";
	else YES();
}
void solve3(){
	if(n%3==0){
		int x=0;
		for(int i=3;i<=n;i+=3){
			x=0;
			for(int j=i;j>=1;j--){
				x^=a[j];
				if(j%3!=1&&x==b[1]){
					YES();return;
				}
			}
		}
		x=0;
		for(int j=n;j>=1;j--){
			x^=a[j];
			int y=0;
			if(j%3==1) continue;
			for(int i=3;;i+=3){
				if((x^y)==b[1]){
					YES();
					return;
				}
				y^=a[i]^a[i-1]^a[i-2];
				if(i>=j) break;
			}
		}
	}
	if(n%3==1){
		int x=0;
		for(int i=2;i<=n;i+=3){
			x=0;
			for(int j=i;j>=1;j--){
				x^=a[j];
				if(j%3!=0&&x==b[1]){
					YES();return;
				}
			}
		}
		x=0;
		for(int j=n;j>=1;j--){
			x^=a[j];
			int y=a[1]^a[2];
			if(j%3==0||j<=2) continue;
			for(int i=5;;i+=3){
				if((x^y)==b[1]){
					YES();
					return;
				}
				y^=a[i]^a[i-1]^a[i-2];
				if(i>=j) break;
			}
		}
	}
	if(n%3==2){
		int x=0;
		for(int i=1;i<=n;i+=3){
			x=0;
			for(int j=i;j>=1;j--){
				x^=a[j];
				if(j%3!=2&&x==b[1]){
					YES();return;
				}
			}
		}
		x=0;
		for(int j=n;j>=1;j--){
			x^=a[j];
			int y=a[1];
			if(j%3==2||j<=1) continue;
			for(int i=4;;i+=3){
				if((x^y)==b[1]){
					YES();
					return;
				}
				y^=a[i]^a[i-1]^a[i-2];
				if(i>=j) break;
			}
		}
	}
	cout<<"No\n";
}
void solve(){
	cin>>n>>m;
	int x=0;
	for(int i=1;i<=n;i++) cin>>a[i],x^=a[i];
	for(int i=1;i<=m;i++) cin>>b[i],x^=b[i];
	if(x){cout<<"No\n";return;}
	if(c<=2) solve1();
	else if(c==3) solve2();
	else if(c<=6) solve3();
	else YES();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;while(t--) solve();
}
