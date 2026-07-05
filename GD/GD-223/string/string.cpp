#include<bits/stdc++.h>
using namespace std;
const int N=5005;
int c,tt,kl[N];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>tt;
	if(4<=c&&c<=6){
		for(int t=1;t<=tt;t++){
			string s,s1;
			
			int sl=0,n,k;
			cin>>n>>k;
			for(int i=1;i<=n;i++)kl[i]=(i+1)*i/2;
			cin>>s;
			if(((n+1)*n/2)-1>k){
				cout<<"Impossible"<<endl;
			}
			else{
				k-=((n+1)*n/2)-1;
				for(int i=1;i<=n;i++)cout<<"0";
				for(;k>=n-1;k-=n-1){
					cout<<"0";
				}
				for(int i=1;i<=n;i++){
					if(kl[i]<=k&&kl[i+1]>k){
						cout<<"1";
						for(int j=1;j<=i;j++)cout<<"0";
						i=1;
					}
					if(k==0){
						break;
					}
				}
			}	
		}
	}
	return 0;
}
