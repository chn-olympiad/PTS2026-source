#include<bits/stdc++.h>
using namespace std;
#define int long long
long long c,T,n,k,zt,l;
string s,t;
bool check(){
	bool bh=false;
	for(int i=0;i<l;i++){
		for(int j=0;j<n;j++){
			if(t[i]!=s[j]) break;
			if(j==n-1&&t[i]==s[j]){
				bh=true;
				break;
			}
		}
		if(bh) break;
	}
//	cout<<t<<":?"<<bh<<endl;
	if(!bh) return false;
	int cnt=0;
	for(int i=1;i<=l;i++){
		for(int j=0;j<l-i+1;j++){
			for(int k=j;k<=j+min(i,n)-1;k++){
				if(t[k]<s[k-j]){
					cnt++;
					break;
				}else if(t[k]>s[k-j]){
					break; 
				}else{
					if(k-j==min(i,n)-1&&t[k]==s[k-j]){
						if(i<n) cnt++;
						break;
					}
					continue;
				}
			}
		}
	}
//	cout<<t<<":"<<cnt<<endl;
	return cnt==k;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(c==1||c==2||c==3){
			bool flag=false;
			for(l=n;l<=15;l++){
				for(zt=0;zt<(1<<(l));zt++){
					long long nw=zt;
					t="";
					for(int i=1;i<=l;i++){
						t+=(nw%2)+'0';
						nw>>=1;
					}
					if(check()){
						cout<<t<<endl;
						flag=true;
						break;
					}
				}
				if(flag) break;
			}
			
		} 
		if(c==4||c==5||c==6){
			if(n*(n+1)/2-1>k){
				cout<<"Impossible"<<endl;
				continue;
			}
			long long sj=n*(n-1)/2,yj=n*(n+1)/2-1;
			long long zh[217]={};//,dp[40017]={},ys[40017]={};
			for(int i=1;i<=n;i++){
				zh[i]=i*(i+1)/2;
//				ys[i*(i+1)/2]=i;
//				for(int j=1;j<=sj)
			}
			k-=yj;
			long long hbl=(k-sj)/(n-1),zhl=0,zh1=0,zh2=0;
			if((k-sj)%(n-1)!=0){
				hbl++;
			}
			k-=hbl*(n-1);
//			cout<<zh[0]<<endl;
//			cout<<"k:"<<k<<endl;
			bool fend=false;
			for(int i=0;zh[i]<=k;i++){
				for(int j=0;zh[j]<=k-zh[i];j++){
//					cout<<(k-zh[i]-zh[j])<<"%"<<(n-1)<<"="<<(k-zh[i]-zh[j])%(n-1)<<endl;
					if((k-zh[i]-zh[j])%(n-1)==0){
						zhl=(k-zh[i]-zh[j])/(n-1);
						zh1=j;
						zh2=i;
						fend=true;
						break;
					}
				}
				if(fend) break;
			}
//			cout<<"zhl:"<<zhl<<endl;
//			cout<<"zh1:"<<zh1<<endl;
//			cout<<"zh2:"<<zh2<<endl;
			cout<<s;
			for(int i=1;i<=hbl;i++){
				cout<<0;
			}
			for(int i=1;i<=zhl;i++){
				cout<<0;
			}
			if(zh1!=0){
				cout<<1;
				for(int i=1;i<=zh1;i++){
					cout<<0; 
				}
			}
			if(zh2!=0){
				cout<<1;
				for(int i=1;i<=zh2;i++){
					cout<<0; 
				}
			}
			cout<<endl;
			continue;
		}
		
		
		
		
		if(c==7||c==8||c==9){
			if(n*(n+1)/2-1>k){
				cout<<"Impossible"<<endl;
				continue;
			}
			long long sj=n*(n-1)/2,yj=n*(n+1)/2-1;
			long long zh[217]={};//,dp[40017]={},ys[40017]={};
			for(int i=1;i<=n;i++){
				zh[i]=i*(i+1)/2;
//				ys[i*(i+1)/2]=i;
//				for(int j=1;j<=sj)
			}
			k-=yj;
			long long hbl=(k-sj)/(n-1),zhl=0,zh1=0,zh2=0;
			if((k-sj)%(n-1)!=0){
				hbl++;
			}
			k-=hbl*(n-1);
//			cout<<zh[0]<<endl;
//			cout<<"k:"<<k<<endl;
			bool fend=false;
			for(int i=0;zh[i]<=k;i++){
				for(int j=0;zh[j]<=k-zh[i];j++){
//					cout<<(k-zh[i]-zh[j])<<"%"<<(n-1)<<"="<<(k-zh[i]-zh[j])%(n-1)<<endl;
					if((k-zh[i]-zh[j])%(n-1)==0){
						zhl=(k-zh[i]-zh[j])/(n-1);
						zh1=j;
						zh2=i;
						fend=true;
						break;
					}
				}
				if(fend) break;
			}
//			cout<<"zhl:"<<zhl<<endl;
//			cout<<"zh1:"<<zh1<<endl;
//			cout<<"zh2:"<<zh2<<endl;
			cout<<s;
			for(int i=1;i<=hbl;i++){
				cout<<0;
			}
			for(int i=1;i<=zhl;i++){
				cout<<0;
			}
			if(zh1!=0){
				cout<<1;
				for(int i=1;i<=zh1;i++){
					cout<<0; 
				}
			}
			if(zh2!=0){
				cout<<1;
				for(int i=1;i<=zh2;i++){
					cout<<0; 
				}
			}
			cout<<endl;
			continue;
		}
		
		
		
		
		
	}
	return 0;
}