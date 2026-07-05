#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,a[205],b[205];
string s;
int check(int l,int r){
	for(int i=1,j=l;i<=n&&j<=r;i++,j++){
		if(a[i]<b[j]){
			return -1;
		}
		if(a[i]>b[j]){
			return 1;
		}
	}
	if(r-l+1==n){
		return 0;
	}
	if(r-l+1>n){
		return -1;
	}
	return 1;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		for(int i=1;i<=n;i++){
			a[i]=s[i-1]-'0';
		}
		if(1<=c&&c<=3){
			for(int h=n;h<=15;h++){
				for(int i=0;i<(1<<h);i++){
					for(int j=1;j<=h;j++){
						b[j]=(i>>(j-1))&1;
					}
					int sum=0,flag=0,x;
					for(int l=1;l<=h;l++){
						for(int r=l;r<=h;r++){
							x=check(l,r);
							if(x==0){
								flag=1;
							}
							if(x==1){
								sum++;
							}
						}
					}
					if(flag&&sum==k){
						for(int j=1;j<=h;j++){
							cout<<b[j]; 
						}
						cout<<"\n";
						k=0;
						break;
					}
				}
				if(!k){
					break;
				}	
			}
			if(k){
				cout<<"Impossible\n";
			}
		}
		if(4<=c&&c<=6){
			k-=n*(n+1)/2-1;
			if(k<0||n==1){
				cout<<"Impossible\n";
				continue;
			}
			cout<<s;
			for(int i=1;i<=k;i++){
				cout<<10;
			}
			cout<<"\n";
		}
		if(7<=c&&c<=9){
			k-=n*(n+1)/2-1;
			if(k<0){
				cout<<"Impossible\n";
				continue;
			}
			int flag=0;
			for(int i=0;i<=k;i++){
				int sum=(n-1+n+i)*(i+2)/2;
				if(sum<k){
					continue;
				}
				for(int j=0;j<=i;j++){
					int res=sum;
					for(int x=j+n;x<=n+i&&res>k;x++){
						res-=x;
						if(res==k){
							for(int l=1;l<=i-j-(x-j-n);l++){
								cout<<0;
							}
							cout<<s;
							for(int l=1;l<=x-j-n;l++){
								cout<<1;
							}
							for(int l=1;l<=j;l++){
								cout<<0;
							}
							cout<<"\n";
							flag=1;
							break;
						}
					}
					if(flag){
						break;
					}
				}
				if(flag){
					break;
				}
			}
			if(!flag){
				cout<<"Impossible\n";
			}
		}
		if(10<=c&&c<=12){
			int sum=0;
			for(int i=1;i<=n;i++){
				if(a[i]==0){
					sum++;
				}
			}
			k-=sum*(sum+1)/2-(sum==n?1:0)+max(n-sum-1,0);
			if(k<0||n==1){
				cout<<"Impossible\n";
				continue;
			}
			if(a[2]==0){
				cout<<s;
				for(int i=1;i<=k;i++){
					cout<<10;
				}
				cout<<"\n";
				continue;
			}
			cout<<s;
			while(k){
				cout<<0;
				k--;
				for(int i=1;i<n-1&&k;i++){
					cout<<1;
					k--;
				}
				if(k){
					cout<<1;
				}
			}
			cout<<"\n";
		}
	}
	return 0;
}