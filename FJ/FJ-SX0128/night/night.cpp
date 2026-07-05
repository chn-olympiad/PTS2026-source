#include<iostream>
using namespace std;
int a[250],b[250],alx[250],arx[250],blx[250],brx[250];
inline int galx(int i){
	return i==-1?0:alx[i];
}
inline int garx(int i,int n){
	return i==n?0:arx[i];
}
inline int gblx(int i){
	return i==-1?0:blx[i];
}
inline int gbrx(int i,int m){
	return i==m?0:brx[i];
}
int main(){
	int c,t;
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		for(int i=0;i<n;i++){
			cin>>a[i];
			alx[i]=galx(i-1)^a[i];
		}
		arx[n-1]=a[n-1];
		for(int i=n-2;i>=0;i--){
			arx[i]=arx[i+1]^a[i];
		}
		for(int i=0;i<m;i++){
			cin>>b[i];
			blx[i]=gblx(i-1)^b[i];
		}
		brx[m-1]=b[m-1];
		for(int i=m-2;i>=0;i--){
			brx[i]=brx[i+1]^b[i];
		}
		if(arx[0]!=brx[0]){
			cout<<"No"<<endl;
			continue;
		}
		for(int i=0;i<=m;i++){
			for(int j=0;j+i<=m;j++){
				int xn=n-(m-i-j),ijx=gblx(i-1)^gbrx(m-j,m);
				for(int k=0;k<=xn;k++){
					int kr=xn-k,akx=galx(k-1)^garx(n-kr,n);
					if(akx==ijx){
						cout<<"Yes"<<endl;
						for(int i=m;i<n;i++)cout<<"1 ";
						cout<<endl;
						goto fe;
					}
				}
			}
		}
		cout<<"No"<<endl;
		fe:;
	}
	return 0;
}
