#include<bits/stdc++.h>
using namespace std;
#define ull unsigned long long
const int N=2010,bas=131;
int c,T,n,k;
char s[N],t[N];
ull pw[N],h[N],hs;
ull get(int l,int r){return h[r]-h[l-1]*pw[r-l+1];}
bool chk(int l,int r){
	//~ cout<<"try"<<l<<' '<<r<<endl;
	//~ for(int i=l;i<=r;i++) cout<<t[i];
	//~ cout<<' '<<(s+1);
	//~ cout<<"!"<<endl ;
	for(int pos=1;l+pos-1<=r;pos++){
		//~ cout<<pos<<' '<<l+pos-1<<' '<<s[pos]<<' '<<t[l+pos-1]<<'\n';
		if(s[pos]==t[l+pos-1]) continue;
		else if(t[l+pos-1]<s[pos]) return true;
		else return false;
	}
	return (r-l+1)<n;
}
void solve1(){
	hs=0;for(int i=1;i<=n;i++) hs=hs*bas+s[i];
	for(int m=n;m<=15;m++){
		for(int msk=0;msk<(1<<m);msk++){
			for(int i=1;i<=m;i++) t[i]='0'+((msk>>(i-1))&1);
			h[0]=0;pw[0]=1;for(int i=1;i<=m;i++) pw[i]=pw[i-1]*bas,h[i]=h[i-1]*bas+t[i];
			//~ for(int i=1;i<=m;i++) cout<<t[i];puts("is T");
			bool flg=false;
			for(int i=1;i+n-1<=m;i++){
				if(get(i,i+n-1)==hs) flg=true;
			}if(flg==false) continue;
			int cnt=0;
			for(int i=1;i<=m;i++){
				for(int j=i;j<=m;j++){
					if(chk(i,j)) cnt++;
				}
			}
			//~ cout<<cnt;puts("is Cnt");
			if(cnt==k){
				//~ cout<<m<<' ';
				for(int i=1;i<=m;i++) cout<<t[i];
				cout<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible"<<'\n';
}
void solve2(){
	for(int i=1;i<=n;i++) k-=min(n-1,i);
	if(k<0) {cout<<"Impossible\n";return;}
	cout<<(s+1);
	int l=1,i=n+1;
	while(k){
		//~ cout<<' '<<k<<' ';
		if(k>=min(n-1,i-l+1)) cout<<0,k-=min(n-1,i-l+1);
		else cout<<1,l=i+1;
		i++;
	}cout<<'\n';
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>(s+1);
		if(1<=c&&c<=3){solve1();continue;}
		if(4<=c&&c<=6){solve2();continue;}
	}
}
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
 */
