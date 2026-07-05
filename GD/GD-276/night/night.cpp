#include<bits/stdc++.h>
using namespace std;
const int N=257;
int T,c,n,m,a[N],b[N],t[N],hd,tl;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		cout<<"No\n";
		int k=n-m;
		for(int i=0;i<(1<<k);i++){
			hd=n+1,tl=2*n;
			for(int j=1;j<=n;j++) t[j+n]=a[j];
			for(int j=0;j<k;j++){
				if(i>>j&1) t[++tl]=t[hd]^t[hd+1],hd+=2;
				else t[--hd]=t[tl]^t[tl-1],tl-=2;
			}
			for(int i=hd;i<=tl;i++) if(t[i]!=b[hd-i+1]) break;
		}
	}
	return 0;
}
