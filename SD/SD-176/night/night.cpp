#include<iostream>
using namespace std;

const int MAXN=260;

int n,m,a[MAXN],b[MAXN],c[MAXN*10];

bool ck(int ans){
	int l=MAXN*5;int r=l+n-1;
	for(int i=1;i<=n;i++) c[l+i-1]=a[i];
	for(int i=0;i<n-m;i++){
		if((ans>>i)&1){
			c[--l]=c[r]^c[r-1];
			r-=2;
		}else{
			c[++r]=c[l]^c[l+1];
			l+=2;
		}
	}
	for(int i=1;i<=m;i++) if(b[i]^c[l+i-1]) return 0;
	return 1;
}

void mian(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n>20){
		int x=0;
		for(int i=1;i<=n;i++) x^=a[i];
		if(x==b[1]){
			cout<<"Yes"<<endl;
			for(int i=0;i<n-m;i++) cout<<1<<' ';
			cout<<endl;
		}else{
			cout<<"No"<<endl;
		}
		return;
	}
	for(int ans=0;ans<(1<<(n-m));ans++){
		if(ck(ans)){
			cout<<"Yes"<<endl;
			for(int i=0;i<n-m;i++) cout<<((ans>>i)&1)+1<<' ';
			cout<<endl;
			return;
		}
	}
	cout<<"No"<<endl;
	return;
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t;cin>>t>>t;while(t--) mian();
	return 0;
}
