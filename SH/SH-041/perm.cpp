#include<bits/stdc++.h>
#include "perm.h"

using namespace std;
typedef long long ll;
#define rep(i,a,b) for(int i = a;i <= b;++i)
#define per(i,a,b) for(int i = b;i >= a;--i)
#define N 30005
ll c,_;
bool vis[N],ok;
vector<int> ans;
vector<int> perm(int n){
	// cout << "WHYGG!" << endl;
	ans.clear();
	rep(i,0,n - 1)ans.push_back(0),vis[i] = 0;
	if(n == 2){
		ll x = query(0,0);
		ans[0] = 1 - x,ans[1] = x;
		return ans;
	}
	// ans[0] = query(1,n - 1),ans[n - 1] = query(0,n - 2);
	if(c == 9 || c == 10 || query(0,0) == 1){
		ll pre = query(0,1);
		rep(i,2,n - 1){
			ll x = query(0,i);
			if(x != pre)ans[i] = pre,vis[pre] = 1;
			pre = x;
		}                                     
		ll cnt = 1;
		rep(i,1,n - 1){
			while(vis[cnt])cnt++;
			if(ans[i] == 0)ans[i] = cnt,cnt++;
		}              
		return ans;
	}
	if(c == 11 || c == 12){
		ll l = 0,r = n - 2;
		while(1){
			ll x = query(l,r);
			ans[r + 1] = x;
			if(x == 0)break;
			--r;
		}
		rep(i,1,r + 1){
			ll x = query(i,n - 1);
			ans[i - 1] = x;
		}
		return ans;
	}
	if(query(n - 1,n - 1) == 1){
		ll pre = query(n - 2,n - 1);
		per(i,0,n - 3){
			ll x = query(i,n - 1);
			if(x != pre)ans[i] = pre,vis[pre] = 1;
			pre = x;
		}                                     
		ll cnt = 1;
		per(i,0,n - 2){
			while(vis[cnt])cnt++;
			if(ans[i] == 0)ans[i] = cnt,cnt++;
		}           
		// rep(i,0,n - 1)cout << ans[i] << " ";
		// cout << endl;   
		return ans;
	}
	ll ql = 0,qr = n - 3,pre,sl,sr;
	ans[n - 1] = pre = query(0,n - 2);
	vis[pre] = 1;
	ll mx = n - 1;
	while(qr >= 0){
		ll x = query(0,qr);
		if(x == pre)break;
		ans[qr + 1] = pre = x;
		vis[x] = 1;
		--qr;
	}
	// cout << mx << endl;
	pre = query(1,n - 1);
	// cout << pre << endl;
	ans[0] = pre;
	vis[pre] = 1;
	sl = 1;
	rep(i,2,qr + 1){
		ll x = query(i,n - 1);
		// cout << x << " ";
		if(x == pre){
			while(mx >= 0 && vis[mx])--mx;
			// cout << mx << endl;
			ans[i - 1] = mx;
			vis[mx] = 1;
			sl = i;
			break;
		}
		pre = x;
		// cout << x << endl;
		vis[x] = 1;
		ans[i - 1] = x;
		sl = i;
	}
	while(mx >= 0 && vis[mx])--mx;
	ans[qr + 1] = mx;
	sr = qr;
	vis[mx] = 1;
	// cout << endl;
	// cout << sl << " " << sr << endl;
	if(sl > sr)return ans;
	sl = 0,sr = n - 1;
	ll l = 0,r = n - 1,p0,nd;
	while(l <= r){
		ll mid = (l + r) >> 1;
		ll x = query(0,mid);
		if(x == 0)l = mid + 1;
		else r = mid - 1,p0 = mid,nd = x;
	}//where 0
	// cout << p0 << endl;
	ans[p0] = 0;
	vis[0] = 1;
	if(nd == 1){//1 at 0 right
		ll pre = query(0,p0);
		rep(i,p0 + 1,sr){
			ll x = query(0,i);
			if(x != pre)ans[i] = pre,vis[pre] = 1;
			pre = x;
		}
		pre = query(p0,n - 1);
		per(i,sl,p0 - 1){
			ll x = query(i,n - 1);
			if(x != pre)ans[i] = pre,vis[pre] = 1;
			pre = x;
		}
	}
	else{
		ll pre = query(p0,n - 1);
		per(i,sl,p0 - 1){
			ll x = query(i,n - 1);
			if(x != pre)ans[i] = pre,vis[pre] = 1;
			pre = x;
		}
		pre = query(0,p0);
		rep(i,p0 + 1,sr){
			ll x = query(0,i);
			if(x != pre)ans[i] = pre,vis[pre] = 1;
			pre = x;
		}
	}
	if(nd == 1){
		// cout << "114" << endl;
		ll x = query(p0,n - 1);
		// cout << x << endl;
		ll pos = p0 + 1,num = 1;
		while(pos <= n - 1 && num <= x){
			while(vis[num])++num;
			while(ans[pos])++pos;
			if(num > x || pos >= n)break;
			ans[pos] = num;
			vis[num] = 1;
			++pos,++num;
		}
		pos = p0 - 1;
		if(pos >= 0){
			while(vis[num])++num;
			while(ans[pos] && pos >= 0)--pos;
			ans[pos] = num;
			// cout << pos << " " << num << endl;
			if(pos >= 0 && query(pos,n - 1) <= num){
				ans[pos] = num;
				vis[num] = 1;
				--pos,++num;
			}
		}
	}
	else{
		ll x = query(0,p0);
		ll pos = p0 - 1,num = 1;
		while(pos >= 0 && num <= x){
			while(vis[num])++num;
			while(ans[pos] && pos)--pos;
			if(num > x || pos < 0)break;
			ans[pos] = num;
			vis[num] = 1;
			--pos,++num;
		}
		pos = p0 + 1;
		if(pos <= n - 1 && pos >= 0){
			while(vis[num])++num;
			while(ans[pos] && pos <= n - 1)++pos;
			if(pos <= n - 1 && query(0,pos) <= num){
				ans[pos] = num;
				vis[num] = 1;
				++pos,++num;
			}
		}
	}
	ll nsl = sl,nsr = sr;
	mx = n - 1;
		// while(vis[mx] && mx)--mx;
	pre = 0;
	while(abs(nsl - p0) + abs(nsr - p0) != 0){
		while(vis[mx] && mx)--mx;
		while(ans[nsl] && nsl < p0)++nsl;
		while(ans[nsr] && nsr > p0)--nsr;
		if(pre == 0 && nsl != p0)ans[nsl] = mx,++nsl,vis[mx] = 1;
		else if(nsr != p0)ans[nsr] = mx,--nsr,vis[mx] = 1;
		pre = 1 - pre;
	}
	// if(ans[sr + 2] > ans[sl - 2] && sr - p0 <= p0 - sl){

	// 	ll mn = 0;
	// 	rep(i,p0 + 1,sr){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	} 
	// 	per(i,sl,p0- 1){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// }
	// else if(ans[sr + 2] < ans[sl - 2] && sr - p0 >= p0 - sl){

	// 	ll mn = 0;
	// 	per(i,sl,p0 - 1){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// 	rep(i,p0 + 1,sr){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// }
	// else if(ans[sr + 2] > ans[sl - 2] && sr - p0 >= p0 - sl && ans[sr + 2] - ans[sl - 2] < sr - p0 - p0 + sl){

	// 	ll mn = 0;
	// 	per(i,sl,p0 - 1){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// 	rep(i,p0 + 1,sr){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// }
	// else if(ans[sr + 2] > ans[sl - 2] && sr - p0 >= p0 - sl && ans[sr + 2] - ans[sl - 2] > sr - p0 - p0 + sl){
		
	// 	ll mn = 0;
	// 	rep(i,p0 + 1,sr){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// 	per(i,sl,p0 - 1){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// }
	// else if(ans[sr + 2] < ans[sl - 2] && sr - p0 <= p0 - sl && ans[sl - 2] - ans[sr + 2] > p0 - sl - sr + p0){
		
	// 	ll mn = 0;
	// 	per(i,sl,p0 - 1){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// 	rep(i,p0 + 1,sr){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// }
	// else if(ans[sr + 2] < ans[sl - 2] && sr - p0 <= p0 - sl && ans[sl - 2] - ans[sr + 2] < p0 - sl - sr + p0){
		
	// 	ll mn = 0;
	// 	rep(i,p0 + 1,sr){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// 	per(i,sl,p0 - 1){
	// 		while(vis[mn])++mn;
	// 		if(ans[i] == 0)ans[i] = mn,vis[mn] = 1,++mn;
	// 	}
	// }
		// rep(i,0,n - 1)cout << ans[i] << " ";
		// cout << endl;
	return ans;
}
void init(int A,int B){c = A,_ = B;}