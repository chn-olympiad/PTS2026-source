#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef double db;
const int N=210;
int C,T;
int n,k;
string s;
int a[N];
int b[N];
int opx;
int opy;ll opa;
int opz;
void solve(){
	cin>>n>>k;
	cin>>s;
	for(int i=1;i<=n;i++){
		b[i]=s[i-1]-'0';
	}
	if(C<=3){
		for(int lenx=n;lenx<=15;lenx++){
			for(int i=0;i<(1<<lenx);i++){
				opy=1;
				opz=0;
				for(int j=1;j<=lenx;j++){
					if((1<<(j-1))&i){
						a[j]=1;
					}
					else{
						a[j]=0;
					}
				}
				for(int j=1;j<=lenx-n+1;j++){
					opx=0;
					for(int l=j;l<=j+n-1;l++){
						if(a[l]!=b[l-j+1]){
							opx=1;
							break;
						}
					}
					if(opx==0){
						opy=0;
						break;
					}
				}
				if(opy==1){
					continue;
				}
				for(int l=1;l<=lenx;l++){
					opx=0;
					for(int j=l;j<=min(lenx,l+n-1);j++){
						if(a[j]<b[j-l+1]){
							opx=1;
							opa=j;
							break;
						}
						else if(a[j]>b[j-l+1]){
							opx=-1;
							break;
						}
						else{
							if(j!=l+n-1){
								opz++;
							}
						}
					}
					if(opx==1){
						opz+=lenx-opa+1;
					}
				}
				if(opz==k){
					for(int j=1;j<=lenx;j++){
						cout<<a[j];
					}
					cout<<endl;
					return ;
				}
			}
		}
		cout<<"Impossible"<<endl;
	}
	else{
		cout<<"Impossible"<<endl;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--){
		solve();
	}
	return 0;
}
