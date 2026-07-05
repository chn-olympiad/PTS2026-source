#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
//    int l1 = 1,r1 = n,k = 0,k1 = 0;
//    while(l1 <= r1) {
//    	int mid = (l1 + r1) >> 1;
//    	std::cout<<mid<<"\n";
//    	int t = query(0,mid - 1);
//    	if(t > 0) {
//    		k = mid;
//    		k1 = t;
//    		r1 = mid - 1;
//		} else {
//			l1 = mid + 1;
//		}
//	}
	int k = 0,k1 = 0;
	std::vector<int> p3;
	for(int i = 1;i <= n;i++) {
		p3.push_back(query(i - 1,n - 1));
		if(p3[i - 1] == 0) {
			k = i - 1;
			break;
		}
	}
	k1 = query(0,k - 1);
	std::vector<int> p;
	for(int i = 1;i <= n;i++) p.push_back(-1);
	std::vector<int> p1,p2;
	for(int i = 0;i <= n + 1;i++) p1.push_back(i + 1);
	for(int i = 0;i <= n + 1;i++) p2.push_back(i - 1);
	p[k] = 0;
	int cnt = 1;
	//std::cout<<k<<' '<<n<<"\n";
	int k2 = p3[k - 1],l = k,r = k;
	//std::cout<<1;
	p[k - 1] = 0;
	p2[p1[k]] = p2[k];
	p1[p2[k]] = p1[k];
	while(cnt < n) {
		//std::cout<<cnt<<' '<<k1<<' '<<k2<<"\n";
		if(k2 > cnt && k1 > cnt) {
			int h = r + 1;
			p[p2[h] - 1] = cnt;
			h = p2[h];
			p2[p1[h]] = p2[h];
			p1[p2[h]] = p1[h];
			cnt++;
		} else {
			if(k1 > cnt) {
				for(int i = l - 1;i >= 1;i--) {
					k2 = p3[i - 1];
					if(k2 > cnt) {
						int h = i;
						p[h - 1] = cnt;
						p2[p1[h]] = p2[h];
						p1[p2[h]] = p1[h];
						cnt++;
						l = i;
						break;
					}
				}
			} else {
				for(int i = r + 1;i <= n;i++) {
					k1 = query(0,i - 1);
					if(k1 > cnt) {
						int h = i;
						p[h - 1] = cnt;
						p2[p1[h]] = p2[h];
						p1[p2[h]] = p1[h];
						cnt++;
						r = i;
						break;
					}
				}
			}
		}
	}
//	std::cout<<p.size()<<"\n";
//	for(int i = 0;i < p.size();i++) {
//		std::cout<<p[i]<<' ';
//	}
    return p;
}
