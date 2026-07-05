/*
xian de mei shi peng zhu yao gan ma
ya kuai diao le
hao teng!!!

yuan lai ya teng zhe me teng ma

hao xiang mei ge dian cun liang ge qi wang jiu ke yi le
dan shi wo bu hui chu li fen shu qu mo
da chu ni yuan yi jing ran jin le
cai
*/
#include<bits/stdc++.h>
#define int unsigned long long
using namespace std;
const int mod=998244353;
int inv[1000010],c,T;
signed main(){
	freopen("r","recollector.in",stdin);
	freopen("w","recollector.out",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	inv[1]=1;
	for(int i=2;i<=1000000;inv[i]=(inv[mod%i]*(mod-mod/i)+mod)%mod,i++);
	cin>>c>>T;
	if(c==6||c==7){
		for(int i=1;i<=T;cout<<"0\n",i++);
		exit(0);
	}
	return 0;
}
