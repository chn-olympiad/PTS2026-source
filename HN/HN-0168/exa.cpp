#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3e5+5;
void rd(int &x){
	x=0;char c=getchar();
	while(c>'9'||c<'0')c=getchar();
	while(c<='9'&&c>='0')x=x*10+c-'0',c=getchar();
}
int power(int x,int y){
	int s=1;
	while(y){
		if(y&1)s=s*x%mod;
		x=x*x%mod,y>>=1;
	}
	return s;
}

signed main(){
	freopen("exa.in","r",stdin);
	freopen("exa.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	
	return 0;
}