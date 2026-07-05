#include <bits/stdc++.h>
using namespace std;
const int N=3e4+10;
int a[N],idx[N],vis[N];
vector<int> ans,b;
namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}
void init(int C,int T){
	return ;
}
vector<int> perm(int n){
	ans.clear(),b.clear();
	for(int i=0;i<=n;i++) vis[i]=0,idx[i]=a[i]=-1;
	if(n==1){
		ans.push_back(0);
		return ans;
	}
	int lst=1e6,k=0,l,r;
	for(int i=1;i<n;i++){
		k=query(i,n-1);
		if(k<lst) a[i-1]=k;
		lst=k;
		if(lst==0){
			l=r=i-1;
			break;
		}
	}
	if(lst!=0) l=r=n-1,a[n-1]=0;
	lst=1e6,k=0;
	for(int i=n-2;i>=l;i--){
		k=query(0,i);
		if(k<lst) a[i+1]=k;
		lst=k;
		if(lst==0) break;
	}
	for(int i=0;i<n;i++) if(a[i]>=0) vis[a[i]]=1,idx[a[i]]=i;
	for(int i=1;i<n;i++) if(vis[i]==1) b.push_back(i);
	int cnt=0;
	for(auto i:b){
		if(idx[i]<l){
			l--;
			while(idx[i]<l){
				if(a[l]==-1){
					while(vis[cnt]) cnt++;
					a[l]=cnt,vis[cnt]=1;
				}
				l--;
			}
		}
		else if(idx[i]>r){
			r++;
			while(idx[i]>r){
				if(a[r]==-1){
					while(vis[cnt]) cnt++;
					a[r]=cnt,vis[cnt]=1;
				}
				r++;
			}
		}
	}
	for(int i=0;i<n;i++) ans.push_back(a[i]);
	return ans;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	//freopen("ex_perm6.in","r",stdin);
	//freopen("perm.out","w",stdout);
    int c, t;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "len is not n" << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << std::endl;
                    return 0;
                }
            }
		std::cout << "Correct.\n" <<grader::m<< std::endl;
    }
    return 0;
}
