#include<bits/stdc++.h>
using namespace std;
int c,t;
long long c3[17]={1,3,9,27,81,243,729,2187,6561,19683,59049,177147,531441,1594323,4782969,14348907};
string s1;
int cmp(int l,int r,int t1,int t2,int n){
	int m=r-l+1;
	long long tmp=(t2%c3[r+1]/c3[l]);
	if(n<=m) t1*=c3[m-n];
	else tmp*=c3[n-m];
	if(t1>tmp) return 1;
	if(t1==tmp) return 0;
	return -1; 
}
void solve1(){
	int n,k;string s;long long t1=0,t2=0;
	cin>>n>>k>>s;
	int t=n;
	for(int i=0;i<n;i++) 
		t1*=3,t1+=(s[i]-'0'+1);
	while(t<=15){
		for(int tp=0;tp<(1<<t);tp++){
			t2=0;
			for(int i=0;i<t;i++) 
				s1[i]=int(tp>>i&1)+'0';
			for(int i=0;i<t;i++) 
				t2*=3,t2+=(s1[i]-'0'+1);
			int cnt=0,fl=0;
			for(int l=0;l<t;l++) for(int r=l;r<t;r++){
				if(cmp(l,r,t1,t2,n)==1) cnt++;
				if(cmp(l,r,t1,t2,n)==0) fl=1;
			}
			if(fl&&cnt==k){
				for(int i=0;i<t;i++) cout<<s1[i];
				cout<<"\n";
				return;
			}
		}
		t++;
	}
	cout<<"Impossible\n";
}
void solve2(){
	
}
void solve3(){
	int n,k;string s;
	cin>>n>>k>>s;
	if(k<n*(n+1)/2-1){
		cout<<"Impossible\n";
		return;
	}
	int p=n,flag=0,x,q;
	while(!flag){
		if(k>p*(p+1)/2){
			p++;
			continue;
		}
		int d=p*(p+1)/2-k;d*=2;
		for(int i=1;i<=d;i++)
			if(d%i==0){
				x=i-1;
				if((d/i-x-2)%2==0){
					q=(d/i-x-2)/2;
					if(x+q<=p-n){
						flag=1;
						break;
					}
				}
				
			}
	}
	for(int i=1;i<=(p-n-x-q);i++) cout<<0;
	for(int i=1;i<=n+x;i++) cout<<1;
	for(int i=1;i<=q;i++) cout<<0;
	cout<<"\n";
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	if(c<=3) 
		while(t--) 
			solve1();
	else if(c<=6) while(t--) solve2();
	else if(c<=9) while(t--) solve3();
	return 0;
}