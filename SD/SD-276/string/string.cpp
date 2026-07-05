#include<bits/stdc++.h>
using namespace std;
const int N=250;
int c,T,n,K;
int a[N];
int b[N];
string s;
bool find(int m){
	for(int i=1;i+n-1<=m;i++){
		bool fl=0;
		for(int p=i;p<=i+n-1;p++){
			if(b[p]!=a[p-i+1]){
				fl=1;
				break;
			}
		}
		if(fl==0)return 1;
	}
	return 0;
}
bool check(int m){
	
	//cout<<m<<" "<<find(m)<<"\n";
	//for(int i=1;i<=m;i++)cout<<b[i];
	//cout<<"\n";
	int cnt=0;
	for(int len=1;len<=m;len++){
		for(int l=1;l+len-1<=m;l++){
			int r=l+len-1;
			int fl=0;
			for(int i=l;i<=r;i++){
				if(b[i]<a[i-l+1]){
					fl=1;
					break;
				}
				if(b[i]>a[i-l+1]){
					fl=2;
					break;
				}
			}
			//cout<<fl<<"*"<<l<<" "<<r<<"\n"; 
			if(fl==1||(fl==0&&len<n)){
				//cout<<l<<" "<<r<<"\n";
				cnt++;
			}
		}
	}
	return cnt==K;
}
void sub1(){
	cin>>n>>K;
	cin>>s;
	s=' '+s;
	for(int i=1;i<=n;i++){
		a[i]=s[i]-'0';
	}
	for(int k=n;k<=15;k++){
		for(int ma=0;ma<(1<<k);ma++){
			int p=ma;
			for(int i=k;i>=1;i--){
				b[i]=p&1;	
				p>>=1;
			} 
			if(find(k)==0)continue;
			if(check(k)){
				for(int j=1;j<=k;j++)cout<<b[j];
				cout<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	if(c<=3){
		while(T--){
			sub1(); 
		}
		
		return 0;
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
