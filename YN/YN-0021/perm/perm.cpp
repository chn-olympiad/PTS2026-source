#include "perm.h"
#include <unordered_map>

void init(int c,int t){
	return;
}
struct Interval{
	int l,r;
}stk[30005];
std::unordered_map<unsigned int,int> used;
constexpr unsigned int TRAN = 15;
int my_query(const unsigned int &l,const unsigned int &r){
	unsigned int u = (l << TRAN | r);
	return used[u] ? used[u] : used[u] = query(l,r);
}
std::vector<int> perm(int n){
	used.clear();
	std::vector<int> ans(n);
	int l = 0,r = n - 1;
	while (l < r){
		int mid = (l + r) >> 1;
		int u = my_query(l,mid);
		if(u) r = mid;
		else l = mid + 1;
	}
	int cur = 1;
	int top = 0;
	while(l != 0 || r != n - 1){
		//printf("now l = %d r = %d cur = %d\n",l,r,cur);
		int L,R,u = 0;
		if(l > 0 && my_query(0,r) > cur){
			L = 0,R = l;
			int pre = -1;
			while(L < R){
				int mid = (L + R) >> 1;
				if(mid == pre){
					int tmp = my_query(R,r);
					if(tmp > cur) ++L;
					else --R;
					break;
				}
				u = my_query(mid,r);
				if(u > cur) L = mid;
				else R = mid - 1;
				pre = mid;
				//printf("L: R = %d L = %d now %d->%d:%d\n",R,L,mid,r,u);
			}
			u = my_query(L,r);
			++top;
			stk[top].l = L;
			stk[top].r = l - 1;
			while(top && cur < u){
				int el = stk[top].l,er = stk[top].r;
				--top;
				while(el <= er && cur < u) ans[el++] = cur++;
				if(el <= er){
					++top;
					stk[top].l = el;
					stk[top].r = er;
				}
			}
			l = L;
		}else{
			L = r,R = n - 1;
			while(L < R){
				int mid = (L + R) >> 1;
				u = my_query(l,mid);
				if(u > cur) R = mid;
				else L = mid + 1;
				//printf("R: now %d->%d:%d\n",l,R,u);
			}
			u = my_query(l,R);
			++top;
			stk[top].l = r + 1;
			stk[top].r = R;
			while(top && cur < u){
				int el = stk[top].l,er = stk[top].r;
				--top;
				while(el <= er && cur < u) ans[er--] = cur++;
				if(el <= er){
					++top;
					stk[top].l = el;
					stk[top].r = er;
				}
			}
			r = R;
		}
	}
	return ans;
}
