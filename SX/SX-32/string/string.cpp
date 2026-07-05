#include<bits/stdc++.h>
using namespace std;
char a[205];
int dp[2005],f[2005],kl[2005];
int b[105];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if(c>=4&&c<=6){
		for(int i=1;i<=100;i++){
			b[i]=b[i-1]+i;
		}
		for(int i=1;i<=t;i++){
			int n,k,m;
			cin>>n>>k;
			for(int j=1;j<=n;j++){
				cin>>a[j];
			}
			if(n==1){
				cout<<"Impossible"<<endl;
			}
			else{
				int sum=(n*(n+1)/2)-1;
				if(k<sum){
					cout<<"Impossible"<<endl;
				}
				else if(k==sum){
					for(int j=1;j<=n;j++){
						cout<<"0";
					}
					cout<<endl;
				}
				else{
					k-=sum;
					if(k%(n-1)!=0){
						for(int j=1;j<=k;j++)dp[j]=INT_MAX;
						for(int j=1;j<=k/(n-1);j++)dp[j*(n-1)]=j;
						for(int j=1;j<=k;j++){
							for(int p=1;p<=(n-1);p++){
								if(b[p]>j)break;
								if(dp[j]>(dp[j-b[p]]+p+1)){
									dp[j]=dp[j-b[p]]+p+1;
									f[j]=j-b[p];
								}
							}
						}
						m=dp[k];
						int ui=k,qw=0;
						while(ui%(n-1)!=0){
							qw++;
							kl[qw]=dp[ui]-dp[f[ui]]-1;
							m-=kl[qw];
							m--;
							ui=f[ui];
						}
						for(int j=1;j<=n+m;j++){
							cout<<"0";
						}
						for(int j=1;j<=qw;j++){
							cout<<"1";
							for(int p=1;p<=kl[j];p++){
								cout<<"0";
							}
						}
						cout<<endl;
					}
					else{
						m=k/(n-1);
						for(int j=1;j<=n+m;j++){
							cout<<"0";
						}
						cout<<endl;
					}
				}
			}
		}
	}
	else{
		for(int i=1;i<=100;i++){
			b[i]=b[i-1]+i;
		}
		for(int i=1;i<=t;i++){
			int n,k,m;
			cin>>n>>k;
			for(int j=1;j<=n;j++){
				cin>>a[j];
			}
			if(n==0){
				cout<<"Impossible"<<endl;
			}
			else{
				int sum=(n*(n+1)/2)-1;
				if(k<sum){
					cout<<"Impossible"<<endl;
				}
				else if(k==sum){
					for(int j=1;j<=n;j++){
						cout<<"0";
					}
					cout<<endl;
				}
				else{
					k-=sum;
					int ui,ui1=-1;
					for(int j=1;j<=100;j++){
						if(ui1!=-1)break;
						if(b[j]+j*n==k){
							ui=j;
							break;
						}
						else if(b[j]+j*n>k){
							for(int p=1;p<=100;p++){
								for(int q=1;q<j;q++){
									if(b[p-1]+b[q]+(p-1)*n+q*n==k){
										ui=p;
										ui1=q;
										break;
									}
								}
							}
						}
					}
					if(ui1==-1){
						for(int j=1;j<=ui;j++){
							cout<<"0";
						}
						for(int j=1;j<=n;j++){
							cout<<"1";
						}
						cout<<endl;
					}
					else{
						for(int j=1;j<=ui1;j++){
							cout<<"0";
						}
						for(int j=1;j<=n;j++){
							cout<<"1";
						}
						for(int j=1;j<=ui;j++){
							cout<<"0";
						}
						cout<<endl;
					}
				}
			}
		}
	}
	return 0;
}