#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,k,cnt,maxn;
int sum[20010],pr[2010];
char ch[2010];
void print(int num){
	for(int i=1;i<=num;i++)printf("0");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++)cin>>ch[i];
		sum[1]=1;
		for(int i=1;sum[i]<=k;i++){
			sum[i+1]=sum[i]+min(i+1,n-1);
			cout<<sum[i]<<endl;
			maxn=i;
		}
		cnt=0;
		for(int i=maxn;i>=1;i--){
			if(sum[i]<k){
				pr[++cnt]=sum[i];
				k-=sum[i];
			}
			if(sum[i]==k){
				pr[++cnt]=k;
				n=0;
				break;
			}
		}
		if(n!=0){
			cout<<"Impossible"<<endl;
		}
		else{
			print(pr[1]);
			for(int i=2;i<=cnt;i++){
				cout<<1;
				print(pr[i]);
			}
			cout<<endl;
		}
	}
	return 0;
} 
