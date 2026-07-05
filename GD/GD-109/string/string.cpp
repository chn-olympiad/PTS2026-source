#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=205;
int a[N],b[17],n,k;
void js(){
	for(int l=n;l<=15;l++){
		for(int i=0;i<(1<<l);i++){
			for(int j=1;j<=l;j++){
				b[j]=(i>>(j-1))&1;
			}
			bool flag=0;
			int c=0;
			for(int j=1;j<=l;j++){
				int d=0;
				while(d<=min(n-1,l-j)&&a[1+d]==b[j+d]){
					d++;
					c++;
				}
				if(d>=n){
					flag=1;
					c--;
				}
				if(a[1+d]>b[j+d]){
					c+=l-(j+d)+1;
				}
			}
			if(c==k&&flag){
				for(int j=1;j<=l;j++){
					cout<<b[j];
				}
				cout<<"\n";
				return ;
			}
		}
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int id,t;
	cin>>id>>t;
	while(t--){
		cin>>n>>k;
		bool f0=0,f1=0;
		for(int i=1;i<=n;i++){
			char x;
			cin>>x;
			a[i]=x-'0';
			if(a[i]){
				f1=1;
			}else{
				f0=1;
			}
		}
		if(id<=3){
			js();
			continue;
		}
		if(!f1){
			int x=n*(n+1)/2-1;
			if(k<x){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=n;i++){
				cout<<a[i];
			}
			int m=n;
			while(x+m<=k){
				x+=m;
				cout<<"0";
			}
			while(x<k){
				cout<<"1";
				m=1;
				while(x+m<=k){
					x+=m;
					m=min(m+1,n);
					cout<<"0";
				}
			}
			cout<<"\n";
			continue;
		}
		cout<<"Impossible\n";
	}
	return 0;
}
