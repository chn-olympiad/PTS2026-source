#include<bits/stdc++.h>
#define int long long

using namespace std;
const int N=202;
int c,t;
int n,k;
string s;
int a[N],b[N];
int len;
int pd;

int check_1(int x){
	for(int i=1;i<=x-len+1;i++){
		int op=1;
		for(int j=1;j<=len;j++){
			if(b[j+i-1]!=a[j]){
				op=0;
				break;
			}	
		}
		if(op)	return 1;
	}
	return 0;
}

void check_2(int x){
	int js=0;
	for(int l=1;l<=x;l++){
		for(int r=l;r<=x;r++){
			if(js>k)	return;
			int hdr=0;
			for(int i=l,j=0;i<=r&&j<=len;i++){
				j++;
				if(b[i]<a[j]){
					hdr=1;
					js++; break;
				}
				if(b[i]>a[j]){
					hdr=1;
					break;
				}		
			}
			if((r-l+1)<len&&(!hdr))	js++;
		}
	}
	if(js==k){
		pd=1;
		for(int i=1;i<=x;i++)	cout<<b[i];
		cout<<endl;
	}
	return;
}

void build(int x){
	if(pd)	return;
	if(x>15)	return;
	if(x>=len){
		if(check_1(x)){
			check_2(x);
		}
	}
	if(pd)	return;
	x++;
	b[x]=0;
	build(x);
	b[x]=1;
	build(x);
	return;
}

void solve(){
	cin>>n>>k;
	cin>>s;
	for(int i=0;i<(int)s.size();i++){
		a[i+1]=s[i]-'0';
	}
	len=s.size();
	pd=0;
	build(0);
	if(!pd)	cout<<"Impossible"<<endl;
	return;
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)	solve();
	return 0;
}

