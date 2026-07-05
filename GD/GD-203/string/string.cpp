#include<bits/stdc++.h>
//#include<ext/pb_ds/priority_queue.hpp>;
//join erase modify point_iterator
int c;
const int N=205,K=3005;
using namespace std;
int dp[K],pre[K];
string zeros[K],ones[K];//hot
void mian(){
	int n,k;string s;cin>>n>>k>>s;
	if(c>=4&&c<=6){
		int x=n*(n+1)/2;
		if(k<x-1)cout<<"Impossible\n";
		else{
			k-=x-1;
			dp[0]=0;dp[1]=2;pre[1]=1;
			for(int i=2;i<K;i++){
				dp[i]=2147483647;
				for(int ad=1;ad*(ad+1)/2<=i&&ad<n-1;ad++){
					if(dp[i-ad*(ad+1)/2]+ad+1<dp[i]){
						dp[i]=dp[i-ad*(ad+1)/2]+ad+1;
						pre[i]=ad;
					}
				}
			}
			int ans=2147483647,m=0,st=0,kk=k;
			while(k>=0){
				if(dp[k]+m<ans)ans=dp[k]+m,st=m;
				//cout<<k<<" "<<m<<endl;
				k-=n-1,m++;
			}
			cout<<zeros[n+st];
			kk-=st*(n-1);//cout<<kk<<endl;
			while(pre[kk]){
				cout<<'1'<<zeros[pre[kk]]; 
				kk-=pre[kk]*(pre[kk]+1)/2;
			}
			cout<<"\n";
		}
		return;
	}else{//if(c>=7&&c<=9)
		int x=n*(n+1)/2;
		if(k<x-1)cout<<"Impossible\n";
		else if(n>1){
//			k-=x-1;
//			int m=0;
//			while(k>0&&k%n){
//				k-=n-1,m++;
//			}
//			if(k<0)cout<<"Impossible\n";
//			else{
//				cout<<ones[n+m];
//				cout<<zeros[k/n];
//				cout<<"\n";
//			}
			int a=0,b=0,s=0,ma=0,mb=0,ms=0,mn=2147483647;
			for(a=0;a<=k/n;a++){
				int base=(n+a)*(n+a+1)/2-1;//at least
				if(base>k)break;
				if((k-base)%(n-1)==0){
					b=(k-base)/(n-1),s=0;
					if(mn>a+b+s+n){
						mn=a+b+s+n;
						ma=a;mb=b;ms=s;
					}
				}
				for(s=1;s<=k/n;s++){
					base+=n+a+s-1;if(base>k)break;
					if((k-base)%(n-1)==0){
						b=(k-base)/(n-1);
						if(mn>a+b+s+n){
							mn=a+b+s+n;
							ma=a;mb=b;ms=s;
						}
					}
				}
			}//cout<<mn<<" "<<ma<<" "<<endl;
			if(mn==2147483647)cout<<"Impossible\n";
			else{
				cout<<zeros[ma]<<ones[n+mb]<<zeros[ms]<<"\n";
			}
		}else{
			int a=0,s=0,ma=0,ms=0,mn=2147483647;
			for(a=0;a<=k/n;a++){
				int base=(n+a)*(n+a+1)/2-1;//at least
				if(base>k)break;
				if((k-base)==0){
					s=0;
					if(mn>a+s+n){
						mn=a+s+n;
						ma=a;ms=s;
					}
				}
				for(s=1;s<=k/n;s++){
					base+=n+a+s-1;
					if(k-base==0){
						if(mn>a+s+n){
							mn=a+s+n;
							ma=a;ms=s;
						}
					}
				}
			}
			if(mn==2147483647)cout<<"Impossible\n";
			else{
				cout<<zeros[ma]<<ones[n]<<zeros[ms]<<"\n";
			}
		}
		return;
	}
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;cin>>c>>t;
	for(int i=1;i<K;i++)zeros[i]=zeros[i-1]+'0';
	for(int i=1;i<K;i++)ones[i]=ones[i-1]+'1';
//	if(c>=4&&c<=6){
//		dp[0]=0;dp[1]=2;pre[1]=1;
//		for(int i=2;i<K;i++){
//			dp[i]=2147483647;
//			for(int ad=1;ad*(ad+1)/2<=i;ad++){
//				if(dp[i-ad*(ad+1)/2]+ad+1<dp[i]){
//					dp[i]=dp[i-ad*(ad+1)/2]+ad+1;
//					pre[i]=ad;
//				}
//			}
//		}
//	}
	while(t--)mian();
	return 0;
}
