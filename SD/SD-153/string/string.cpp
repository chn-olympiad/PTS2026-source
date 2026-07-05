#include<bits/stdc++.h>
using namespace std;
char st[100010];
int a[210],b[210];
int n,k;
bool check(int sz){
	int cnt=0,f=0;
	for(int i=1;i<=sz;i++){
		int t=0;
		for(int j=i;j<=sz;j++){
			if(!t&&j-i+1<=n){
				if(b[j]>a[j-i+1])t=-1;
				else if(b[j]<a[j-i+1])t=1;
			}
			if(j-i+1==n&&!t)f=1;
			if(t==1||t==0&&j-i+1<n)cnt++;
		}
	}
	return (cnt==k)&&f;
}
bool dp[2010][2010],dp1[110][2010][60][2];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>(st+1);
		for(int i=1;i<=n;i++)a[i]=st[i]-'0';
		if(c<=3){
			int f=0;
			for(int i=n;i<=15;i++){
				int ff=0;
				for(int j=0;j<(1<<i);j++){
					for(int k=1;k<=i;k++){
						b[k]=(j>>k-1)&1;
					}
					if(check(i)){
						for(int j=1;j<=i;j++)cout<<b[j];
						cout<<endl;
						f=1;
						break;
					}
				}
				if(f)break;
			}
			if(!f)cout<<"Impossible"<<endl;
			continue;
		}
		else if(c<=6){
			int lim=100,f=0,u=k-n*(n+1)/2+1;
			if(u>=0&&n>1){
				dp[0][0]=1;
				if(u%(n-1)==0){
					for(int i=1;i<=n+u/(n-1);i++)cout<<0;
					cout<<endl;
					f=1;
				}
				else{
					for(int i=1;i<=lim;i++){
						for(int j=0;j<=u;j++)dp[i][j]=0;
						for(int l=1;l<i&&l<n;l++){
							for(int t=0;t+l*(l+1)/2<=u;t++){
								dp[i][t+(l+1)*l/2]|=dp[i-1-l][t];
							}
						}
						for(int j=u;j>=0;j--){
							if(u%(n-1)==j%(n-1)&&dp[i][j]){
								for(int t=1;t<=n+(u-j)/(n-1);t++)cout<<0;
								int tmp=i,r=j;
								while(tmp){
									cout<<1;
									for(int x=1;x<n&&x<tmp&&x*(x+1)/2<=r;x++){
										if(dp[tmp-x-1][r-x*(x+1)/2]){
											for(int y=1;y<=x;y++)cout<<0;
											tmp-=x+1,r-=x*(x+1)/2;
											break;
										}
									}
								}
								f=1;
								cout<<endl;
								break;
							}
						}
						if(f)break;
					}
				}
			}
			if(!f)cout<<"Impossible"<<endl;
		}else if(c<=9){
			dp1[0][0][0][0]=1;
			int f=0;
			for(int i=1;i<=100;i++){
				for(int j=0;j<=k;j++){
					for(int l=0;l<=n;l++){
						dp1[i][j][l][0]=dp1[i][j][l][1]=0;
						if(l&&l<n){
							if(j>=i)dp1[i][j][l][0]|=dp1[i-1][j-i][l-1][0],dp1[i][j][l][1]|=dp1[i-1][j-i][l-1][1];
						}
						if(l==0){
							if(j<i)continue;
							for(int t=0;t<=n;t++){
								dp1[i][j][l][0]|=dp1[i-1][j-i][t][0];
								dp1[i][j][l][1]|=dp1[i-1][j-i][t][1];
							}
						}
						if(l==n){
							if(j<l-1)continue;
							dp1[i][j][l][1]|=dp1[i-1][j-l+1][l][0]|dp1[i-1][j-l+1][l-1][0]|dp1[i-1][j-l+1][l][1]|dp1[i-1][j-l+1][l-1][1];
						}
						if(j==k&&dp1[i][j][l][1]){
							int x=i,y=j,z=l,u=1,c=0;
							while(x){
								if(z==0){
									for(int t=0;t<=n;t++){
										if(dp1[x-1][y-x][t][u]){
											cout<<0;
											y-=x,z=t,x--;
											break;
										}
									}
								}else{
									cout<<1;
									if(z==n){
										if(dp1[x-1][y-z+1][z-1][1])x--,y-=z-1,z--;
										else if(dp1[x-1][y-z+1][z][1])x--,y-=z-1;
										else if(dp1[x-1][y-z+1][z-1][0]){
											x--,y-=z-1,z--,u=0;
										}
										else if(dp1[x-1][y-z+1][z][0]){
											x--,y-=z-1,u=0;
										}
									}else if(dp1[x-1][y-x][z-1][u])y-=x,x--,z--;
								}
							}
							cout<<endl;
							f=1;
							break;
						}
					}
					if(f)break;
				}
				if(f)break;
			}
			if(!f)cout<<"Impossible"<<endl;
		}
	}
	return 0;
}

