#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> res(n , -1);
    int lst = query(0 , 1) , lstr = query(1 , 2) , p0 = -1;
    if(lst > 0 && lstr == 0){
		p0 = 0;
		res[0] = 0;
	}
    else{
		int l = 0 , r = n - 1 , mid;
		while(l < r){
			mid = (l + r) >> 1;
			int val = query(0 , mid);
			if(val > 0) r = mid;
			else l = mid + 1;
		}
		p0 = r;
	}
	res[p0] = 0;
	
	int l0 = query(0 , p0) , r0 = query(p0 , n - 1) , p1 = 0;
	if(l0 >= 2){
		int l = 0 , r = p0 , mid;
		while(l < r){
			mid = (l + r) >> 1;
			int val = query(mid , p0);
			if(val >= 2) l = mid + 1;
			else r = mid;
		}
		p1 = l - 1;
	}
	else if(r0 >= 2){
		int l = p0 , r = n - 1 , mid;
		while(l < r){
			mid = (l + r) >> 1;
			int val = query(p0 , mid);
			if(val >= 2) r = mid;
			else l = mid + 1;
		}
		p1 = r;
	}
	int pl = p0 , pr = p1;
	if(pl > pr) std::swap(pl , pr);
	
	res[p1] = 1;
	
	//for(auto v : res) std::cout << v << ' ';
	//std::cout<<p0 << ' ' << p1 << '\n';	
	int lst_pl = -1 , lst_pr = -1 , q = -1;
	for(int i = 2 ; i < n ; ++i){
		if(lst_pl != pl || lst_pr != pr){
			q = query(pl , pr);
			lst_pl = pl;
			lst_pr = pr;
		}
		if(q >= i + 1){
			//std::cout << "q: i = " << i << '\n';
			for(int j = pr ; j >= pl ; --j){
				if(res[j] == -1){
					res[j] = i;
					break;
				}
			}
		}else{
			int lq = query(0 , pr) , rq = query(pl , n - 1);
			if(lq >= i + 1){
				int l = 0 , r = std::max(0 , pl) , mid;
				
				while(l < r){
					mid = (l + r) >> 1;
					int val = query(mid , pr);
					//std::cout << "i = " << i << " l = " << l << " r = " << r << " mid = " << mid << " val = "<< val << '\n';
					if(val >= i + 1) l = mid + 1;
					else r = mid;
				}
				//std::cout << "lq: i = " << i << " l-1 = " << l-1 << " r-1 = " << r-1 << '\n';
				int idx = std::max(0 , l - 1);
				res[idx] = i;
				pl = idx;
				
			}
			else if(rq >= i + 1){
				int l = std::min(pr + 1 , n - 1) , r = n - 1 , mid;
				while(l < r){
					mid = (l + r) >> 1;
					int val = query(pl , mid);
					if(val >= i + 1) r = mid;
					else l = mid + 1;
				}
				//std::cout << "rq: i = " << i << " l = " << l << " r = " << r << '\n';
				res[r] = i;
				pr = std::max(pr , r);
				
			}
		}
		//for(auto v : res) std::cout << v << ' ';
		//std::cout<<'\n';
		
	}
	
    return res;
}
