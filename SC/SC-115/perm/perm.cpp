#include<bits/stdc++.h>
#include "perm.h"
#define lowbit(x) x & (-x)
#define fi first
#define se second
using namespace std;
typedef long long ll;
const int N = 3e4 + 10;
void init(int c, int t){

}
struct Node{
    int l, r, w;
    inline bool operator<(const Node&rhs)const{
        return w > rhs.w;
    }
};
int n;
int ans[N];
std::vector<int> perm(int _n){
    n = _n;
    for(int i = 0; i < n; ++i)
      ans[i] = -1;
    ans[0] = query(1, n - 1);
    int lst = ans[0], id = 0;
    vector<Node> V;
    if(ans[0]){
	    for(int i = 1; i < n; ++i){
	        int x = (i == n - 1 ? 0 : query(i + 1, n - 1));
	        if(x != lst){
	            ans[i] = x;
	            // [id + 1, i - 1] > lst
	            if(id + 1 < i)
	              V.push_back({id + 1, i - 1, lst});
	            id = i;
	        }
	        lst = x;
	        if(!x)
	          break;
	    }
	}
    int p0 = id;
    if(p0 != n - 1){
	    ans[n - 1] = query(0, n - 2);
	    lst = ans[n - 1], id = n - 1;
	    for(int i = n - 2; i > p0; --i){
	        int x = (!i ? 0 : query(0, i - 1));
	        if(x != lst){
	            ans[i] = x;
	            if(i + 1 < id)
	              V.push_back({i + 1, id - 1, lst});
	            id = i;
	        }
	        lst = x;
	    }
	    if(p0 + 1 < id)
	      V.push_back({p0 + 1, id - 1, lst});
	}
    set<int> S;
    for(int i = 0; i < n; ++i)
      S.insert(i);
    for(int i = 0; i < n; ++i){
        if(ans[i] == -1)
          continue;
        S.erase(ans[i]);
    }
    sort(V.begin(), V.end());
    for(auto t : V){
        int l = t.l, r = t.r;
        for(int i = l; i <= r; ++i){
            if(ans[i] != -1)
              continue;
            ans[i] = *(--S.end());
            S.erase(ans[i]);
        }
    }
    vector<int> Ans;
    for(int i = 0; i < n; ++i)
      Ans.push_back(ans[i]);
    return Ans;
}