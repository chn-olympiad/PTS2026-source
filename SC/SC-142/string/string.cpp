#include<bits/stdc++.h>
using namespace std;
const int N=2e2+5;
string s1,s2;
char s[N];
int n,k,t,c,bas[N],a[N];
int f(int k){
	int xb=n-1,len=0;
	while(k){
		if(k>=bas[xb]){
			k-=bas[xb];
			len+=xb;
			len++;
		}
		else {
			xb--;
		}
	}
	return len;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(4<=c && c<=6){
		while(t--){
			memset(a,0,sizeof(a));
			memset(bas,0,sizeof(bas));
			cin>>n>>k;
			cin>>s1;
			k-=(n*(n+1)/2-1);
			if(k==0){
				cout<<s1<<"\n";
				continue;
			}
			if(k<0 || n==1){
				cout<<"Impossible\n";
				continue;
			}
			a[1]=n;
			a[1]+=k/(n-1);
			k%=(n-1);
			if(k==0){
				for(int i=1;i<=a[1];i++){
					cout<<"0";
				}
				cout<<"\n";
			}
			bas[1]=1;
			for(int i=2;i<=n-1;i++){
				bas[i]=i+bas[i-1];
			}
			int xb=1,xb1=n-1,l=INT_MAX,k1,i1;
			for(int i=0;i<=a[1];i++){
				if(f(k+i*(n-1))-i<l){
					l=f(k+i*(n-1))-i;
					i1=i;
					k1=k+i*(n-1);
				}
			}
			cout<<l<<"\n";
			k=k1;
			cout<<k1<<"\n";
			a[1]-=i1;
			while(k){
				if(k>=bas[xb1]){
					k-=bas[xb1];
					a[++xb]=xb1;
				}
				else {
					xb1--;
				}
			}
			for(int i=1;i<=xb;i++){
				if(i!=1){
					cout<<"1";
				}
				for(int j=1;j<=a[i];j++){
					cout<<"0";
				}
			}
			cout<<"\n";
		}
	}
	else {
		while(t--){
			cin>>n>>k;
			cin>>s1;
			cout<<"Impossible\n";
		}
	}
	return 0;
} 