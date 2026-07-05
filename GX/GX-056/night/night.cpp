#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N = 1005,M = 1e5 + 10;
ll n,m;
ll a[N],b[N],stars[N],ans[N];
ll t,c;
ll l,r;
bool issdone = 0;
ll yhh(ll aa,ll bb){
	ll aa01[M],bb01[M];
	int suma = 0;
	for(int i=1;i<M;i++){
		aa01[i] = 0;
		bb01[i] = 0;
	}
	while(aa > 0){
		aa01[suma] = aa%2;
		aa /= 2;
		suma++;
	}
	int sumb = 0;
	while(bb > 0){
		bb01[sumb] = bb%2;
		bb /= 2;
		sumb++;
	}
	ll ans01[M];
	for(int i=0;i<max(suma,sumb);i++){
		if(i > suma)ans01[i] = bb01[i];
		else if(i > sumb)ans01[i] = aa01[i];
		else if(aa01[i] == bb01[i])ans01[i] = 0;
		else ans01[i] = 1;
	}
	bool hhash[M];
	for(int i=0;i<max(suma,sumb);i++){
		if(ans01[i] == 1)hhash[i] = 1;
		else hhash[i] = 0;
	}
	ans01[0] = 1;
	for(int i=1;i<max(suma,sumb);i++){
		ans01[i] = ans01[i-1] * 2;
	}
	ll cnt = 0;
	for(int i=0;i<max(suma,sumb);i++){
		if(hhash[i] == 1)cnt += ans01[i];
	}
	return cnt;
}
bool check(){
	for(int i=l;i<=r;i++){
		if(stars[i] != b[i-l+1])return false;
	}
	return true;
}
void MagicTime(int AorB,int step){
	if(step > n-m+1 || l <= 0 || r >= 1005)return;
	if(issdone == 1)return;
	if(step == n-m+1){
		if(check()){
			cout<<"Yes"<<'\n';
			for(int i=1;i<step;i++){
				cout<<ans[i]<<" ";
			}
			cout<<'\n';
			issdone = 1;
			return;
		}
	}
	if(AorB == 1){
		ll ua = stars[l],ub = stars[l+1];
		l += 2;
		ll sum = yhh(ua,ub);
		r += 1;
		stars[r] = sum;
		ans[step] = 1;
		MagicTime(1,step+1);
		ans[step] = 2;
		MagicTime(2,step+1);
		stars[l-1] = ub;
		stars[l-2] = ua;
		r -= 1;
	}
	else{
		ll ua = stars[r],ub = stars[r-1];
		r -= 2;
		ll sum = yhh(ua,ub);
		l -= 1;
		stars[l] = sum;
		ans[step] = 1;
		MagicTime(1,step+1);
		ans[step] = 2;
		MagicTime(2,step+1);
		stars[r+1] = ub;
		stars[r+2] = ua;
		l += 1;
	}
	return;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	cin>>c>>t;
	while(t--){
		issdone = 0;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		l = 500;
		r = 500+n-1;
		for(int i=l;i<=r;i++)stars[i] = a[i-l+1];
		bool issame = 1;
		for(int i=1;i<=m;i++){
			cin>>b[i];
			if(b[i] != a[i])issame = 0;
		}
		if(issame == 1 && n == m){
			cout<<"Yes"<<'\n'<<'\n';
			continue;
		}
		MagicTime(1,1);
		MagicTime(2,1);
		if(issdone == 0){
			cout<<"No"<<'\n';
			continue;
		}
	}

	return 0;
}
