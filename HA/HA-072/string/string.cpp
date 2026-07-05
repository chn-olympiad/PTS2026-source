#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int inf=0x3f3f3f3f;

int read(){
	int x=0,f=1,ch=getchar();
	while(ch<48||ch>57){
		if(ch==45){
			f=-1;
		}
		ch=getchar();
	}
	while(ch>=48&&ch<=57){
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return x*f;
}

int C,T,n,k;

string s,t;

void solve1(){
	t="               ";
	for(int len=n;len<=15;len++){
		for(int x=0;x<(1<<len);x++){
			for(int i=0;i<len;i++){
				t[i]=(x>>i&1)+48;
			}
			int cnt=0;
			for(int l=0;l<len;l++){
				for(int r=l;r<len;r++){
					cnt+=(t.substr(l,r-l+1)<s);
				}
			}
			if(t.find(s)!=string::npos&&cnt==k){
				for(int i=0;i<len;i++){
					cout<<t[i];
				}
				cout<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
	return;
}

int f(int x){
	for(int i=n-1;i>=1;i--){
		if(i*(i+1)/2<=x){
			return 1+i+(f(x-i*(i+1)/2));
		}
	}
	return 0;
}

void fout(int x){
	if(x==0){
		return;
	}
	for(int i=n-1;i>=1;i--){
		if(i*(i+1)/2<=x){
			cout<<'1';
			for(int j=1;j<=i;j++){
				cout<<'0';
			}
			fout(x-i*(i+1)/2);
			return;
		}
	}
	return;	
}

void solve2(){
	if(n==1||n*(n-1)/2>k){
		cout<<"Impossible\n";
		return;
	}
	int x=(k+(n-1)*(n-2)/2)/(n-1),y,z=inf;
	for(int i=max(1,x-50);i<=x;i++){
		if(k-(n-1)*i+(n-1)*(n-2)/2>=n*(n-1)/2){
			continue;
		}
		if(i+f(k-(n-1)*i+(n-1)*(n-2)/2)<z){
			z=i+f(k-(n-1)*i+(n-1)*(n-2)/2);
			y=i;
		}
	}
	for(int i=1;i<=y;i++){
		cout<<'0';
	}
	fout(k-(n-1)*y+(n-1)*(n-2)/2);
	cout<<'\n';
	return;
}

bool check(int x,int tar){
	for(int i=1;i<=x-n+1;i++){
		for(int j=1;i+n-1+j<=x;j++){
			int tmp=(x-i-n+2)*(x-i-n+3)/2-(x-i-n+2-j)*(x-i-n+3-j)/2;
			if(tar>=tmp&&check(x-i-n-j+1,tar-tmp)){
				return true;
			}
		}		
	}
	return false;
}

void solve3(){
	for(int len=n;len<=200;len++){
		if(check(len,len*(len+1)/2-k)){
			cerr<<len<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
	return;
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(C>=1&&C<=3){
			solve1();
		}else if(C>=4&&C<=6){
			solve2();
		}else if(C>=7&&C<=9){
			solve3();
		}
	}
	return 0;
}
