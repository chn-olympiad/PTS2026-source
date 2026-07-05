#include<bits/stdc++.h>
using namespace std;
int t,T;
int n,m,a[1005],b[1005],c[1005];
int o=300,p=300,q=300,r=300;
int xo(int a,int b){
	int c=0;
	return a^b;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>t>>T;
	while(T--){
		o=p=q=r=300;
		for(int i=1;i<=1002;i++){
			a[i]=b[i]=c[i]=0;
		}
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		for(p=300;p<=300+n;p++){
			a[p]=a[p-300+1];
		}
		q=o,r=p;
//		for(r=300;r<=300+n;r++){
//			b[r]=b[r-300+1];
//		}
		bool flag=false;
		for(int i=o;i<=p;i++){
			if(a[i]!=b[i-o+1]){
				break;
			}
			if(i==p){
				cout<<"Yes"<<endl<<endl;
				flag=true;
				break;
			}
		}
		if(flag){
			continue;
		}
		for(int i=0;i<=1<<(n-m)-1;i++){
			q=o,r=p;
			for(int vv=o;vv<=p;vv++){
				c[vv]=a[vv];
			}
			for(int j=1;j<=n-m;j++){
				if(i&(1<<(j-1))){
					c[++r]=xo(c[q],c[q+1]);
					q++;
					q++;
				}
				else{
					c[--q]=xo(c[r],c[r-1]);
					r--;
					r--;
				}
			}
			for(int i=q;i<=r;i++){
				if(c[i]!=b[i-q+1]){
					break;
				}
				if(i==r){
					flag=true;
					cout<<"Yes"<<endl;
					for(int j=1;j<=n-m;j++){
						if(i&1<<(j-1)){
							cout<<1<<" ";
						}
						else{
							cout<<2<<" ";
						}
					}
					cout<<endl;
				}
			}
			if(flag){
				break;
			}
		}
		if(!flag){
			cout<<"No"<<endl;
		}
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

*//*
Yes

Yes
2
Yes
1 1
No
Yes
2 1 2 1 1

*/
