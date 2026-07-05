#include<bits/stdc++.h>
using namespace std;
using PII=pair<int,int>;
const int N=205,K=3005;
int Tid,T,n,k,ans[N];
char s[N];
namespace sol1{
int check(int len){
	int cnt=0;
	for(int l=1;l<=len;l++){
		int r=l,flag=0;
		while(r<=len){
			if(r-l+1<=n){
				int nw=s[r-l+1]-'0';
				if(nw<ans[r])	flag=-1;
				else if(nw>ans[r])	flag=1;
			}
			if(flag==-1)	break;
			if(flag==1){cnt+=len-r+1;break;}
			if(r-l+1==n)	break;
			cnt++,r++;
		}
	}
	return cnt;
}
void main(){
	for(int len=n;len<=15;len++)for(int l=0,r=len-n;r>=0;l++,r--){
		for(int ss=0;ss<(1<<l);ss++)for(int t=0;t<(1<<r);t++){
			for(int i=1;i<=l;i++)ans[i]=(ss>>i-1&1);
			for(int i=len-r+1;i<=len;i++)ans[i]=(t>>len-i&1);
			for(int i=l+1;i<=len-r;i++)ans[i]=s[i-l]-'0';
			if(check(len)==k){
				for(int i=1;i<=len;i++)cout<<ans[i];cout<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
}
namespace sol2{
int f[K][K];PII fr[K][K];
void main(){
	int nwk=-1;for(int i=1;i<=n;i++)nwk+=n-i+1;
	if(nwk>k){cout<<"Impossible\n";return;}
	memset(f,0x3f,sizeof(f)),f[nwk][n]=1;
	for(int i=nwk;i<=k;i++)for(int j=3000;~j;j--){
		if(f[i][0]>f[i][j]+1)	f[i][0]=f[i][j]+1,fr[i][0]={i,j};
		int ad=min(n-1,j+1);
		if(i+ad<=k&&f[i+ad][j+1]>f[i][j]+1)
			f[i+ad][j+1]=f[i][j]+1,fr[i+ad][j+1]={i,j};
	}
	int pos=0;
	for(int i=1;i<=3000;i++)if(f[k][i]<f[k][pos])pos=i;
	if(f[k][pos]==f[0][0]){cout<<"Impossible\n";return;}
	int x=k,y=pos;
	while(x!=nwk||y!=n){
		PII res=fr[x][y];
		if(res.first<x)	cout<<0;
		else	cout<<1;
		x=res.first,y=res.second;
	}
	while(n--)cout<<0;
	cout<<'\n';
}
}
namespace sol3{
void main(){

}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>Tid>>T;
	while(T--){
		cin>>n>>k>>s+1;
		if(Tid<=3)	sol1::main();
		else if(Tid<=6){
			if(n==1)	cout<<"Impossible\n";
			else if(k<=6)	sol1::main();
			else	sol2::main();
		}else if(Tid<=9){

		}else	sol1::main();
	}
	return 0;
}
