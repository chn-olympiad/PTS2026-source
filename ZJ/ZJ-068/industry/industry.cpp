#include <bits/stdc++.h>
using namespace std;
int cnt[100010],p;
int calc(int s,int t,int r){
	if(s == p){
		if(r == 1){
			if(t == p)return 1;
			else return 0;
		}else{
			return 1;
		}
	}else{
		if((t == s && r >= 1) || (t == p && r >= 2) || r >= 3)return 1;
		else return 0;
	}
	return 1;
}
int calc2(int s,int t,int r){
	int ans = 0;
	if(s == t){
		ans = calc(s,t,r);
	}else if(s == p || t == p)ans = calc(s,t,r) + calc(s,s,r);
	else ans = calc(s,t,r) + calc(s,s,r) + calc(s,p,r);
	return ans;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n;
	scanf("%d%d",&c,&n);
	for(int i = 1; i < n; i++){
		int x,y;
		scanf("%d%d",&x,&y);
		cnt[x]++,cnt[y]++;
	}
	for(int i = 1; i <= n; i++){
		if(cnt[i] == n - 1)p = i;
	}
	int q,s,t,x,y,r;
	scanf("%d",&q);
	//q = 30;
	while(q--){
		//cout << q << endl;
		scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
		//cout << x << ' ' << y << endl;
		int ans = 0;
		if(x == 0 && y == 1)swap(s,t),swap(x,y);
		if(x == 0 && y == 0){
			printf("%d\n",calc(s,t,r));
		}else if(x == 1 && y == 0){
			printf("%d\n",calc2(s,t,r));
		}else if(x == 1 && y == 1){
			if(s == t){
				ans = calc2(s,t,r);
			}else if(s == p || t == p)ans = calc2(s,t,r) + calc2(t,s,r);
			else{
				ans = 2 * calc2(s,t,r);
				if(r >= 2)ans += 3;
				else if(r >= 1)ans += 1;
			}
			printf("%d\n",ans);
		}
	}
	return 0;
}
