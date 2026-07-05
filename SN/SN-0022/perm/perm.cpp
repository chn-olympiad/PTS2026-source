#include"perm.h"
typedef std::pair<int,int> pii;
const int N = 3e4+5;
void init(int c, int t){
	return;
}
pii fndl(int l, int r, int R, int now){
	int mid, res;
	pii ret = {-1, -1};
	while(l <= r){
		mid = (l+r)>>1;
		res = query(mid, R);
		if(res >= now+1){
			l = mid+1;
			ret = {mid, res};
		}
		else
			r = mid-1;
	}
	return ret;
}
pii fndr(int l, int r, int L, int now){
	int mid, res;
	pii ret = {-1, -1};
	while(l <= r){
		mid = (l+r)>>1;
		res = query(L, mid);
		if(res >= now+1){
			r = mid-1;
			ret = {mid, res};
		}
		else
			l = mid+1;
	}
	return ret;
}
std::vector<int> perm(int n){
	std::vector<int> ans(n);
	bool vis[N];
	for(int i = 0; i < n; i++)	ans[i] = 0, vis[i] = 0;
	int l, r, now, res, pos, tmp;
	//find 0
	for(int i = 0; i < n; i++){
		res = query(i, i);
		if(res == 1){
			pos = i;
			l = r = i;
			break;
		}
	}
	vis[0] = 1;
	now = 1;
	//find others
	for(int i = 1; i <= n-1; i++){
		if((now == n) || (l == 0 && r == n-1))
			break;
		bool flag = 0;
		//left
		pii x = fndl(0, l-1, r, now);
		tmp = x.first;
		res = x.second;
		if(res >= now+1 && tmp >= 0){
			ans[tmp] = now;
			vis[now] = 1;
			l = tmp;
			int f = now+1;
			for(int k = l; k <= r && f < res; k++){
				if(!ans[k] && k != pos){
					ans[k] = f;
					vis[f++] = 1;
				}				
			}
			now = res;
			flag = 1;
		}
		//right
		if(!flag){
			pii x = fndr(r+1, n-1, l, now);
			tmp = x.first;
			res = x.second;
			if(res >= now+1 && tmp <= n-1){
				ans[tmp] = now;
				vis[now] = 1;
				r = tmp;
				int f = now+1;
				for(int k = l; k <= r && f < res; k++){
					if(!ans[k] && k != pos){
						ans[k] = f;
						vis[f++] = 1;
					}				
				}
				now = res;
			}
		}
	}
	//fill the blanks
	now = 0;
	for(int i = 0; i < n; i++){
		if(vis[i])
			continue;
		for(; now < n; now++){
			if(ans[now] || now == pos)
				continue;
			ans[now] = i;
			now++;
			break;
		}
	}
	return ans;
}