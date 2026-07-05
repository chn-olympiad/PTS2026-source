//GZ-009 贵阳市第一中学 甘梓辰
#include<bits/stdc++.h>
#define int long long
#include "perm.h"
using namespace std;
int a[100005],n;
int query(int l,int r);
//{
//	bitset<10000> bs;
//	for(int i=l;i<=r;i++){
//		bs[a[i]]=1;
//	}
////	cout<<l<<" "<<r<<endl;
//	for(int i=0;i<n+1;i++){
//		if(!bs[i]){
////			cout<<i<<"!"<<endl;
//			return i;
//		}
//	}
//}
int q[100005],top;
std::vector<int> perm(int n){
	vector<int> ans(n);
	int l=0,r=n-1,p=0,L,R;
	top=0;
	while(l<=r){
		int mid=(l+r)>>1;
		if(query(l,mid)>0){
			r=mid-1;
			p=mid;
		}else{
			l=mid+1;
		}
	}
	L=R=p;
	ans[p]=0;
	for(int i=1;i<n;i++){
		if(query(L,R)>i){
			ans[q[top--]]=i;
		}else{
			if(query(L,n-1)>i){
				l=R+1,r=n-1;
				while(l<=r){
					int mid=(l+r)>>1;
					if(query(L,mid)>i){
						r=mid-1;
						p=mid;
					}else{
						l=mid+1;
					}
				}
				ans[p]=i;
				while(R<p){
					R++;
					q[++top]=R;
				}
				top--;
			}else{
				l=0,r=L-1;
				while(l<=r){
					int mid=(l+r)>>1;
					if(query(mid,R)>i){
						l=mid+1;
						p=mid;
					}else{
						r=mid-1;
					}
				}
				ans[p]=i;
				while(L>p){
					L--;
					q[++top]=L;
				}
				top--;
			}
		}
//		cout<<"find "<<i<<" !"<<endl;
	}
//	for(int i=0;i<n;i++){
//		cout<<ans[i]<<" ";
//	}cout<<endl;
	return ans;
}
void init(int c,int t){
	return ;
}
//namespace grader {
//    int n, m;
//    std::vector<int> p;
//    int ask(std::vector<int> w) {
//        std::vector<int> s(n);
//        for (int i=0;i<w.size();i++){
//			s[w[i]] = 1;
//		}
//        for (int i = 0; i < n; i++)
//            if (!s[i])
//                return i;
//        return n;
//    }
//    int query(int l, int r) {
//        if (l < 0 or r > n - 1 or l > r) {
//            std::cout << "Invalid operation." << std::endl;
//            exit(0);
//        }
//        m++;
//        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//    }
//}
//signed main(){
//	freopen("perm2.in","r",stdin);
//	int c,t,m=100;
//	cin>>c>>t;
//	while(t--){
//		cin>>n;
//		std::vector<int> p(n);
//		for(int i=0;i<n;i++){
//			cin>>p[i];
//			a[i]=p[i];
//			cout<<p[i]<<" ";
//		}
//		cout<<endl;
//        grader::n = n;
//        grader::m = 0;
//        grader::p = p;
//        std::vector<int> q = perm(n);
//        if (static_cast<int>(q.size()) != n) {
//            std::cout << "Invalid operation." << std::endl;
//            return 0;
//        }
//        std::vector<int> f(n);
//        for (int j = 0; j < n; j++) {
//            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                std::cout << "Wrong answer." << std::endl;
//                return 0;
//            }
//            f[q[j]] = 1;
//        }
//        for (int l = 0; l < n; l++)
//            for (int r = l + 1; r < n; r++) {
//                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                if (resp != resq) {
//                    std::cout << "Wrong answer." << std::endl;
//                    return 0;
//                }
//            }
//        m = std::max(m, grader::m);
//	}
//	
//    std::cout << "Correct.\n" << m << std::endl;
//}

