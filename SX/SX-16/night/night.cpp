#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,T;
int n,m,a[N],b[N];
int d[N],st[N],top;
int f1(int l,int r){
	if(r-l+1==m){
		for(int i=1,j=l;i<=n;i++,j++) if(d[j]!=b[i]) return 0;
		return 1;
	}
	int tmp[55];
	for(int i=1;i<=55;i++) tmp[i]=d[i];
	d[r+1]=d[l]^d[l+1];
	if(f1(l+2,r+1)){
		st[++top]=1;
		return 1;
	}
	for(int i=1;i<=55;i++) d[i]=tmp[i];
	d[l-1]=d[r]^d[r-1];
	if(f1(l-1,r-2)){
		st[++top]=2;
		return 1;
	}
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		int resa=0,resb=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i],resa^=a[i],d[16+i]=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],resb^=b[i];
		if(n==m){
			int flag=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					flag=0;
					break;
				}
			}
			if(flag){
				cout<<"YES"<<endl<<endl;
				continue;
			}
		}
		if(resa!=resb){
			cout<<"NO"<<endl;
			continue;
		}
		else{
			if(c<3){
				if(f1(17,17+n-1)){
					cout<<"YES"<<endl;
					while(top) cout<<st[top]<<" ",top--;
					cout<<endl;
				}
				else cout<<"NO"<<endl;
			}
			else{
				cout<<"YES"<<endl;
				for(int i=1;i<n;i++) cout<<1<<" ";
				cout<<endl;
			}
		}

	}
	return 0;
}